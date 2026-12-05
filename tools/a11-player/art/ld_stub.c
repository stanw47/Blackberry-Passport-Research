/* ld-android stub: Android's linker is not a loadable DSO.  QNX libdl.so
 * NEEDs it, but the only symbols it wants are the __loader_* weak refs that
 * liba11compat.so provides.  This stub satisfies the NEEDED entry. */
void ld_android_stub(void) { }
