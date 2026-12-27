/* A function of effect_file.cpp in a file of its own: it does not match in C++ yet. */
#include "game/effects/effect_file.h"

/* The part of the renderer that is used here. */
typedef struct Renderer {
    u8 unknown_00[0x2C];
    void *screenQueue;          /* 0x2C: what is drawn over the whole picture */
} Renderer;

s32 screen_isPictureDropped(void);        /* 1 while the renderer does not draw */
void GsState_construct();           /* the key under which the next packets are sorted; here an empty one */
void *RenderContext_getState();
s32 RenderContext_useState();
u32 RenderContext_beginPacket(void *queue, f32);                    /* begins and ends a packet */
void RenderContext_endPacket();
u64 *dmaPacket_addGsRegister(u64 *packet, u64 reg, u64 value);    /* sets a register of the graphics chip */
u64 *dmaPacket_addSprite(u64 *packet, u64 corner, u64 otherCorner, u64 color);    /* a rectangle */
u64 gs_packRgbaq(int red, int green, int blue, int alpha, f32);
u64 gs_packXyz(s32 x, s32 y, s32 z);
extern Renderer *renderContexts;
extern s32 pictureHeight;          /* height of the picture in lines */

/* Registers of the graphics chip. */
enum { GS_ALPHA_1 = 0x42, GS_TEST_1 = 0x47 };

/* Draws a rectangle in one color over the whole picture. Called by the functions below it and by screenDarkness_update. */
void screen_drawColor(s32 red, s32 green, s32 blue, s32 alpha, s32 blend)
{
    u8 key[0x20] __attribute__((aligned(16)));
    s32 top;
    s32 height;
    void *queue;
    u64 corner;
    void *packet;

    if (screen_isPictureDropped() == 0) {
        queue = renderContexts->screenQueue;
        GsState_construct(key);
        RenderContext_useState(queue, RenderContext_getState(queue, key));
        packet = dmaPacket_addGsRegister(dmaPacket_addGsRegister((u64 *)RenderContext_beginPacket(queue, 0), GS_TEST_1, 0x51001), GS_ALPHA_1, blend);
        height = pictureHeight;
        top = 0x800 - (height / 2);
        /* The middle of the picture is (0x800, 0x800), in sixteenths of a pixel: from 256 left of it to 256 right of it. */
        corner = gs_packXyz(0x7000, top * 0x10, 0x02FFFFFF);
        void *end = dmaPacket_addSprite(packet, corner, (gs_packXyz(0x9000, (top + height) * 0x10, 0x02FFFFFF)),
                                  gs_packRgbaq(red, green, blue, alpha, 0));
        /* matching device: keeps the order of the two arguments. */
        register void *first asm("a0") = queue;
        __asm__("" : "+r"(first) : "r"(end));
        RenderContext_endPacket(first, end);
    }
}
