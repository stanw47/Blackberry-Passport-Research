#!/usr/bin/env python3.2

################################################################################
# capture-logs.py
#
# Copyright 2012 Research In Motion Limited
# All Rights Reserved
################################################################################

"""
Gathers log files from a BlackBerry device that are useful for investigating
issues reported against the BlackBerry Runtime for Android Apps.

Example 1: Capture the default set of logs into the current directory:

    ./capture-logs.py

Example 2: Capture the default set of logs into a zip file named logs.zip:

    ./capture-logs.py -zo logs.zip

Example 3: Capture the default set of logs except for the sloginfo output:

    ./capture-logs.py -x sloginfo

Example 4: Capture the default set of logs and also an additional file named
/tmp/test.txt:

    ./capture-logs.py -a /tmp/test.txt

Example 5: Capture only the sloginfo output:

    ./capture-logs.py -i sloginfo

Example 6: Instead of using the -x, -a, and -i command-line arguments, it can
be more convenient to simply specify the list as positional arguments.  All
positional parameters behave exactly as if they were specified to -i, except
for the case where the last character is a minus sign, in which case it
behaves as if it were specified to -x.  So, in order to exclude the logcat
output and also include an additional file named /tmp/test.txt you could run
the command as follows:

    ./capture-logs.py sloginfo- /tmp/test.txt

Example 7: To simply see the list of log files that are captured by default,
which also shows you the values you can specify to -i and -x to control their
inclusion, run:

    ./capture-logs.py --show-logs
"""

import argparse
import collections
import io
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
import zipfile

################################################################################

# Increment the version number whenever changes are made that satisfy one of:
#    1. The command-line interface has changed
#    2. New features are added
VERSION = "1.0.0"

ANDROID_BASE_DIR = "/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns"

# workaround for certain versions of argparse in Python 3 where they forget to
# import ngettext
try:
    argparse.ngettext
except AttributeError:
    from gettext import ngettext
    argparse.ngettext = ngettext

################################################################################

def main():
    """
    The main entry point for this application.
    Returns 0 on success, 1 on failure.
    """
    arg_parser = MyArgumentParser()
    app = arg_parser.parse_args()
    return app.run()

################################################################################

class LogCaptureApplication:
    """
    An application that captures logs.
    """

    def __init__(self, logs, writer):
        """
        Initializes a new instance of this class.
        *logs* must be an iterable of LogCapture objects, each being one of the
        logs to capture.
        *writer* must be an instance of FileAggregator to which the logs will
        be added.
        """
        self.logs = logs
        self.writer = writer
        self.warnings = []


    def run(self):
        """
        Runs the application.
        Returns 0 on success, 1 on failure.
        """
        try:
            with self.writer:
                logs = list(self.logs)
                logs.append(FileListLogCapture(self.writer))
                logs.append(WarningsLogCapture(self.warnings))

                for log_capturer in logs:
                    if log_capturer.enabled():
                        self.capture_log(log_capturer)
        except self.writer.Error as e:
            print("ERROR: {}".format(e))
            return 1

        print("Logs written to {}".format(self.writer.path_name))
        return 0


    def capture_log(self, log):
        """
        Captures a log.
        *log* must be a LogCapture object whose log to capture by invoking its
        run() method.
        """
        log_filename = log.filename
        if log_filename == log.name:
            log_description = log_filename
        else:
            log_description = "{} from {}".format(log_filename, log.name)

        warning_prefix = "unable to capture {}".format(log_description)

        # writer.add() does not know how to handle max_lines; so if the log
        # specifies a max_lines then specify path=None to writer.add() to
        # effectively delegate the "trimming" to log.run()
        writer_path = log.path if log.max_lines is None else None

        # run the log capturer
        try:
            f = self.writer.add(log_filename, writer_path, log.description)
            if f is not None:
                try:
                    result = log.run(f)
                except log.Error as e:
                    self.log_warning("{}: {}".format(warning_prefix, e))
                    if e.partially_completed:
                        self.writer.commit(f)
                    else:
                        self.writer.rollback(f, reason="an error occurred and "
                            "no output was generated")
                except:
                    self.writer.commit(f)
                    raise
                else:
                    if result == log.DISCARD_NO_OUTPUT:
                        self.writer.rollback(f,
                            reason="no output was generated")
                    else:
                        self.writer.commit(f)

        except (self.writer.Error, OSError, IOError) as e:
            self.log_warning("{}: {}".format(warning_prefix, e))


    def log_warning(self, message):
        """
        Logs a warning message.
        The given message is printed to standard error then appended to
        the self.warnings list.
        *message* must be a string whose value is the message to log.
        """
        print("WARNING: {}".format(message), file=sys.stderr)
        self.warnings.append(message)

################################################################################

class LogCapture:
    """
    An abstract base class which defines the interface for capturing log files.
    Subclasses must override the run() method to implement the logic to actually
    capture the log files.
    """

    DISCARD_NO_OUTPUT = "DISCARD_NO_OUTPUT"
    """
    Return value from run() if the log output that was captured, if any,
    should be discarded and report to the user that no output was generated.
    """

    def __init__(self, name, filename, path=None, max_lines=None):
        """
        Initializes a new instance of this class.
        *name* must be a string whose value can be presented to a user to
        describe the log that the run() method is capturing.
        *filename* must be a string whose value is the name of the log file
        as it will be included when all of the logs are gathered together.
        *path* must be a string whose value is the path of a file that, if it
        exists, can simply be captured directly instead of invoking run().
        *max_lines* must be an integer whose value is the maximum number of
        lines of the log to capture; if positive, then it captures up to this
        may lines from the beginning of the log; if negative, then it captures
        this many lines from the end of the log; if None (the default) then the
        entire log is captured.
        """
        self.name = name
        self.filename = filename
        self.path = path
        self.max_lines = max_lines

        description = name
        if max_lines is not None:
            if max_lines >= 0:
                max_lines_str = "first {}".format(max_lines)
            else:
                max_lines_str = "last {}".format(-max_lines)
            description = "{} lines of {}".format(max_lines_str, description)
        self.description = description

    def run(self, f):
        """
        Captures the log.
        This method must be overridden by subclasses, as the implementation in
        this class simply raises NotImplementedError.
        If self.max_lines is not None then the implementation of this method
        must only capture that many lines of the log.

        *f* must be a file object opened for binary writing to which the
        captured log will be written; this object is guaranteed to have a *path*
        string attribute whose value is the path of the file referred to, which
        may be written to directly instead of using this file object; it is
        allowed for this method to close the file if it will be written to via
        some other means.

        Returns None if the caller should save the captured log output or
        self.DISCARD_NO_OUTPUT if the log output should be discarded and the
        user should be informed that no log output was generated.
        Raises self.Error on error.
        """
        raise NotImplementedError


    def enabled(self):
        """
        Returns whether or not this LogCapture is enabled.
        The caller may use this as an optimization to avoid calling run() if
        there is nothing to be done anyways.
        The implementation of this method in this class unconditionally returns
        True; subclasses may override to return False in the cases that there
        is nothing to capture.
        """
        return True


    class Error(Exception):
        """
        Exception raised when LogCapture.run() encounters an error.
        """

        def __init__(self, message, partially_completed=False):
            """
            Initializes a new instance of this class.
            *message* is a message that is passed to the constructor of the
            superclass an otherwise unused by this class.
            *partially_completed* is a boolean that indicates whether or not
            the operation may have at least partially completed and there may
            have been some valid output written to the log.
            """
            super().__init__(message)
            self.partially_completed = partially_completed

