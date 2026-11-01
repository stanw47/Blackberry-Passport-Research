package android.provider;

import android.content.ContentResolver;
import android.net.Uri;
import android.util.Size;

import java.io.File;

/**
 * Minimal boot-classpath MediaStore shim.
 *
 * The staged framework.jar is a reduced build and does not define
 * android.provider.MediaStore, while jobscheduler's JobStatus and a few
 * framework classes reference it (notably
 * MediaStore.Images.Media.EXTERNAL_CONTENT_URI).  Without this class the
 * JobStatus static initializer throws NoClassDefFoundError, which breaks
 * JobScheduler scheduling; StorageManagerService.handleSystemReady()
 * schedules the fstrim idler job on a handler thread at boot phase 550, so
 * that failure would be fatal.
 *
 * Only the members observed in framework.jar/services.jar references are
 * implemented.  This class lives in faketest.jar on the boot classpath.
 */
public final class MediaStore {
    public static final String AUTHORITY = "media";
    public static final String VOLUME_EXTERNAL = "external";
    public static final String VOLUME_EXTERNAL_PRIMARY = "external_primary";
    public static final String VOLUME_INTERNAL = "internal";

    private MediaStore() {
    }

    public static String getVolumeName(Uri uri) {
        if (uri == null) {
            return VOLUME_EXTERNAL;
        }
        String s = uri.toString();
        if (s.contains("/internal/")) {
            return VOLUME_INTERNAL;
        }
        return VOLUME_EXTERNAL;
    }

    public static Uri scanFile(ContentResolver cr, File file) {
        return null;
    }

    public interface MediaColumns {
        String _ID = "_id";
        String _DATA = "_data";
        String _SIZE = "_size";
        String _DISPLAY_NAME = "_display_name";
        String MIME_TYPE = "mime_type";
        String TITLE = "title";
        String DATE_ADDED = "date_added";
        String DATE_MODIFIED = "date_modified";
    }

    public static final class Images {
        public static final class Media implements MediaColumns {
            public static final Uri EXTERNAL_CONTENT_URI =
                    Uri.parse("content://media/external/images/media");
            public static final Uri INTERNAL_CONTENT_URI =
                    Uri.parse("content://media/internal/images/media");

            public static Uri getContentUri(String volumeName) {
                return Uri.parse("content://media/" + volumeName + "/images/media");
            }
        }

        public static final class Thumbnails {
            public static final int MINI_KIND = 1;
            public static final int FULL_SCREEN_KIND = 2;
            public static final int MICRO_KIND = 3;

            public static Size getKindSize(int kind) {
                return new Size(96, 96);
            }
        }
    }

    public static final class Video {
        public static final class Media implements MediaColumns {
            public static final Uri EXTERNAL_CONTENT_URI =
                    Uri.parse("content://media/external/video/media");
            public static final Uri INTERNAL_CONTENT_URI =
                    Uri.parse("content://media/internal/video/media");

            public static Uri getContentUri(String volumeName) {
                return Uri.parse("content://media/" + volumeName + "/video/media");
            }
        }
    }

    public static final class Audio {
        public static final class Media implements MediaColumns {
            public static final Uri EXTERNAL_CONTENT_URI =
                    Uri.parse("content://media/external/audio/media");
            public static final Uri INTERNAL_CONTENT_URI =
                    Uri.parse("content://media/internal/audio/media");

            public static Uri getContentUri(String volumeName) {
                return Uri.parse("content://media/" + volumeName + "/audio/media");
            }
        }
    }

    public static final class Files {
        public static Uri getContentUri(String volumeName) {
            return Uri.parse("content://media/" + volumeName + "/file");
        }
    }
}
