#include "common.h"

/* Key layout follows the hash and equality checks in RenderContext_getState. */
typedef struct Key {
    f32 f;
    u32 *data;
    u32 n, a, b, c;
} Key;
typedef struct Entry Entry;
typedef struct Table Table;

extern void *renderContexts;
s32 screen_isPictureDropped(void);
void GsState_construct(char *);
Entry *RenderContext_getState(Table *, Key *);
s32 RenderContext_useState(void *, void *);
u32 RenderContext_beginPacket(void *, f32);
s32 mgsTitleScreen_addPictureCopy(s32, s32);
s32 mgsTitleScreen_addBackground(s32, void *, s32, s32, s32, f32, f32, f32, f32);
s32 mgsTitleScreen_subtractPictureCopy(s32, s32, s32, s32);
void RenderContext_endPacket(void *, s32);

/* Draws the background of the title for one frame and, while a dance is running, probably the monkeys as shapes in it. */
void mgsTitleScreen_drawBackground(s32 flags, u32 *source, s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: align the six-word key in the 32-byte stack slot. */
    Key key __attribute__((aligned(16)));
    /* matching device: preserve the input in s2 and the low flag in s3 across calls. */
    register u32 *input asm("s2") = source;
    register s32 bit asm("s3") = flags & 1;
    s32 extra = flags & 2;
    asm("" : "+r"(bit));

    if (screen_isPictureDropped() == 0) {
        Table *manager = *(Table **)((u8 *)renderContexts + 0x30);
        GsState_construct((char *)&key);
        /* matching device: end the input's live range with the store. */
        asm("" : "+r"(input));
        key.data = input;
        key.n = 3;

        /* matching device: reuse s2 for the handle across both paths. */
        register Entry *handle asm("s2") = RenderContext_getState(manager, &key);
        RenderContext_useState(manager, handle);
        /* matching device: consume the call result in v0 before testing the flag. */
        register s32 initial asm("v0") = RenderContext_beginPacket(manager, 0.0f);
        asm("" : "+r"(initial));
        s32 value = initial;
        if (extra) {
            value = mgsTitleScreen_addPictureCopy(value, bit);
        }

        /* matching device: retain the 64-bit save of s0. A general clobber saves 128 bits.
           The scratch output is never read. */
        register s32 scratch asm("s0");
        asm volatile("" : "=&r"(scratch));
        s32 result = mgsTitleScreen_addBackground(value, handle, bit, a, b, x, y, z, w);
        if (extra) {
            result = mgsTitleScreen_subtractPictureCopy(result, bit, a, c);
        }
        RenderContext_endPacket(manager, result);
    }
}