################################################################################

class FileLogCapture(LogCapture):
    """
    An implementation of LogCapture that simply captures the contents of a file.
    """

    def __init__(self, path, filename=None, max_lines=None):
        """
        Initializes a new instance of this class.
        *path* must be a string whose value is the path of the log file to
        capture.
        *filename* must be a string whose value is the name of the log file
        as it will be included when all of the logs are gathered together;
        may be None (the default) to use the base filename of the given path.
        *max_lines* must be an integer whose value is the maximum number of
        lines of the log to capture; if positive, then it captures up to this
        may lines from the beginning of the log; if negative, then it captures
        this many lines from the end of the log; if None (the default) then the
        entire log is captured.
        """
        if filename is None:
            filename = os.path.basename(path)
        super().__init__(name=path, filename=filename, path=path,
            max_lines=max_lines)


    def run(self, f):
        """
        Copies the contents of the file at self.path to the given file.
        *f* must be a file object opened for binary writing to which the
        captured log will be written; this object is guaranteed to have a *path*
        string attribute whose value is the path of the file referred to, which
        may be written to directly instead of using this file object; it is
        allowed for this method to close the file if it will be written to via
        some other means.
        Raises self.Error on error.
        """
        try:
            with open(self.path, "rb") as infile:
                max_lines = self.max_lines

                # if max_lines is negative, then skip the leading lines of the
                # file such that at most max_lines lines from the end are copied
                if max_lines is not None and max_lines < 0:
                    num_skipped_lines = self.seek_for_tail(infile, -max_lines)
                    if num_skipped_lines > 0:
                        self.write_skipped_lines_message(f, num_skipped_lines)
                    max_lines = None # will be specified to copy_file_contents()

                # copy the contents of the log file to the output file
                self.copy_file_contents(infile, f, max_lines)

                # if trailing lines were skipped, note this in the output file
                num_skipped_lines = count_elements(infile)
                if num_skipped_lines > 0:
                    self.write_skipped_lines_message(f, num_skipped_lines)

        except IOError as e:
            raise self.Error("unable to copy {}: {}".format(self.path, e))


    @staticmethod
    def seek_for_tail(f, max_lines):
        """
        Called by run() to setup the input file for copying when only copying
        the last "max_lines" lines of the file.

        *f* must be a file opened in binary mode for reading, the file
        whose contents to copy.
        *max_lines* must be a positive integer whose value is the maximum number
        of tail lines to be copied from f.

        When this method returns, f will be positioned such that its
        contents from that point to the end of the file is at most max_lines
        lines.  Returns an integer greater than or equal to zero whose value is
        the number of lines that were skipped.
        """
        # calculate the line number to which to seek
        line_count = count_elements(f)
        seek_line = line_count - max_lines

        # set the file position to the beginning of the first line to
        # capture; if num_lines is greater than the number of lines in the
        # file, then just leave the position at the beginning of the file
        f.seek(0)
        if seek_line <= 0:
            num_lines_skipped = 0
        else:
            num_lines_skipped = count_elements(f, max=seek_line)

        return num_lines_skipped


    @staticmethod
    def copy_file_contents(infile, outfile, max_lines=None):
        """
        Copies the contents of infile to outfile.
        *infile* must be a file opened in binary mode for reading, the contents
        of which will be copied to outfile.
        *outfile* must be a file opened in binary mode for writing, to which
        the contents of infile will be written.
        *max_lines* must be a positive integer whose value is the maximum number
        of lines of infile, starting at the beginning, to copy; may be None
        (the default) to copy all lines.
        """
        num_lines_copied = 0
        for line in infile:
            if max_lines is not None and num_lines_copied >= max_lines:
                break
            num_lines_copied += 1
            outfile.write(line)


    @staticmethod
    def write_skipped_lines_message(f, num_lines):
        """
        Writes a line to a file to indicate a number of skipped lines.
        *f* must be a file opened in binary mode for writing, to which
        the message about the skipped lines will be written.
        *num_lines* must be a positive integer whose value is the number of
        lines that were skipped.
        The message written to the file will be encoded in UTF-8.
        """
        message = "[{} lines skipped]{}".format(num_lines, os.linesep)
        message_b = message.encode(encoding='UTF-8', errors="replace")
        f.write(message_b)

################################################################################

class CommandOutputLogCapture(LogCapture):
    """
    An implementation of LogCapture that runs a command and saves its output
    to a log file.
    """

    def __init__(self, filename, args, lib_dirs=None, name_args=None):
        """
        Initializes a new instance of this class.
        *filename* must be a string whose value is the name of the log file
        as it will be included when all of the logs are gathered together.
        *args* must be an iterable of strings that are the arguments of the
        command to run; this value will be converted to a tuple and then will be
        specified to subprocess.Popen() as the "args" parameter.
        *lib_dirs* must be an iterable of strings whose values are paths of
        directories in which dynamic libraries depended upon by the executable
        are located; these strings will be appended to the LD_LIBRARY_PATH
        environment variable when the process is launched; may be None (the
        default) to not modify the LD_LIBRARY_PATH environment variable.
        *name_args* must be an iterable of strings that is equivalent to args
        and will be used to generate the "name" of this object instead of args;
        this may be useful, for example, if args[0] has a long, absolute path
        that is too verbose to use as part of the name; may be None (the
        default) to use the given args to generate the name.
        """
        args = tuple(args) # make a local copy
        self.args = args
        self.args_str = subprocess.list2cmdline(self.args)
        self.lib_dirs = tuple(lib_dirs) if lib_dirs else None
        if name_args is None:
            name_args = args
        name_args_str = subprocess.list2cmdline(name_args)
        name = "output of \"{}\"".format(name_args_str)
        super().__init__(name=name, filename=filename)


    def run(self, f):
        """
        Runs the command specified to __init__(), saving its output to the
        given file.
        *f* must be a file object opened for binary writing to which the
        output of the command will be written.
        Raises self.Error if an error occurs running the command; the
        output_path attribute of the raised exception will be set if the command
        at least launched and possibly produced some output.
        """
        args_str = subprocess.list2cmdline(self.args)
        print("Launching {}".format(args_str))
        env = self.get_custom_env()

        try:
            process = subprocess.Popen(self.args, stdout=f, stderr=f,
                env=env)
        except OSError as e:
            raise self.Error("unable to start command: {} ({})"
                .format(args_str, e))
        else:
            process.wait()
            exit_code = process.returncode
            if exit_code != 0:
                raise self.Error("command completed with non-zero exit "
                    "code {}: {}".format(exit_code, args_str),
                    partially_completed=True)


    def get_custom_env(self):
        """
        Generates and returns a newly-created dict to be specified to
        subprocess.Popen() as the modified environment.
        May return None if no modifications to the environment need be made.
        """
        if not self.lib_dirs:
            return None

        new_value = os.pathsep.join(self.lib_dirs)

        env = dict(os.environ)
        try:
            value = env["LD_LIBRARY_PATH"]
        except KeyError:
            pass
        else:
            new_value = os.pathsep.join([value, new_value])

        env["LD_LIBRARY_PATH"] = new_value

        return env

