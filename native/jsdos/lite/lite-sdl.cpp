// lite-sdl.cpp: the part of SDL2 the web build uses, in place of the library (390 KB of wasm).
//
// js-dos takes each frame from sdl.surface (jsdos-x-render.cpp), pushes the sound itself, and gets keys, mouse and
// gamepad as messages. So SDL is a 32-bit surface in memory and a clock. There is no window: the calls about one
// answer what SDL answers for a window it does not know.
#include <SDL.h>
#include <emscripten.h>
#include <stdlib.h>
#include <string.h>

extern "C" {

Uint32 SDL_GetTicks(void) {
    static const double start = emscripten_get_now();
    return (Uint32)(emscripten_get_now() - start);
}

int SDL_Init(Uint32) { return 0; }
void SDL_Quit(void) {}
const char* SDL_GetError(void) { return "no SDL in this build"; }
SDL_bool SDL_SetHint(const char*, const char*) { return SDL_FALSE; }
SDL_bool SDL_SetHintWithPriority(const char*, const char*, SDL_HintPriority) { return SDL_FALSE; }

void SDL_GetVersion(SDL_version* v) { SDL_VERSION(v); }
const char* SDL_GetCurrentVideoDriver(void) { return "none"; }
const char* SDL_GetCurrentAudioDriver(void) { return "none"; }
const char* SDL_GetPixelFormatName(Uint32) { return "none"; }

// events: none come, and none are looked for
int SDL_PushEvent(SDL_Event*) { return 0; }
int SDL_PollEvent(SDL_Event*) { return 0; }
void SDL_JoystickUpdate(void) {}
int SDL_ShowCursor(int) { return SDL_DISABLE; }
int SDL_SetRelativeMouseMode(SDL_bool) { return -1; }
int SDL_SetClipboardText(const char*) { return -1; }
SDL_bool SDL_HasClipboardText(void) { return SDL_FALSE; }

// the window and the display
Uint32 SDL_GetWindowFlags(SDL_Window*) { return 0; }
Uint32 SDL_GetWindowPixelFormat(SDL_Window*) { return SDL_PIXELFORMAT_UNKNOWN; }
void SDL_GetWindowSize(SDL_Window*, int* w, int* h) {
    if (w) *w = 0;
    if (h) *h = 0;
}
int SDL_GetNumVideoDisplays(void) { return 0; }
int SDL_GetDesktopDisplayMode(int, SDL_DisplayMode*) { return -1; }
int SDL_GetDisplayBounds(int, SDL_Rect*) { return -1; }
void SDL_SetWindowIcon(SDL_Window*, SDL_Surface*) {}
void SDL_SetWindowMinimumSize(SDL_Window*, int, int) {}
int SDL_SetWindowOpacity(SDL_Window*, float) { return -1; }
void SDL_SetWindowPosition(SDL_Window*, int, int) {}
void SDL_SetWindowResizable(SDL_Window*, SDL_bool) {}
void SDL_SetWindowTitle(SDL_Window*, const char*) {}
int SDL_UpdateWindowSurface(SDL_Window*) { return -1; }
int SDL_UpdateWindowSurfaceRects(SDL_Window*, const SDL_Rect*, int) { return -1; }

// surfaces: 32 bits, red in the low byte, as GFX_SetSDLWindowMode asks for them
struct LiteSurface { SDL_Surface surface; SDL_PixelFormat format; };

SDL_Surface* SDL_CreateRGBSurface(Uint32 flags, int w, int h, int, Uint32 r, Uint32 g, Uint32 b, Uint32 a) {
    LiteSurface* s = (LiteSurface*)calloc(1, sizeof(LiteSurface));
    s->format.format = SDL_PIXELFORMAT_ABGR8888;
    s->format.BitsPerPixel = 32;
    s->format.BytesPerPixel = 4;
    s->format.Rmask = r; s->format.Gmask = g; s->format.Bmask = b; s->format.Amask = a;
    s->format.Gshift = 8; s->format.Bshift = 16; s->format.Ashift = 24;
    s->format.refcount = 1;
    s->surface.flags = flags;
    s->surface.format = &s->format;
    s->surface.w = w; s->surface.h = h; s->surface.pitch = w * 4;
    s->surface.clip_rect.w = w; s->surface.clip_rect.h = h;
    s->surface.pixels = calloc((size_t)w * h, 4);
    s->surface.refcount = 1;
    return &s->surface;
}
SDL_Surface* SDL_CreateRGBSurfaceFrom(void*, int w, int h, int bits, int, Uint32 r, Uint32 g, Uint32 b, Uint32 a) {
    return SDL_CreateRGBSurface(0, w, h, bits, r, g, b, a); // the window icon's alone, which goes nowhere
}
void SDL_FreeSurface(SDL_Surface* s) {
    if (!s) return;
    free(s->pixels);
    free(s);
}
int SDL_LockSurface(SDL_Surface*) { return 0; }
void SDL_UnlockSurface(SDL_Surface*) {}
Uint32 SDL_MapRGB(const SDL_PixelFormat*, Uint8 r, Uint8 g, Uint8 b) { return 0xff000000u | (b << 16) | (g << 8) | r; }
int SDL_FillRect(SDL_Surface* s, const SDL_Rect* rect, Uint32 color) {
    if (!s) return -1;
    SDL_Rect all = {0, 0, s->w, s->h}, r = rect ? *rect : all;
    int x1 = SDL_max(r.x, 0), y1 = SDL_max(r.y, 0), x2 = SDL_min(r.x + r.w, s->w), y2 = SDL_min(r.y + r.h, s->h);
    for (int y = y1; y < y2; y++)
        for (int x = x1; x < x2; x++) ((Uint32*)((Uint8*)s->pixels + y * s->pitch))[x] = color;
    return 0;
}
int SDL_UpperBlit(SDL_Surface*, const SDL_Rect*, SDL_Surface*, SDL_Rect*) { return -1; }

} // extern "C"

// the clipboard (src/misc/clipboard.cpp), which is the host window's: always empty
uint8_t* clipAscii = nullptr;
uint32_t clipSize = 0;
bool swapad = true;
bool getClipboard() { return false; }
void PasteClipboard(bool) {}
