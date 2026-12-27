#ifndef GAME_MODELS_PUPPET_SCREEN_H
#define GAME_MODELS_PUPPET_SCREEN_H

/*
 * Full-screen effects: they take the finished picture and change it. Retail has them at the start of the source file of
 * Puppet (puppet.cpp), with which they have nothing to do.
 *
 * Each effect is a list of commands for the graphics chip. A function named packet_... or fullScreenPass_... adds commands at
 * `packet` and returns the new end. The others ask a RenderContext for the memory, fill it and hand it over; the sort key
 * 100000 of most of them means that they are drawn after everything else.
 *
 * A picture in the memory of the chip is given by the number of its first page (8 KB): screen_getDrawPage the picture that is being
 * drawn, screen_getDisplayPage a texture with 8 bits for each point, screen_getDepthPage and i3dManager_getTexturePage two places to work in.
 */

#include "game/models/i3d.h"

struct RenderContext;
struct SceneCamera;

/* What an entry of a RenderContext is sorted by. RenderContext_getState finds or makes the entry. */
struct DrawKey {
    f32 sort;               /* 0x00: the higher the later */
    s32 *textures;          /* 0x04 */
    u32 textureCount;       /* 0x08 */
    u32 unknown_0C[3];
};

/* The numbers of the registers of the graphics chip. There are two sets of most of them, _1 and _2. */
enum GsRegister {
    GS_PRIM = 0x00,
    GS_RGBAQ = 0x01,
    GS_UV = 0x03,
    GS_XYZ2 = 0x05,
    GS_TEX0_1 = 0x06,
    GS_TEX0_2 = 0x07,
    GS_CLAMP_1 = 0x08,
    GS_CLAMP_2 = 0x09,
    GS_XYZ3 = 0x0D,
    GS_TEX1_1 = 0x14,
    GS_TEX1_2 = 0x15,
    GS_XYOFFSET_1 = 0x18,
    GS_XYOFFSET_2 = 0x19,
    GS_TEXFLUSH = 0x3F,
    GS_SCISSOR_1 = 0x40,
    GS_SCISSOR_2 = 0x41,
    GS_ALPHA_1 = 0x42,
    GS_ALPHA_2 = 0x43,
    GS_TEST_1 = 0x47,
    GS_TEST_2 = 0x48,
    GS_FRAME_1 = 0x4C,
    GS_FRAME_2 = 0x4D,
    GS_ZBUF_1 = 0x4E,
    GS_BITBLTBUF = 0x50,
    GS_TRXPOS = 0x51,
    GS_TRXREG = 0x52,
    GS_TRXDIR = 0x53
};

/* Values for GS_TEST: which points are drawn. */
enum {
    TEST_COLOR_ALWAYS = 0x31001,    /* all; the depth stays as it was */
    TEST_ALWAYS = 0x33001,          /* all; depth and alpha stay as they were */
    TEST_COLOR_IN_FRONT = 0x51001   /* those that are not behind something */
};

/* Values for GS_ALPHA: how a point is mixed with the one that is there. */
enum {
    BLEND_ADD_ALPHA = 0x48,         /* there + new * alpha */
    BLEND_MIX_ALPHA = 0x44,         /* alpha: the share of the new one, 128 = 1 */
    BLEND_MIX_FIXED = 0x64          /* the same with the number in the upper 32 bits as alpha */
};

/* A register and its new value, as the chip reads them. */
struct GsWrite {
    u64 value, address;

    void set(u64 newAddress, u64 newValue) { address = newAddress; value = newValue; }
};