################################################################################

class AndroidShellCommandOutputLogCapture(CommandOutputLogCapture):
    """
    A specialization of CommandOutputLogCapture that runs commands in Android's
    "bin" directory and captures their output.
    """

    def __init__(self, args, filename=None):
        """
        Initializes a new instance of this class.
        *args* must be an iterable of strings whose values are the name of the
        Android executable to launch followed by its arguments, if any; the
        first element is assumed to be the executable filename and must exist in
        the given (or deduced) bin_dir_path directory.
        *filename* must be a string whose value is the name of the log file
        as it will be included when all of the logs are gathered together;
        if None (the default) use the args[0] with ".txt" appended.
        *bin_dir_path* must be a string whose value is the path of the directory
        in which the executable is located; may be None (the default) to use the
        default Android "bin" directory, which already contains standard
        executables like "logcat" and "am".
        *lib_dir_paths* must be an iterable of strings whose value are the paths
        of the directories in which dynamic libraries used by the given
        executable are located; may be None (the default) to use the default
        Android "lib" directory, which contains the libraries on which the
        standard executables like "logcat" and "am" depend; may be an empty list
        or iterable to perform no modifications to the LD_LIBRARY_PATH
        environment variable.
        """
        args = list(args)
        if filename is None:
            filename = "{}.txt".format(args[0])
        name_args = tuple(args)
        bin_dir_path = get_android_base_path("native/system/bin")
        args[0] = os.path.join(bin_dir_path, args[0])
        lib_dir_path = get_android_base_path("native/system/lib")
        super().__init__(filename=filename, args=args, lib_dirs=[lib_dir_path],
            name_args=name_args)

################################################################################

class ScreenshotLogCapture(LogCapture):
    """
    An implementation of LogCapture that takes a screenshot of the device.
    """

    SCREENSHOT_PPS_PATH = "/pps/services/multimedia/screencapture/control"

    def __init__(self, filename="screenshot.jpg"):
        """
        Initializes a new instance of this class.
        *filename* must be a string whose value is the name of the screenshot
        file as it will be included when all of the logs are gathered together;
        the default is "screenshot.jpg".
        """
        super().__init__(name="device screenshot", filename=filename)


    def run(self, f):
        """
        Captures a screenshot of the device and writes it to the given file.
        *f* must be a file object opened for binary writing to which the
        captured screenshot will be written; this method will first close the
        file then send a PPS message to have the OS write the screenshot to
        the file at f.path.

        Raises self.Error on error.
        """
        f.truncate(0) # clear any previous contents from the file
        f.close()
        self.request_screenshot(f.path)
        self.wait_for_screenshot(f.path)


    @classmethod
    def request_screenshot(cls, path):
        """
        Sends a request for a screenshot to be taken and written to a file.
        Note that this method may return before capturing of the screenshot is
        complete.  The screenshot will be in JPEG format.
        *path* must be a string whose value is the path of the file to which
        the screenshot will be written; this string will first be converted to
        an absolute path and then encoded using UTF-8 encoding.
        Raises Error if a UnicodeEncodeError was raised during the encoding
        of the given path in UTF-8 or if an IOError is raised by writing to the
        PPS object.
        """
        # convert the path to an absolute path, since the recipient of the PPS
        # object has no idea what our current directory is
        path_abs = os.path.abspath(path)

        # convert the path to a byte string because it will be written to the
        # PPS object that is opened in binary mode
        try:
            path_abs_bytes = path_abs.encode("UTF-8")
        except UnicodeEncodeError as e:
            raise cls.Error("unable to encode path in UTF-8: {}"
                .format(path_abs))

        # send a message to the PPS object to take the screenshot
        pps_data = (b'msg:c:screenPhotoSave\ndat:json:{"filename":"' +
            path_abs_bytes + b'"}\n')
        try:
            with open(cls.SCREENSHOT_PPS_PATH, "wb") as f:
                f.write(pps_data)
        except IOError as e:
            raise cls.Error("unable to write to PPS object {}: {}"
                .format(cls.SCREENSHOT_PPS_PATH, e))


    @classmethod
    def wait_for_screenshot(cls, path):
        """
        Waits for a screenshot to be written to a file.
        Since the operation to request a screenshot is asynchronous, we need to
        wait for it to actually be written to.
        *path* must be a string whose value is the path that the screenshot is
        expected to be written to.
        Raises Error if a timeout occurs waiting for the screenshot to be
        written to.
        """
        poll_count = 5
        sleep_secs = 0.25

        # first wait for the file to be created
        count = poll_count
        while count > 0:
            count -= 1
            if os.path.exists(path):
                break
            time.sleep(sleep_secs)

        # fail if the file still doesn't exist
        if not os.path.exists(path):
            raise cls.Error("file not found: {}".format(path))

        # then wait for the file's size to become nonzero
        count = poll_count
        while count > 0:
            count -= 1
            try:
                file_size = os.path.getsize(path)
            except OSError:
                file_size = 0 # force a pause if cannot determine file size

            if file_size > 0:
                break
            time.sleep(sleep_secs)

        # fail if the file size is still zero
        if file_size == 0:
            raise cls.Error("file size is 0 bytes: {}".format(path))

        # finally, wait for the file's size to stabilize
        count = poll_count
        while count > 0:
            count -= 1
            try:
                cur_file_size = os.path.getsize(path)
            except OSError:
                # if we failed to get the file size, just pretend that it's the
                # same as last time
                cur_file_size = file_size

            # if the file size changed, then restart the countdown; otherwise,
            # wait briefly and check again
            if cur_file_size != file_size:
                count = poll_count
                file_size = cur_file_size
            else:
                time.sleep(sleep_secs)

