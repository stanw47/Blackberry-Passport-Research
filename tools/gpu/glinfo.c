#include <stdio.h>
#include <string.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
int main(void) {
    EGLDisplay d = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    EGLint maj = 0, min = 0, n = 0;
    EGLConfig cfg = 0;
    EGLSurface surf = EGL_NO_SURFACE;
    EGLContext ctx = EGL_NO_CONTEXT;
    EGLint cfgAttr[] = { EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT, EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_NONE };
    EGLint pbufAttr[] = { EGL_WIDTH, 16, EGL_HEIGHT, 16, EGL_NONE };
    EGLint ctxAttr[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };
    if (d == EGL_NO_DISPLAY) { printf("eglGetDisplay failed err=0x%x\n", eglGetError()); return 1; }
    if (!eglInitialize(d, &maj, &min)) { printf("eglInitialize failed err=0x%x\n", eglGetError()); return 2; }
    printf("EGL=%d.%d vendor=%s version=%s apis=%s\n", maj, min, eglQueryString(d, EGL_VENDOR), eglQueryString(d, EGL_VERSION), eglQueryString(d, EGL_CLIENT_APIS));
    eglBindAPI(EGL_OPENGL_ES_API);
    if (!eglChooseConfig(d, cfgAttr, &cfg, 1, &n) || n < 1) { printf("chooseConfig failed err=0x%x n=%d\n", eglGetError(), n); return 3; }
    surf = eglCreatePbufferSurface(d, cfg, pbufAttr);
    if (surf == EGL_NO_SURFACE) { printf("pbuffer failed err=0x%x\n", eglGetError()); return 4; }
    ctx = eglCreateContext(d, cfg, EGL_NO_CONTEXT, ctxAttr);
    if (ctx == EGL_NO_CONTEXT) { printf("context failed err=0x%x\n", eglGetError()); return 5; }
    if (!eglMakeCurrent(d, surf, surf, ctx)) { printf("makeCurrent failed err=0x%x\n", eglGetError()); return 6; }
    printf("GL_VENDOR=%s\nGL_RENDERER=%s\nGL_VERSION=%s\n", glGetString(GL_VENDOR), glGetString(GL_RENDERER), glGetString(GL_VERSION));
    {
        const char *ext = (const char *)glGetString(GL_EXTENSIONS);
        printf("GL_EXTENSIONS_LEN=%d\n", ext ? (int)strlen(ext) : -1);
        if (ext) {
            const char *keys[] = { "compute", "shader_framebuffer_fetch", "texture_compression", "oes_get_program_binary", "EXT_color_buffer", "GL_OES_vertex_array_object", 0 };
            for (int i = 0; keys[i]; i++) {
                if (strstr(ext, keys[i])) printf("EXT_HAS %s\n", keys[i]);
            }
            printf("EXTS=%.1400s\n", ext);
        }
    }
    eglMakeCurrent(d, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroyContext(d, ctx);
    eglDestroySurface(d, surf);
    eglTerminate(d);
    return 0;
}