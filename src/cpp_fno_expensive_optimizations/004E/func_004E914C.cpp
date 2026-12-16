/* matching device: -fno-expensive-optimizations for instruction scheduling and register allocation. */
#include "common.h"

struct Name { u128 a, b; };
struct Fade { u8 first; f32 time; };
struct State { u8 pad[8]; Fade *fade; };
struct Image {
    s32 pad;
    s32 flags;
    u8 pad8[8];
    f32 x, y;
    u8 pad18[0x18];
    f32 z, w;
};
extern "C" {
s32 func_004E9278(Fade *);
void func_00288530(s32);
bool func_00288498(s32, s32, s32);
Image *func_002886C0(s32);
void func_00288BD4(Image *, s32, u8);
s32 func_002885D8(s32, const char *);
void func_00288AB0(Image *, s32, s32, s32);
void func_00288798();
s32 **func_0021AEC0(const Name &, s32, s32);
extern char D_006E4A58[];
extern Name D_006E4A70;
}

extern "C" s32 **func_004E914C(State *s)
{
    if (!func_004E9278(s->fade)) {
        Fade *prev = s->fade;
        if (prev->first) {
            func_00288530(3);
            delete prev;
            Fade *next = new Fade;
            next->first = 0;
            next->time = 0.0f;
            func_00288498(3, 1, 1);
            Image *image = func_002886C0(3);
            func_00288BD4(image, 0, 1);
            image->flags &= ~2;
            func_00288AB0(image, func_002885D8(3, D_006E4A58), -1, -1);
            image->x = 0.5f;
            image->y = 0.5f;
            image->z = 0.5f;
            image->w = 0.5f;
            s->fade = next;
        } else {
            Name n = D_006E4A70;
            return func_0021AEC0(n, 0, 0);
        }
    }
    func_00288798();
    return 0;
}