################################################################################

class StringLogCapture(LogCapture):
    """
    An implementation of LogCapture that writes a string to a file.
    """

    def __init__(self, name, filename, s):
        """
        Initializes a new instance of this class.
        *name* must be a string whose value can be presented to a user to
        describe the log that the run() method is capturing.
        *filename* must be a string whose value is the name of the log file
        as it will be included when all of the logs are gathered together.
        *s* must be a string whose value is the string to write to the file.
        """
        super().__init__(name, filename)
        self.s = s


    def run(self, f):
        """
        Writes the string that was given to __init__ to the given file, encoding
        it in UTF-8, replacing errors.
        *f* must be a file object opened for binary writing to which the string
        will be written
        """
        write_line_to_binary_file(f, self.s)

################################################################################

class FileListLogCapture(LogCapture):
    """
    An implementation of LogCapture that writes the list of captured log files
    to another file.
    """

    def __init__(self, writer, filename="files.txt"):
        """
        Initializes a new instance of this class.
        *writer* must be a FileAggregator object whose list of files to write.
        *filename* must be a string whose value is the name of the log file
        as it will be included when all of the logs are gathered together;
        default: files.txt
        """
        name = "the list of log files that were captured and where they were" \
            " captured from"
        super().__init__(name=name, filename=filename)
        self.writer = writer


    def run(self, f):
        """
        Writes the list of files in the FileAggregator that was given to
        __init__() to the given file, encoding it in UTF-8, replacing errors.
        *f* must be a file object opened for binary writing to which the string
        will be written
        """
        filenames = sorted(self.writer.files, key=lambda x: x.lower())
        for filename in filenames:
            description = self.writer.files[filename]
            line = "{} -- {}".format(filename, description)
            write_line_to_binary_file(f, line)

################################################################################

class WarningsLogCapture(LogCapture):
    """
    An implementation of LogCapture that writes a list of warnings to a file.
    """

    def __init__(self, warnings, filename="warnings.txt"):
        """
        Initializes a new instance of this class.
        *warnings* must be a list of strings whose values are the warnings to
        write to the file in run().
        *filename* must be a string whose value is the name of the log file
        as it will be included when all of the logs are gathered together;
        default: warnings.txt
        """
        name = "the list of warnings that occurred during capturing of " \
            "the log files"
        super().__init__(name=name, filename=filename)
        self.warnings = warnings


    def run(self, f):
        """
        Writes the strings from the warnings list that was given to __init__()
        to the given file, encoding it in UTF-8, replacing errors.
        *f* must be a file object opened for binary writing to which the string
        will be written
        """
        warnings = tuple(self.warnings) # make a local copy
        if not warnings:
            return self.DISCARD_NO_OUTPUT
        else:
            for (number, warning) in enumerate(warnings, start=1):
                line = "Warning #{}: {}".format(number, warning)
                write_line_to_binary_file(f, line)


    def enabled(self):
        """
        Returns True if there is at least one warning to be logged.
        """
        return len(self.warnings) > 0

################################################################################

def get_standard_log_capturers(include_non_minimal=True):
    """
    A generator that yields newly-created LogCapture instances, each one being
    a standard log capturer.
    *include_non_minimal* will be evaluated as a boolean; if it evaluates to
    True (the default) then all of the standard log capturers will be returned;
    if False then only the log capturers that are both unique to the Android
    Runtime and are absolutely required will be returned.
    """
    f = open(get_android_base_path("native/scripts/logs_minimal.txt"), 'r')
    lines = f.readlines()
    f.close()
    for line in lines:
        line = line.strip()
        print("adding file to capture: {}".format(line))
        yield FileLogCapture(line)

################################################################################

