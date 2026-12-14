//
//  interop_software-porting.c
//  scrcpy-module
//
//  In scrcpy v5.0+, the software YUV texture upload moved from texture.c into
//  interop/interop_software.c. We hijack SDL_UpdateYUVTexture here so the
//  hardware-decoded path can skip the CPU-side upload to an SDL texture
//  (the frame is rendered directly through AVSampleBufferDisplayLayer in iOS).
//

#include <SDL3/SDL.h>

int ScrcpyEnableHardwareDecoding(void);

static bool SDL_UpdateYUVTexture_hijack(SDL_Texture *texture,
                                        const SDL_Rect *rect,
                                        const Uint8 *Yplane, int Ypitch,
                                        const Uint8 *Uplane, int Upitch,
                                        const Uint8 *Vplane, int Vpitch);

#define SDL_UpdateYUVTexture(...) SDL_UpdateYUVTexture_hijack(__VA_ARGS__)

#include "interop/interop_software.c"

#undef SDL_UpdateYUVTexture

static bool
SDL_UpdateYUVTexture_hijack(SDL_Texture *texture,
                            const SDL_Rect *rect,
                            const Uint8 *Yplane, int Ypitch,
                            const Uint8 *Uplane, int Upitch,
                            const Uint8 *Vplane, int Vpitch)
{
    if (ScrcpyEnableHardwareDecoding() >= 1) {
        // For hardware decoding with AVSampleBufferDisplayLayer render,
        // skip the redundant SDL CPU texture upload.
        return true;
    }
    return SDL_UpdateYUVTexture(texture, rect, Yplane, Ypitch,
                                Uplane, Upitch, Vplane, Vpitch);
}