extern "C" {
extern s32 pictureHeight;              /* height of the picture in lines */
extern RenderContext **renderContexts;  /* the contexts. 11: over the finished picture */

void GsState_construct(DrawKey *key);                       /* clears it */
void *RenderContext_getState(RenderContext *self, const DrawKey *key);
s32 RenderContext_useState(RenderContext *self, void *entry);    /* the next commands belong to this entry */
u64 *RenderContext_beginPacket(RenderContext *self, f32 unused);    /* begins a packet */
void RenderContext_endPacket(RenderContext *self, u64 *end);      /* ends it */
s32 *getTexDb(void);                               /* the textures of the program */
s32 TexDb_findText(s32 *textures, const char *name);     /* number of a texture */
u64 *TexDb_writeScreenTexture(s32 *textures, u64 *packet, s32 texture); /* selects it */
u64 *dmaPacket_addTag(u64 *packet, s32 quadwords, s32 id, s64 address, u32 first, s64 second);   /* the head of a block of commands */
u64 *dmaPacket_addDirect(u64 *packet, s32 quadwords, s32 id, s64 address);
u64 *dmaPacket_addGsRegister(u64 *packet, u64 address, u64 value); /* one register */
u64 *dmaPacket_addSprite(u64 *packet, u64 topLeft, u64 bottomRight, u64 color);    /* a rectangle */
/* A rectangle with a texture: corner, corner, texture corner, texture corner, color. */
u64 *dmaPacket_addUvSprite(u64 *packet, u64 topLeft, u64 bottomRight, u64 uvTopLeft, u64 uvBottomRight, u64 color);

u32 RenderContext_beginLastPacket(RenderContext *self);                  /* begins and ends a packet outside of the sorted ones */
s32 RenderContext_endLastPacket(RenderContext *self, u64 *end);
u64 *RenderContext_beginFirstPacket(RenderContext *self);
void RenderContext_endFirstPacket(RenderContext *self, u64 *end);
s32 RenderContext_setCamera(RenderContext *self, SceneCamera *camera);
const Matrix *I3dPreparedCamera_getViewToClip(SceneCamera *camera);        /* two matrices of a camera; their product goes from the world to the screen */
const Matrix *I3dPreparedCamera_getClipToScreen(SceneCamera *camera);
extern SceneCamera **D_0064943C;                        /* the cameras. 1: the one of the player */
u64 *drawPacket_addImage(u64 *packet, u32 format, u32 width, u32 height, u32 address, u8 *data);  /* sends a texture */

/* Copies of the picture, each with half the width or half the height of the one before: the beginning, one step of making them,
 * and drawing one of them over the screen. The later the step, the less sharp. */
u64 *gsPacket_addSpriteSettings(u64 *packet);
u64 *gsPacket_addShrinkStep(u64 *packet, u64 page, u64 test, s32 step);
u64 *gsPacket_addEnlargeStep(u64 *packet, u64 page, u64 test, s32 step, s32 opacity, s32 depth, u64 blend);

s64 screen_getDrawPage(void);
s64 screen_getDisplayPage(void);
s64 screen_getDepthPage(void);
s32 i3dManager_getTexturePage(void);
s32 screen_isPictureDropped(void);                                /* whether another part of the program uses the picture just now */
s32 drawPacket_allocateData(s32 bytes);                           /* memory for this frame */
void *memcpy(void *, const void *, u32);

/* Four corners (x and y in 1/16 points, depth), each with its place in the texture. */
u64 *fullScreenPass_addQuad(u64 *packet, u64 topLeft, u64 topRight, u64 bottomLeft, u64 bottomRight, u64 uvTopLeft,
                            u64 uvTopRight, u64 uvBottomLeft, u64 uvBottomRight, u64 color);
/* When the pause menu opens: makes a picture without colors from the screen, for pauseMenu_drawGrey. */
void pauseMenu_filterPicture(void);
/* In each frame of the pause menu: lays that picture, slightly blue, over the screen. frames: since it opened; after 16 the
 * share is the highest. */
void pauseMenu_drawGrey(s32 frames);
/* Makes the picture less sharp. The argument has no effect. */
void softenScreen(s32 unused);
void softenScreen_draw(s32 unused);
/* The air shimmers. rows: for each of 17 lines the shift of its left and its right end. on 0: nothing
 * is seen; otherwise only what is far away shimmers. */
void drawShimmer(u32 rows, s32 on);
/* Lays the picture over itself, enlarged from its middle. amount: 0 to 128, scale: 1 = the same size. */
void drawZoomedPicture(RenderContext *context, s32 amount, u32 color, f32 scale);
/* Copies red (0), green (1) or blue (2) of a picture into the 8 bits of another one. */
u64 *packet_copyChannel(u64 *packet, s32 channel, u64 from, u64 to);
void copyChannel(RenderContext *context, s32 channel, u64 from, u64 to);
/* Draws the 8-bit texture over a whole picture. palette: 256 colors, or 0 for the one that is there. */
u64 *packet_drawIndexed(u64 *packet, u64 to, u64 test, u64 blend, u64 color, u32 *palette);
/* The same into the screen. palette 0: grey. */
void drawIndexedPicture(RenderContext *context, s32 test, u64 blend, u64 color, u32 *palette);
u64 *packet_addPalette(u64 *packet, u32 *palette);
/* Bright parts shine over their edges. Nothing calls it. */
void drawGlow(RenderContext *context);

/* The four kinds of overlays of a film (PlaneTrack_draw). color: only its alpha counts for the first three; 255 = no effect. */
/* The texture ".disp" as a rectangle that the matrix places: x and y from -1 to 1 are the edges of the screen. */
void overlay_drawPicture(RenderContext *context, const Matrix *matrix, u64 color);
/* What is far away loses its sharpness, in four steps. The matrix has the distance in row[3].z and the depth of the range
 * around it in row[2].z. */
void overlay_blurFar(RenderContext *context, const Matrix *range, u64 color);
/* The same for what is near. */
void overlay_blurNear(RenderContext *context, const Matrix *range, u64 color);
/* A plain color. row[2].z below 0.99: it is taken away from the picture, otherwise mixed with it. */
void overlay_drawColor(RenderContext *context, const Matrix *matrix, u64 color);
}

#endif