class FileAggregator:
    """
    An abstract base class that defines the interface that is used to aggregate
    log files into a single, cohesive unit.

    This class implements the context manager protocol and therefore may be
    used a "with" statement, precluding the need to explicitly invoke open()
    and close().
    """

    def __init__(self, path, path_name=None, permissions=None):
        """
        Initializes a new instance of this class.
        *path* must be a string whose value is the path of the location in which
        the files should be aggregated; subclasses may allow None.
        *path_name* must be a string whose value is the string to display to
        the user instead of the given path; if None (the default) then path
        will be used; this is primarily useful to give a nice description in
        the case that path is None.
        *permissions* must be an integer whose value will be used as the
        permissions to set on any files and/or directories created by this
        object using os.chmod(); may be None (the default) to not explicitly set
        the permissions.
        """
        self.path = path
        self.path_name = path if path_name is None else path_name
        self.permissions = permissions
        self.files = {}


    def open(self):
        """
        Prepares this object for having files added to it.
        This method must be invoked before add().
        Subclasses may override this method if one-time initialization needs
        to occur.

        The implementation of this method in this class does nothing.
        It is the job of subclasses to provide the implementation, if required.
        """
        pass


    def close(self):
        """
        Closes this object from having files added to it.
        This method should be invoked after the final add() in order to ensure
        that any unwritten data is flushed.
        The close() method may be called multiple times, and if this object is
        already in a "closed" state then this method does nothing.

        The implementation of this method in this class does nothing.
        It is the job of subclasses to provide the implementation, if required.
        """
        pass


    def add(self, filename, path=None, description=None):
        """
        Adds a file to this object's list of aggregated files.

        *filename* must be a string whose value is the name of the file that
        will be created in the aggregation.
        *path* must be a string whose value is the path of the file whose
        contents are to be added to the aggregation with the given filename;
        may be None (the default) in which case this method instead
        returns a newly-created file object to which the contents of the file
        are to be written.
        *description* must be a string whose value is a human-friendly
        description of the file's contents.

        Returns either None or a newly-created file object opened in binary
        mode for writing.  The case where None is returned occurs if and only
        if the given path is not None.  In this case the contents of the file
        at the given path will be copied into the aggregation; the caller need
        not do anything more with respect to adding the given file to the
        aggregation, namely invoking commit() or rollback() is not required.

        Otherwise, if the given path was None, then a newly-created file object
        opened for binary writing is returned.  The caller's job is to write
        the contents of the aggregated file into the returned file object and
        then, when complete, invoke commit() or rollback() with the returned
        file object. The caller may invoke close() on the returned file, but it
        is not required; however, the caller must cease using it after invoking
        commit() or rollback(). The returned file object must have a "path"
        attribute, whose string value is the path of the file to which it writes.

        The implementation of this method in this class adds the given file
        information to self.files with filename as the key and description as
        the value.  Therefore, subclasses must invoke this method when
        overriding it to ensure that files get logged appropriately.
        """
        self.files[filename] = description


    def remove(self, filename):
        """
        Removes a file from this object's internal list of added files.

        This method is intended to be invoked only by subclasses, such as in
        the scenario where add() is invoked but then the actual add operation
        fails and the record of the file needs to be removed.

        If the given filename is not mapped then this method does nothing.

        *filename* must be the same value that was specified to add().
        """
        try:
            del self.files[filename]
        except KeyError:
            pass # filename was not added; ignore, as documented


    def commit(self, f):
        """
        Commits the changes of the given file into the aggregation.
        *f* must be a file object that was returned by a previous call to add().
        When this method returns, the given file object will be in an undefined
        state; any future use of the file object yields undefined results.

        The implementation of this method in this class does nothing.
        It is the job of subclasses to provide the implementation.
        """
        pass


    def rollback(self, f, reason=None):
        """
        Rolls back the changes of the given file, removing it from the
        aggregation.
        *f* must be a file object that was returned by a previous call to add().
        When this method returns, the given file object will be in an undefined
        state; any future use of the file object yields undefined results.
        *reason* must be a string whose value may be presented to the user to
        explain why the rollback operation is occurring instead of a commit; may
        be None (the default) to indicate that no reason applies or is known.

        The implementation of this method in this class does nothing.
        It is the job of subclasses to provide the implementation.
        """
        pass


    def secure_open_file_for_writing(self, path):
        """
        Opens a file in "wb" mode, setting its permissions to self.permissions.
        Using this method instead open() followed by os.chmod() removes the
        brief moment of vulnerability that exists after the file is created and
        before its permissions are set.  If self.permissions is None, then this
        method simply calls open() to use the default permissions.
        *path* must be a string whose value is the path of the file to open.
        Returns a newly-created file object.
        Raises IOError or OSError on error.
        """
        mode = os.O_WRONLY | os.O_CREAT
        try:
            mode |= os.O_BINARY
        except AttributeError:
            pass # current platform does not support O_BINARY; oh well

        try:
            if self.permissions is None:
                fd = os.open(path, mode)
            else:
                fd = os.open(path, mode, self.permissions)
        except (IOError, OSError) as e:
            raise self.Error("unable to open file for writing: {} ({})"
                .format(path, e.strerror))

        f = os.fdopen(fd, "wb")
        return f


    def __enter__(self):
        self.open()
        return self


    def __exit__(self, type, value, tb):
        self.close()


    class Error(Exception):
        """
        Exception raised when an error occurs in this class.
        """
        pass

################################################################################

class ZipFileAggregator(FileAggregator):
    """
    An implementation of FileAggregator that aggregates files into a ZIP file.
    """

    def open(self):
        """
        Opens the ZIP file in preparation for files being added to it.
        """
        print("Creating {}".format(self.path))
        f = self.secure_open_file_for_writing(self.path)
        try:
            zf = zipfile.ZipFile(f, mode="w", compression=zipfile.ZIP_DEFLATED)
        except:
            # make sure to close the file if zipfile.ZipFile() fails
            f.close()
            raise
        else:
            self.f = f
            self.zf = zf


    def close(self):
        """
        Closes this object from having files added to it.
        This method should be invoked after the final add() in order to ensure
        that any unwritten data is flushed.
        Subclasses may override this method if one-time closing needs to occur.
        """
        f = self.f
        zf = self.zf
        self.f = None
        self.zf = None

        try:
            if zf is not None:
                zf.close()
        finally:
            if f is not None:
                f.close()


    def add(self, filename, path=None, description=None):
        """
        Adds a file to this zip file.

        *filename* must be a string whose value is the name of the file that
        will be created in the zip file.
        *path* must be a string whose value is the path of the file whose
        contents are to be added to the ZIP file with the given filename;
        may be None (the default) in which case this method instead
        returns a newly-created file object to which the contents of the file
        are to be written.
        *description* must be a string whose value is a human-friendly
        description of the file's contents.

        See the documentation of this method in the superclass for further
        details.
        """
        super().add(filename, path=path, description=description)

        # The zipfile.ZipFile.write() method has a bug where it raises
        #    struct.error: ushort format requires 0 <= number <= USHRT_MAX
        # if the timestamp of the file is earlier than the year 1980.
        # To work around this, use an auxiliary file if the given path
        # has such a problematic timestamp
        if path is not None:
            try:
                p_stat = os.stat(path)
            except OSError:
                # odd... an error will probably occur later on
                pass
            else:
                st_mtime_struct = time.localtime(p_stat.st_mtime)
                if st_mtime_struct.tm_year < 1980:
                    path = None

        # add the file directly into the zip file, if possible
        if path is not None:
            if not os.path.exists(path):
                self.remove(filename)
                raise self.Error("file not found: {}".format(path))

            print("Adding {} to {} from {}".format(filename, self.path,
                path))
            try:
                self.zf.write(path, arcname=filename)
            except IOError as e:
                raise self.Error("error writing {} to ZIP file {}: {}"
                    .format(path, self.path, e))

            return None

        # otherwise, use an auxiliary file which will be added to the zip
        # file upon commit()
        else:
            (fd, path) = tempfile.mkstemp()
            f = os.fdopen(fd, "wb")
            f.path = path
            f.zip_filename = filename
            print("Generating {} from {}".format(filename, description))
            f.zip_add_message = "Adding {} to {}".format(filename, self.path)
            return f


    def commit(self, f):
        """
        Commits the changes of the given file into the aggregation.
        *f* must be a file object that was returned by a previous call to add().
        When this method returns, the given file object will be in an undefined
        state; any future use of the file object yields undefined results.
        """
        path = f.path
        filename = f.zip_filename
        try:
            f.close()
            print(f.zip_add_message)
            self.zf.write(path, filename)
        finally:
            os.unlink(path)


    def rollback(self, f, reason=None):
        """
        Rolls back the changes of the given file, removing it from the
        aggregation.
        *f* must be a file object that was returned by a previous call to add().
        When this method returns, the given file object will be in an undefined
        state; any future use of the file object yields undefined results.
        *reason* must be a string whose value may be presented to the user to
        explain why the rollback operation is occurring instead of a commit; may
        be None (the default) to indicate that no reason applies or is known.
        """
        try:
            self.remove(f.zip_filename)
        finally:
            # just delete the temporary file; we don't need it anymore
            try:
                f.close()
            finally:
                try:
                    os.unlink(f.path)
                finally:
                    reason_str = "" if not reason \
                        else " because {}".format(reason)
                    print("Not adding {} to {}{}"
                        .format(f.zip_filename, self.path, reason_str))

