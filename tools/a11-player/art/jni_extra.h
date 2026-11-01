static void j_void(void) {}
static int j_int(void) { return 0; }
/* Fabricated SurfaceControl handles must not look like real native pointers:
 * a small non-zero token (the old 0x1000) was later passed to real
 * libandroid_runtime code, which called RefBase::incStrong(0x1000) and
 * SIGSEGV'd.  Return 0 so Java's isValid()/null checks reject the fake
 * object instead of using it as a pointer. */
static long long j_long(void) { return 0; }
static int j_bool(void) { return 0; }
static float j_float(void) { return 0.0f; }
static double j_double(void) { return 0.0; }
static void *j_obj(void) { return 0; }
static const struct { const char *name; const char *sig; void *fn; } jx0[] = {
  {"nativeAcquireFrameRateFlexibilityToken","()J",(void*)&j_long},
  {"nativeApplyTransaction","(JZ)V",(void*)&j_void},
  {"nativeCaptureLayers","(Landroid/os/IBinder;JLandroid/graphics/Rect;F[JI)Landroid/view/SurfaceControl$ScreenshotGraphicBuffer;",(void*)&j_obj},
  {"nativeClearAnimationFrameStats","()Z",(void*)&j_bool},
  {"nativeClearContentFrameStats","(J)Z",(void*)&j_bool},
  {"nativeCopyFromSurfaceControl","(J)J",(void*)&j_long},
  {"nativeCreate","(Landroid/view/SurfaceSession;Ljava/lang/String;IIIIJLandroid/os/Parcel;)J",(void*)&j_long},
  {"nativeCreateDisplay","(Ljava/lang/String;Z)Landroid/os/IBinder;",(void*)&j_obj},
  {"nativeCreateTransaction","()J",(void*)&j_long},
  {"nativeDeferTransactionUntil","(JJJJ)V",(void*)&j_void},
  {"nativeDeferTransactionUntilSurface","(JJJJ)V",(void*)&j_void},
  {"nativeDestroyDisplay","(Landroid/os/IBinder;)V",(void*)&j_void},
  {"nativeDisconnect","(J)V",(void*)&j_void},
  {"nativeGetActiveColorMode","(Landroid/os/IBinder;)I",(void*)&j_int},
  {"nativeGetActiveConfig","(Landroid/os/IBinder;)I",(void*)&j_int},
  {"nativeGetAnimationFrameStats","(Landroid/view/WindowAnimationFrameStats;)Z",(void*)&j_bool},
  {"nativeGetAutoLowLatencyModeSupport","(Landroid/os/IBinder;)Z",(void*)&j_bool},
  {"nativeGetCompositionDataspaces","()[I",(void*)&j_obj},
  {"nativeGetContentFrameStats","(JLandroid/view/WindowContentFrameStats;)Z",(void*)&j_bool},
  {"nativeGetDesiredDisplayConfigSpecs","(Landroid/os/IBinder;)Landroid/view/SurfaceControl$DesiredDisplayConfigSpecs;",(void*)&j_obj},
  {"nativeGetDisplayBrightnessSupport","(Landroid/os/IBinder;)Z",(void*)&j_bool},
  {"nativeGetDisplayColorModes","(Landroid/os/IBinder;)[I",(void*)&j_obj},
  {"nativeGetDisplayConfigs","(Landroid/os/IBinder;)[Landroid/view/SurfaceControl$DisplayConfig;",(void*)&j_obj},
  {"nativeGetDisplayInfo","(Landroid/os/IBinder;)Landroid/view/SurfaceControl$DisplayInfo;",(void*)&j_obj},
  {"nativeGetDisplayNativePrimaries","(Landroid/os/IBinder;)Landroid/view/SurfaceControl$DisplayPrimaries;",(void*)&j_obj},
  {"nativeGetDisplayedContentSample","(Landroid/os/IBinder;JJ)Landroid/hardware/display/DisplayedContentSample;",(void*)&j_obj},
  {"nativeGetDisplayedContentSamplingAttributes","(Landroid/os/IBinder;)Landroid/hardware/display/DisplayedContentSamplingAttributes;",(void*)&j_obj},
  {"nativeGetGameContentTypeSupport","(Landroid/os/IBinder;)Z",(void*)&j_bool},
  {"nativeGetHandle","(J)J",(void*)&j_long},
  {"nativeGetHdrCapabilities","(Landroid/os/IBinder;)Landroid/view/Display$HdrCapabilities;",(void*)&j_obj},
  {"nativeGetNativeTransactionFinalizer","()J",(void*)&j_long},
  {"nativeGetPhysicalDisplayIds","()[J",(void*)&j_obj},
  {"nativeGetPhysicalDisplayToken","(J)Landroid/os/IBinder;",(void*)&j_obj},
  {"nativeGetProtectedContentSupport","()Z",(void*)&j_bool},
  {"nativeMergeTransaction","(JJ)V",(void*)&j_void},
  {"nativeMirrorSurface","(J)J",(void*)&j_long},
  {"nativeReadFromParcel","(Landroid/os/Parcel;)J",(void*)&j_long},
  {"nativeReadTransactionFromParcel","(Landroid/os/Parcel;)J",(void*)&j_long},
  {"nativeRelease","(J)V",(void*)&j_void},
  {"nativeReleaseFrameRateFlexibilityToken","(J)V",(void*)&j_void},
  {"nativeReparent","(JJJ)V",(void*)&j_void},
  {"nativeReparentChildren","(JJJ)V",(void*)&j_void},
  {"nativeScreenshot","(Landroid/os/IBinder;Landroid/graphics/Rect;IIZIZ)Landroid/view/SurfaceControl$ScreenshotGraphicBuffer;",(void*)&j_obj},
  {"nativeSetActiveColorMode","(Landroid/os/IBinder;I)Z",(void*)&j_bool},
  {"nativeSetAlpha","(JJF)V",(void*)&j_void},
  {"nativeSetAnimationTransaction","(J)V",(void*)&j_void},
  {"nativeSetAutoLowLatencyMode","(Landroid/os/IBinder;Z)V",(void*)&j_void},
  {"nativeSetBackgroundBlurRadius","(JJI)V",(void*)&j_void},
  {"nativeSetColor","(JJ[F)V",(void*)&j_void},
  {"nativeSetColorSpaceAgnostic","(JJZ)V",(void*)&j_void},
  {"nativeSetColorTransform","(JJ[F[F)V",(void*)&j_void},
  {"nativeSetCornerRadius","(JJF)V",(void*)&j_void},
  {"nativeSetDesiredDisplayConfigSpecs","(Landroid/os/IBinder;Landroid/view/SurfaceControl$DesiredDisplayConfigSpecs;)Z",(void*)&j_bool},
  {"nativeSetDisplayBrightness","(Landroid/os/IBinder;F)Z",(void*)&j_bool},
  {"nativeSetDisplayLayerStack","(JLandroid/os/IBinder;I)V",(void*)&j_void},
  {"nativeSetDisplayPowerMode","(Landroid/os/IBinder;I)V",(void*)&j_void},
  {"nativeSetDisplayProjection","(JLandroid/os/IBinder;IIIIIIIII)V",(void*)&j_void},
  {"nativeSetDisplaySize","(JLandroid/os/IBinder;II)V",(void*)&j_void},
  {"nativeSetDisplaySurface","(JLandroid/os/IBinder;J)V",(void*)&j_void},
  {"nativeSetDisplayedContentSamplingEnabled","(Landroid/os/IBinder;ZII)Z",(void*)&j_bool},
  {"nativeSetDropInputMode","(JJI)V",(void*)&j_void},
  {"nativeSetEarlyWakeup","(J)V",(void*)&j_void},
  {"nativeSetEarlyWakeupEnd","(J)V",(void*)&j_void},
  {"nativeSetEarlyWakeupStart","(J)V",(void*)&j_void},
  {"nativeSetFixedTransformHint","(JJI)V",(void*)&j_void},
  {"nativeSetFlags","(JJII)V",(void*)&j_void},
  {"nativeSetFrameRate","(JJFI)V",(void*)&j_void},
  {"nativeSetFrameRateSelectionPriority","(JJI)V",(void*)&j_void},
  {"nativeSetGameContentType","(Landroid/os/IBinder;Z)V",(void*)&j_void},
  {"nativeSetGeometry","(JJLandroid/graphics/Rect;Landroid/graphics/Rect;J)V",(void*)&j_void},
  {"nativeSetGlobalShadowSettings","([F[FFFF)V",(void*)&j_void},
  {"nativeSetInputWindowInfo","(JJLandroid/view/InputWindowHandle;)V",(void*)&j_void},
  {"nativeSetLayer","(JJI)V",(void*)&j_void},
  {"nativeSetLayerStack","(JJI)V",(void*)&j_void},
  {"nativeSetMatrix","(JJFFFF)V",(void*)&j_void},
  {"nativeSetMetadata","(JJILandroid/os/Parcel;)V",(void*)&j_void},
  {"nativeSetOverrideScalingMode","(JJI)V",(void*)&j_void},
  {"nativeSetPosition","(JJFF)V",(void*)&j_void},
  {"nativeSetRelativeLayer","(JJJI)V",(void*)&j_void},
  {"nativeSetShadowRadius","(JJF)V",(void*)&j_void},
  {"nativeSetSize","(JJII)V",(void*)&j_void},
  {"nativeSetTransparentRegionHint","(JJLandroid/graphics/Region;)V",(void*)&j_void},
  {"nativeSetTrustedOverlay","(JJZ)V",(void*)&j_void},
  {"nativeSetWindowCrop","(JJIIII)V",(void*)&j_void},
  {"nativeSeverChildren","(JJ)V",(void*)&j_void},
  {"nativeSyncInputWindows","(J)V",(void*)&j_void},
  {"nativeWriteToParcel","(JLandroid/os/Parcel;)V",(void*)&j_void},
  {"nativeWriteTransactionToParcel","(JLandroid/os/Parcel;)V",(void*)&j_void},
};
static void install_extra_jni(void *env) {
  void **t = *(void ***)env;
  void *(*FindClass)(void*,const char*) = (void*(*)(void*,const char*))t[6];
  int (*RegisterNatives)(void*,void*,const void*,int) = (int(*)(void*,void*,const void*,int))t[215];
  void (*ExceptionClear)(void*) = (void(*)(void*))t[17];
  { void *c = FindClass(env, "android/view/SurfaceControl"); int i, ok = 0, bad = 0;
    if (c) { for (i = 0; i < 88; i++) { if (RegisterNatives(env, c, &jx0[i], 1) == 0) ok++; else { bad++; ExceptionClear(env); } } }
    else { bad = -1; }
    { char b[96]; int k = snprintf(b, sizeof(b), "JX android/view/SurfaceControl ok=%d bad=%d\n", ok, bad); if (k > 0) write(2, b, (size_t)k); }
    ExceptionClear(env); }
}
