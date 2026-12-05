/* Minimal ABI stubs for Android system libraries missing from the trimmed
 * A11 root.  These let libtmessages.49.so load; features that actually use
 * assets, bitmaps, or OpenSL will fail gracefully later. */
void *AAssetManager_fromJava(void *env, void *assetManager) { (void)env; (void)assetManager; return 0; }
void *AAssetManager_open(void *mgr, const char *filename, int mode) { (void)mgr; (void)filename; (void)mode; return 0; }
int AAsset_read(void *asset, void *buf, int count) { (void)asset; (void)buf; (void)count; return 0; }
void AAsset_close(void *asset) { (void)asset; }

void *ANativeWindow_fromSurface(void *env, void *surface) { (void)env; (void)surface; return 0; }
int ANativeWindow_lock(void *window, void *out, void *rect) { (void)window; (void)out; (void)rect; return 0; }
void ANativeWindow_unlockAndPost(void *window) { (void)window; }
void ANativeWindow_release(void *window) { (void)window; }
void ANativeWindow_setBuffersGeometry(void *window, int w, int h, int format) { (void)window; (void)w; (void)h; (void)format; }

int AndroidBitmap_getInfo(void *env, void *jbitmap, void *info) { (void)env; (void)jbitmap; (void)info; return -1; }
int AndroidBitmap_lockPixels(void *env, void *jbitmap, void **addrPtr) { (void)env; (void)jbitmap; if (addrPtr) *addrPtr = 0; return -1; }
int AndroidBitmap_unlockPixels(void *env, void *jbitmap) { (void)env; (void)jbitmap; return -1; }

void ATrace_beginSection(const char *name) { (void)name; }
void ATrace_endSection(void) { }

void *SL_IID_ENGINE;
void *SL_IID_ANDROIDCONFIGURATION;
void *SL_IID_ANDROIDSIMPLEBUFFERQUEUE;
void *SL_IID_BUFFERQUEUE;
void *SL_IID_PLAY;
void *SL_IID_RECORD;
void *SL_IID_VOLUME;
int slCreateEngine(void *obj, int numOptions, void *options, int numInterfaces, void *interfaces, void *required) {
    (void)obj; (void)numOptions; (void)options; (void)numInterfaces;
    (void)interfaces; (void)required; return -1;
}