################################################################################

class DirectoryAggregator(FileAggregator):
    """
    An implementation of FileAggregator that aggregates files into a directory.
    This class can gracefully handle the case where the path is None, which
    simply uses the current directory as the output directory.
    """

    def open(self):
        """
        Creates the directory if it does not exist.
        """
        if self.path is not None and not os.path.isdir(self.path):
            print("Creating directory {}".format(self.path))
            try:
                os.makedirs(self.path)
            except (IOError, OSError) as e:
                raise self.Error("unable to create directory: {} ({})"
                    .format(self.path, e.strerror)) from e

            # set the permissions on the created directory; ensure that all read
            # permissions are accompanied by execute permissions, as read
            # without execute does not make much sense
            permissions = self.permissions
            if permissions is not None:
                if (permissions & 0o400) == 0o400:
                    permissions |= 0o100
                if (permissions & 0o040) == 0o040:
                    permissions |= 0o010
                if (permissions & 0o004) == 0o004:
                    permissions |= 0o001

                try:
                    os.chmod(self.path, permissions)
                except OSError as e:
                    raise self.Error("unable to set permissions of {} to {}: {}"
                        .format(path, permissions, e))


    def close(self):
        """
        Does nothing.
        """
        pass


    def add(self, filename, path=None, description=None):
        """
        Adds a file to the directory.

        *filename* must be a string whose value is the name of the file that
        will be created in the directory.
        *path* must be a string whose value is the path of the file whose
        contents are to be copied to the directory to a file with the given
        filename; may be None (the default) in which case this method instead
        returns a newly-created file object to which the contents of the file
        are to be written.
        *description* must be a string whose value is a human-friendly
        description of the file's contents.

        See the documentation of this method in the superclass for further
        details.
        """
        super().add(filename, path=path, description=description)
        if self.path is None:
            dest_path = filename
        else:
            dest_path = os.path.join(self.path, filename)

        if path is not None:
            if not os.path.exists(path):
                self.remove(filename)
                raise self.Error("file not found: {}".format(path))

            print("Copying {} to {}".format(path, dest_path))
            try:
                with open(path, "rb") as infile:
                    with self.secure_open_file_for_writing(dest_path) as outfile:
                        shutil.copyfileobj(infile, outfile)
            except (IOError, OSError) as e:
                raise self.Error("error copying {} to {}: {}"
                    .format(path, dest_path, e))

            return None

        else:
            print("Generating {} from {}".format(dest_path, description))
            f = self.secure_open_file_for_writing(dest_path)
            f.orig_filename = filename
            f.path = dest_path
            return f


    def commit(self, f):
        """
        Commits the changes of the given file into the aggregation.
        *f* must be a file object that was returned by a previous call to add().
        When this method returns, the given file object will be in an undefined
        state; any future use of the file object yields undefined results.
        """
        f.close()


    def rollback(self, f, reason=None):
        """
        Rolls back the changes of the given file, removing it from the
        aggregation.
        *f* must be a file object that was returned by a previous call to add().
        When this method returns, the given file object will be in an undefined
        state; any future use of the file object yields undefined results.
        *reason* must be a string whose value may be presented to the user to
        explain why the rollback operation is occurring instead of a commit; may
        be None (the default) to indicate that no reason applies or is known.
        """
        try:
            self.remove(f.orig_filename)
        finally:
            # just delete the temporary file; we don't need it anymore
            try:
                f.close()
            finally:
                os.unlink(f.path)
                reason_str = "" if not reason else " because {}".format(reason)
                print("Deleted {}{}".format(f.path, reason_str))

################################################################################

