/* libandroid_stub.c - minimal NDK JNI surface for the A11 player.
 *
 * libhwui dlopen()s "libandroid.so" and resolves these helpers directly.
 * The full A11 libandroid.so is not present in the player payload, and the
 * 4.3 one is the wrong ABI.  Providing the three entry points lets Bitmap
 * registration complete.  Hardware-buffer paths are unused by the software
 * renderer; the ANativeWindow helper is only reached when an app creates a
 * real Surface, which the player's software UI does not do.
 */
void *AHardwareBuffer_fromHardwareBuffer(void *env, void *obj)
{
    (void)env;
    (void)obj;
    return 0;
}

void *AHardwareBuffer_toHardwareBuffer(void *env, void *buf)
{
    (void)env;
    (void)buf;
    return 0;
}

void *ANativeWindow_fromSurface(void *env, void *surface)
{
    (void)env;
    (void)surface;
    return 0;
}
