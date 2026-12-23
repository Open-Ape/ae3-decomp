#include "common.h"
#include "mmi.h"

/* The two quadwords at 0xE0 also supply the final string component. */
typedef struct { s128 a, b; } Name;
typedef struct { u8 pad[0xE0]; Name suffix; } Surface;
extern u8 D_006490A5[];
extern char D_006490A0[];
void Octaword_fromText(Name *, const char *);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);

void func_00237E84(s128 pos, const Surface *surface, const u8 *prefix, const u8 *event)
{
    if (!surface)
        return;
    /* matching device: reduce the two packed halves before the byte test. */
    s32 empty = EQ128_ZERO(surface->suffix.a) && EQ128_ZERO(surface->suffix.b);
    if ((u8)empty)
        return;

    /* The first five bytes of the shared name buffer are already in place. */
    u8 *p = D_006490A5;
    if (prefix) {
        u32 ch = *prefix;
        if (ch) {
            do {
                *p++ = ch;
                ch = *++prefix;
            } while (ch);
        }
        *p++ = '_';
    }
    u32 ch = *event;
    if (ch) {
        do {
            *p++ = ch;
            ch = *++event;
        } while (ch);
    }
    *p++ = '_';
    const char *suffix = (const char *)&surface->suffix;
    while (*suffix)
        *p++ = *suffix++;
    *p = 0;
    Name name;
    Octaword_fromText(&name, D_006490A0);
    func_0036252C(&name, pos, 64, 64, 0, 0, 0, 1.0f);
}