class MyArgumentParser(argparse.ArgumentParser):
    """
    Parses the command-line arguments for this application.
    """

    USAGE = "%(prog)s [options] [filters]"
    MESSAGE_FILENAME = "message.txt"

    def __init__(self):
        """
        Initializes a new instance of this class.
        """
        super().__init__(usage=self.USAGE, description=__doc__,
            formatter_class=argparse.RawDescriptionHelpFormatter)

        log_capturers = self.get_standard_log_capturer_name_value_pairs()
        self.log_capturers = {}
        for (log_capturer_name, log_capturer) in log_capturers:
            self.log_capturers[log_capturer_name.lower()] = log_capturer

        self._add_arguments()


    def _add_arguments(self):

        self.add_argument(
            "filters",
            action=self.PositionalLogFiltersAction,
            nargs="*",
            help="""The list of logs to capture. These positional parameters
            may be used as a shortform of -a/--additional-file, -i/--include,
            and -x/--exclude.  Each value will first be checked if it is equal
            to one of the built-in log names, as listed by --show-logs; if it
            is equal then the effect is the same as specifying --include with
            that value.  Otherwise, it is the same as specifying
            --additional-file with the value.  The exception is if the name ends
            with the minus sign character (eg. "logcat-"), in which case it
            behaves as if specified to --exclude.
            """
        )

        output_group = self.add_argument_group("Output File Options")

        output_group.add_argument(
            "-o", "--output-path",
            help="""The path to which the logs will be written.
            By default, logs are written to the current directory.
            If -z is specified, then this value is taken as the path of the
            ZIP file to create, defaulting to logs.txt."""
        )

        output_group.add_argument(
            "-s", "--shared",
            action="store_const",
            const="/accounts/1000/shared/downloads",
            default=None,
            help="""If the output file is a relative path, then use %(const)s
            as the base directory instead of the current directory.
            In this location, the output can be easily copied to a connected
            PC using the network drive registered when the USB cable is
            connected."""
        )

        output_group.add_argument(
            "-z", "--output-to-zip",
            action="store_true",
            dest="zip_output",
            default=False,
            help="""Write output files to a ZIP file instead of a directory;
            this option overrides -d/--output-to-dir if previously specified."""
        )

        output_group.add_argument(
            "-d", "--output-to-dir",
            action="store_false",
            dest="zip_output",
            default=False,
            help="""Write output files to a directory instead of a ZIP file.
            The directory will be created if it does not exist.
            This is the default behaviour, but is provided as a means for
            reversing the effects of -z/--output-to-zip if previously
            specified."""
        )

        output_group.add_argument(
            "-m", "--message",
            action=self.MessageLogAction,
            help="""Leave a message for yourself in a file just like it was
            another capture log file. This is a great way to include a little
            note to remind yourself what exactly the purpose was of capturing
            the log in the first place. The file will be called "{}".
            """.format(self.MESSAGE_FILENAME)
        )

        output_group.add_argument(
            "-c", "--chmod",
            type=self.chmod_type,
            metavar="MODE",
            help="""The permissions to set on log files that are created;
            this value must be an octal number as recognized by the Unix "chmod"
            command, such as 755 for (-rwxr-xr-x) or 644 for (-rw-r--r--);
            default: 600 (-rw-------)"""
        )

        filter_group = self.add_argument_group("Log Filtering Options")

        filter_group.add_argument(
            "-a", "--additional-file",
            action=self.AdditionalLogAction,
            type=FileLogCapture,
            metavar="FILE",
            help="""Additional log files to capture beyond the defaults.
            This option is provided as a more-explicit alternate to simply
            specifying the filename as positional parameter, and also allows
            capturing a log file whose name is equal to one of the built-in
            log names."""
        )

        filter_group.add_argument(
            "-i", "--include",
            action=self.IncludeLogAction,
            metavar="LOG_NAME",
            help="""Add a log to the list of logs to be captured;
            The value must be equal to the name or alias of one of the built-in
            logs listed by --show-logs, otherwise an error is reported;
            this error can be suppressed by specifying --allow-missing-includes
            prior to this argument"""
        )

        filter_group.add_argument(
            "-x", "--exclude",
            action=self.ExcludeLogAction,
            metavar="LOG_NAME",
            help="""Removes a log from the list of logs to be captured;
            The value must be equal to the name or alias of one of the built-in
            logs listed by --show-logs or the name of a file that was previously
            added to the list of logs via --additional-file; if no match is
            found then this argument has no effect"""
        )

        minimal_logs_str = ", ".join(next(self.get_log_capturer_names(x))
            for x in self.IncludeMinimalAction.get_minimal_log_capturers())
        filter_group.add_argument(
            "--include-minimal",
            action=self.IncludeMinimalAction,
            nargs=0,
            help="""Include a minimal set of Android-specific logs;
            this is equivalent to invoking --include
            with each of the following logs: {};
            this option is designed for when this application is used
            as part of a larger log-capturing application
            which already captures system-level logs""".format(minimal_logs_str)
        )

        filter_group.add_argument(
            "--allow-missing-includes",
            action="store_true",
            default=False,
            help="""Silently ignore non-existing logs specified to subsequent
            -i/--include arguments; by default, this scenario would cause this
            application to exit immediately and report an error, but if this
            option is specified then no error is reported and the script
            continues as if capturing the missing log is a no-op"""
        )

        filter_group.add_argument(
            "--no-allow-missing-includes",
            action="store_false",
            dest="allow_missing_includes",
            default=False,
            help="""Reverse the effects of --allow-missing-includes if
            previously specified"""
        )

        commands_group = self.add_argument_group("Auxillary Commands")

        commands_group.add_argument(
            "-l", "--show-logs",
            action=self.ShowLogsAction,
            nargs=0,
            help="""Print the default list of logs that are captured
            then exit"""
        )

        commands_group.add_argument(
            "--show-minimal-logs",
            action=self.ShowMinimalLogsAction,
            nargs=0,
            help="""Print the list of logs that are included by
            --include-minimal then exit"""
        )

        commands_group.add_argument(
            "--version",
            action="version",
            version=VERSION,
            help="""Print the version of this application then exit"""
        )


    def parse_args(self, args=None):
        """
        Parses arguments and returns a newly-created LogCaptureApplication.
        *args* must be a list of strings will be specified to this method in
        the superclass; may be None (the default) to have the superclass
        choose the args to parse.
        Returns a newly-created LogCaptureApplication based on the parsed
        arguments.
        """
        namespace = self.Namespace()
        super().parse_args(args=args, namespace=namespace)
        app = namespace.create_application()
        return app


    @staticmethod
    def chmod_type(s):
        """
        Argument type for the --chmod argument, which accepts an integer in
        octal as a string.
        *s* must be a string whose value will be converted from octal to int.
        Returns the int equivalent of the given octal string, suitable for
        specifying to os.chmod().
        """
        try:
            return int(s, 8)
        except ValueError:
            raise argparse.ArgumentTypeError("invalid octal number: {}"
                .format(s))


    @classmethod
    def get_standard_log_capturer_name_value_pairs(cls):
        """
        A generator that yields 2-tuples (name, log_capturer) where "name"
        is a string whose value is a name for the LogCapture object log_capturer
        """
        for log_capturer in get_standard_log_capturers():
            for name in cls.get_log_capturer_names(log_capturer):
                yield (name, log_capturer)


    @staticmethod
    def get_log_capturer_names(log_capturer):
        """
        A generator function that yields all strings that are names of the
        given LogCapture object when specified on the command line.
        *log_capturer* must be a LogCapture object whose names to return.
        """
        yield log_capturer.filename
        (basename, unused_ext) = os.path.splitext(log_capturer.filename)
        yield basename


    class ShowLogsAction(argparse.Action):
        """
        An action that shows the IDs of the logs, then exits.
        """
        def __call__(self, parser, namespace, values, option_string=None):
            log_capturers = self.get_log_capturers(parser)
            for log_capturer in log_capturers:
                names = parser.get_log_capturer_names(log_capturer)
                names = discard_duplicates(names)
                primary_name = next(names)
                line = "{} -- {}".format(primary_name, log_capturer.description)

                aliases_str = ", ".join(names)
                if aliases_str:
                    line += " (aliases: {})".format(aliases_str)

                print(line)

            parser.exit(0)


        def get_log_capturers(self, parser):
            """
            Returns an iterator over the log capturers to show.
            *parser* must be the parser object specified to __call__().
            The implementation of this method in this class simply returns
            get_standard_log_capturers(), but this may be overridden by
            subclasses.
            """
            return get_standard_log_capturers()


    class ShowMinimalLogsAction(ShowLogsAction):
        """
        An action that shows the IDs of the logs included by
        IncludeMinimalAction, then exits.
        """

        def get_log_capturers(self, parser):
            """
            Overridden to return the minimal logs for displaying.
            """
            return parser.IncludeMinimalAction.get_minimal_log_capturers()


    class LogCapturersListModifierAction(argparse.Action):
        """
        An action that adds or removes one or more LogCapture objects from the
        list of log capturers.  Subclasses are expected to implement __call__().
        """

        @staticmethod
        def get_log_capturers(namespace, populate_if_empty=None):
            """
            Gets the list of LogCapture objects that have been added to the
            list so far in the parsing.
            *namespace* must be the value that was given to the caller for the
            namespace argument; the list of LogCapture objects will be taken
            from or created in it.
            *populate_if_empty* will be evaluated as a boolean, and is only
            relevant if this is the list of LogCapture objects for the given
            namespace is uninitialized; if True then the list will be populated
            with the standard LogCapture objects prior to being returned; if
            False then an empty list will be used and returned; if None (the
            default) then None is returned in this case.

            Returns a list of LogCapture objects from the given namespace which
            may be modified by the caller to affect the list of parsed log
            capturers; returns None if and only if the list of LogCapture
            objects is not initialized in the given namespace and
            populate_if_empty is None.
            """
            log_capturers = namespace.log_capturers
            if log_capturers is None and populate_if_empty is not None:
                if populate_if_empty:
                    log_capturers = get_standard_log_capturers()
                    log_capturers = list(log_capturers)
                else:
                    log_capturers = []
                namespace.log_capturers = log_capturers
            return log_capturers


    class IncludeLogAction(LogCapturersListModifierAction):
        """
        An action that adds a log to the list of LogCapturers.
        """
        def __call__(self, parser, namespace, value, option_string=None):
            log_capturers = self.get_log_capturers(namespace,
                populate_if_empty=False)

            value_lc = value.lower()
            try:
                log_capturer = parser.log_capturers[value_lc]
            except KeyError:
                if not namespace.allow_missing_includes:
                    parser.error("unknown log specified for {}: {}"
                        .format(option_string, value))
            else:
                log_capturers.append(log_capturer)


    class ExcludeLogAction(LogCapturersListModifierAction):
        """
        An action that removes a log from the list of LogCapturers.
        """
        def __call__(self, parser, namespace, value, option_string=None):
            log_capturers = self.get_log_capturers(namespace,
                populate_if_empty=True)

            value_lc = value.lower()
            i = len(log_capturers) - 1
            while i >= 0:
                log_capturer = log_capturers[i]
                for name in parser.get_log_capturer_names(log_capturer):
                    if value_lc == name.lower():
                        del log_capturers[i]
                        break
                i -= 1


    class AdditionalLogAction(LogCapturersListModifierAction):
        """
        An action that adds a FileLogCapturer to the list of LogCapturers.
        """
        def __call__(self, parser, namespace, value, option_string=None):
            log_capturers = self.get_log_capturers(namespace,
                populate_if_empty=True)
            log_capturers.append(value)


    class PositionalLogFiltersAction(LogCapturersListModifierAction):
        """
        An action that converts strings to LogCapture objects then either adds
        them to or removes them from the list of log capturers.
        """
        def __call__(self, parser, namespace, values, option_string=None):
            for value in values:
                if value.endswith("-"):
                    action_value = value[:-1]
                    action = parser.ExcludeLogAction
                elif value.lower() in parser.log_capturers:
                    action_value = value
                    action = parser.IncludeLogAction
                else:
                    action = parser.AdditionalLogAction
                    action_value = FileLogCapture(value)

                action.__call__(action, parser, namespace, action_value)


    class IncludeMinimalAction(LogCapturersListModifierAction):
        """
        An action that is equivalent to including a minimal set of logs.
        """

        def __call__(self, parser, namespace, value, option_string=None):
            log_capturers = self.get_log_capturers(namespace,
                populate_if_empty=False)
            minimal_log_capturers = self.get_minimal_log_capturers()
            log_capturers.extend(minimal_log_capturers)


        @staticmethod
        def get_minimal_log_capturers():
            return get_standard_log_capturers(include_non_minimal=False)


    class MessageLogAction(argparse.Action):
        """
        An action that adds a StringLogCapturer to the list of LogCapturers.
        """
        def __call__(self, parser, namespace, value, option_string=None):
            name = "the message specified to {} on the command line".format(
                option_string)
            filename = parser.MESSAGE_FILENAME
            log = StringLogCapture(name=name, filename=filename, s=value)
            namespace.extra_log_capturers.append(log)


    class Namespace(argparse.Namespace):
        """
        Custom namespace used by this class.
        """

        def __init__(self, *args, **kwargs):
            """
            Initializes a new instance of this class.
            """
            super().__init__(*args, **kwargs)
            self.log_capturers = None
            self.extra_log_capturers = []


        def create_application(self):
            """
            Creates and returns a new instance of LogCaptureApplication based
            on the attributes of this object.
            """
            output_path = self.output_path
            if output_path is None and self.zip_output:
                output_path = "logs.zip"

            if self.shared:
                if output_path is None:
                    output_path = self.shared
                elif not os.path.isabs(output_path):
                    output_path = os.path.join(self.shared, output_path)

            permissions = self.chmod
            if permissions is None:
                permissions = 0o600 # user-only readable and writable

            if self.zip_output:
                output_writer = ZipFileAggregator(output_path,
                    permissions=permissions)
            else:
                if output_path is None:
                    output_path_name = "the current directory"
                else:
                    output_path_name = None
                output_writer = DirectoryAggregator(path=output_path,
                    path_name=output_path_name, permissions=permissions)

            log_capturers = self.log_capturers
            if log_capturers is None:
                log_capturers = list(get_standard_log_capturers())
            log_capturers.extend(self.extra_log_capturers)

            app = LogCaptureApplication(log_capturers, output_writer)
            return app

################################################################################

def discard_duplicates(iterable):
    """
    A generator function that walks over the element of the given iterable,
    yielding each unique one.  Each element must be hashable.
    """
    used = set()
    for element in iterable:
        if element not in used:
            used.add(element)
            yield element

################################################################################

def count_elements(iterable, max=0):
    """
    Counts the number of elements in the given iterable.
    This function simply iterates over the elements of the given iterable and
    keeps track of how many it encounters, returning that count.

    *iterable* must be an iterable whose elements to count.
    *max* must be an integer that is strictly greater than zero whose value is
    the maximum number of elements to count; if 0 (the default), or any
    value that evaluates to False, then all elements in the given iterable are
    consumed.

    Returns an integer whose value is the number of elements that were
    encountered.  If max is not None then this value will be less than or equal
    to max.
    """
    num_elements = 0
    for unused in iterable:
        num_elements += 1
        if max and num_elements >= max:
            break
    return num_elements

################################################################################

def get_android_base_path(path):
    return os.path.join(ANDROID_BASE_DIR, path)

################################################################################

def write_line_to_binary_file(f, line):
    for cur_line in (line, os.linesep):
        cur_line_encoded = cur_line.encode("UTF-8", errors="ignore")
        f.write(cur_line_encoded)

################################################################################

if __name__ == "__main__":
    try:
        exit_status = main()
    except KeyboardInterrupt:
        print("ERROR: application terminated by keyboard interrupt",
            file=sys.stderr)
        exit_status = 1

    sys.exit(exit_status)
