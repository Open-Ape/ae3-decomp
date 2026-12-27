#ifndef GAME_SCREEN_SCREEN_H
#define GAME_SCREEN_SCREEN_H

/*
 * The picture: the buffers in the memory of the GS (the graphics processor), how a finished picture comes to the television,
 * and the small pictures whose pixels go back to main memory (SubScreen).
 *
 * There are two color buffers with fixed roles. The game always draws into the draw buffer; the television always shows the
 * display buffer. At the head of each frame the last picture is copied from the one to the other as a textured sprite: this is
 * where it is softened, mixed with the picture before, or squeezed for a wide television.
 *
 *   drawPage           0: the draw buffer, 512 pixels wide, 448 lines (512 on PAL)
 *   displayPage        the display buffer behind it, of the same size
 *   depthPage          the depth buffer behind both
 *
 * A page is 64 x 32 pixels of 32 bits, 8192 bytes.
 */

#include "game/types.h"

/* One write into a register of the GS, as it lies in a packet. */
struct GsWrite {
    u64 value;
    u64 address;                /* the number of the register */
};

/* The same for the register RGBAQ, a color. */
struct GsColorWrite {
    union {
        struct {
            u8 red, green, blue;
            u8 alpha;           /* 0x80 is 1.0 */
            f32 q;              /* for texture coordinates of another kind; not used here */
        };
        u64 value;
    };
    u64 address;
};

/* A display register. The bits are those of DISPLAY1 and DISPLAY2: place and size on the television. */
union DisplayValue {
    u64 value;
    s32 words[2];
    struct {
        u32 x : 12;
        u32 y : 11;
        u32 pixelClocks : 4;    /* clocks of the video signal for each pixel, less 1 */
        u32 lineRepeats : 2;
        u32 unused1 : 3;
        u32 width : 12;         /* in clocks, less 1 */
        u32 height : 11;        /* less 1 */
        u32 unused2 : 9;
    } __attribute__((aligned(8))) bits;
};

/* The display registers for both read circuits of the GS. The television gets the equal mixture of the two circuits. */
struct DisplayRegisters {
    DisplayValue pmode;         /* 0x00 */
    DisplayValue smode2;        /* 0x08 */
    DisplayValue displayBuffer2;/* 0x10: DISPFB2 */
    DisplayValue displayBuffer1;/* 0x18: DISPFB1 */
    DisplayValue display2;      /* 0x20 */
    DisplayValue display1;      /* 0x28: with the flicker filter one line lower */
};

/* Where and how everything is drawn. */
struct DrawEnvironment {
    GsWrite frame, zbuf, xyoffset, scissor, prmodecont, colclamp, dthe, fba, test, alpha;
};

/* Copies the draw buffer to the display buffer. */
struct CopyPacket {
    GsWrite frame, zbuf, scissor, xyoffset, test, tex0, tex1, clamp;
    GsWrite alpha;              /* 0x80: how the new picture is mixed with the one that is shown */
    GsWrite prim;
    GsColorWrite color;         /* 0xA0: 0x80 for each part leaves the picture as it is */
    GsWrite uv0, xyz0, uv1, xyz1, clampOff;
};

/* Clears the draw buffer and its depth. */
struct ClearPacket {
    GsWrite test, prim;
    GsColorWrite color;         /* 0x20 */
    GsWrite xyz0, xyz1, testAfter, alpha;
};

/* Clears only the depth: what is drawn after it lies in front of everything before it. */
struct DepthClearPacket {
    GsWrite test, prim;
    GsColorWrite color;
    GsWrite xyz0, xyz1, testAfter;
};

/* Paints the whole display buffer grey. */
struct BorderPacket {
    GsWrite frame, zbuf, scissor, xyoffset, test, prim;
    GsColorWrite color;
    GsWrite xyz0, xyz1;
};

/* Durations in ticks of the system timer (147,456,000 in a second). The Japanese version has them as constants. */
struct FrameTimes {
    s32 frame;                  /* 0x00: one picture of the television, 1/60 or 1/50 of a second */
    s32 inTime;                 /* 0x04: a little less: there is time left */
    s32 late;                   /* 0x08: the limit below which the half rate may end */
    s32 missed;                 /* 0x0C: the limit above which the half rate begins */
};

/* The buffers and packets of the picture. There is one, theScreen. */
struct Screen {
    DisplayRegisters display;       /* 0x000 */
    u64 unknown_30;                 /* 0x030: never written or read */
    DrawEnvironment environment;    /* 0x038 */
    CopyPacket copy;                /* 0x0D8 */
    ClearPacket clear;              /* 0x1D8 */
    DepthClearPacket depthClear;    /* 0x248 */
    BorderPacket borders;           /* 0x2A8 */
    u64 displayPage;                /* 0x338 */
    u64 drawPage;                   /* 0x340: always 0 */
    u64 depthPage;                  /* 0x348 */
    u8 copyOff;                     /* 0x350: the last picture is not copied; the television keeps what it shows */
    u8 mixesByAlpha;                /* 0x351: see screen_setMixByAlpha */
    u8 clearOff;                    /* 0x352: the draw buffer keeps its picture */
    u8 paintsBorders;               /* 0x353: the borders are painted with the next frame (once, for preference_pseudo_wide) */
    u8 flickerFilter;               /* 0x354 */
    s32 width, height;              /* 0x358 */
#ifndef VERSION_SCPS_15096
    FrameTimes times;               /* 0x360 */
#endif
    u64 halfRateFrames;             /* 0x370 (Japanese version 0x360): frames since the half rate began, 0 at full rate */
    b8 ignoresDelay;                /* 0x378 (Japanese version 0x368): see screen_ignoreDelay */
};

/* sizeof is 0x380 (Japanese version 0x370). */

/* The half picture of the television in which a new picture is shown first. */
enum ScreenField {
    SCREEN_FIELD_ANY = 0,
    SCREEN_FIELD_ODD = 1,
    SCREEN_FIELD_EVEN = 2
};

/* How the pictures come to the television. The films use { true, 2, false, false, SCREEN_FIELD_ODD }, 30 pictures in a second;
 * everything else has false, 1 and SCREEN_FIELD_ANY. */
struct ScreenOptions {
    b8 alwaysWaits;             /* 0x00: a picture that is a little late waits for the television too; else it comes at once */
    s32 framesPerPicture;       /* 0x04: how many frames of the television the game may take for one picture */
    b8 mayDropPictures;         /* 0x08: when the game is too slow, only every second picture is drawn for a while */
    b8 blendsDropped;           /* 0x09: at half rate a new picture comes in two steps, first with 3/16 of its colors */
    s32 field;                  /* 0x0C: ScreenField */
};

/* Draw environment and clear for the small pictures. */
struct SubScreenEnvironment {
    GsWrite frame, zbuf, xyoffset, scissor, prmodecont, colclamp, dthe, fba, test, prim;
    GsColorWrite color;         /* 0xA0 */
    GsWrite xyz0, xyz1, testAfter;
};

/* Shows the small picture in the lower right quarter. Nothing sends it: probably a help for testing. */
struct SubScreenCopy {
    GsWrite frame, zbuf, xyoffset, scissor, test, tex0, tex1, clamp, prim, uv0, xyz0, uv1, xyz1, clampOff;
};

/* What an image tells about its pixels. */
struct ImageInfo {
    s32 width, height;
    s32 pixels;                 /* 0x08: the address in main memory; 0: there is none */
    s32 unknown_0C;
};

/* An image in main memory that a small picture is stored in. The class belongs to another file. */
struct SubScreenTarget {
    virtual ~SubScreenTarget() throw();
    virtual void unknown_08();
    virtual s32 getInfo(ImageInfo *info);       /* 0x0C */
};

/* A small picture that is under way. */
struct SubScreenRequest {
    s32 packet;                 /* the rest of the drawing list, which waits until the pixels are read; 0: this one is free */
    SubScreenTarget *target;    /* 0: only go on with the list */
};

/*
 * Small pictures (up to 256 x 224 pixels) that are drawn in the corner of the draw buffer before the picture itself, and then
 * read back into an image in main memory: views of the scene from another camera (game/models/scene.cpp). There is one, theSubScreen.
 */
struct SubScreen {
    SubScreenEnvironment environment;   /* 0x000 */
    SubScreenCopy copy;                 /* 0x0E0 */
    u64 displayPage;                    /* 0x1C0: the pages of the Screen */
    u64 drawPage;                       /* 0x1C8 */
    u64 depthPage;                      /* 0x1D0 */
    SubScreenRequest requests[8];       /* 0x1D8 */
};

/* sizeof is 0x218. */

extern "C" {
extern Screen *theScreen;
extern SubScreen *theSubScreen;
extern ScreenOptions screenOptions;
extern s32 pictureHeight;               /* lines of the picture: 448, or 512 on PAL */
extern s32 isWideScreen;                /* 1 for a television of 16:9; the cameras then see more to the sides */

/* The start of the program, and the steps of the main loop. */
void screen_create();
void screen_recreate();
void screen_readShape();                /* after a change of the option */
void screen_beginFrame();
void screen_present();
void screen_waitForDrawing();
void screen_initializeVariables(s32 initialize, s32 priority);
void screen_initialize();

/* How the pictures come to the television. */
void screen_setOptions(const ScreenOptions *options);
ScreenOptions *screen_getOptions();
s32 screen_isPictureDropped();          /* not 0: this frame is left out at half rate; drawing functions return at once then */
void screen_ignoreDelay();              /* the next frame counts as one frame long at most */

/* The pages of the buffers. */
s64 screen_getDrawPage();
s64 screen_getDisplayPage();
s64 screen_getDepthPage();

/* These append to a packet and return its new end. */
u64 *screen_addDrawEnvironment(void *packet);
u64 *screen_addDepthClear(void *packet);
u64 *screen_addClear(void *packet);

/* The color of an empty picture, parts from 0 to 255. */
void screen_setClearColor(s32 red, s32 green, s32 blue, s32 alpha);
void screen_getClearColor(u8 *red, u8 *green, u8 *blue, u8 *alpha);
/* The picture is multiplied by this color when it is copied; 0x80 leaves it as it is. */
void screen_setPictureColor(s32 red, s32 green, s32 blue);
/* How much of the new picture is mixed into the one that is shown, up to 0x80 for all of it. */
void screen_setShare(s64 share);
void screen_setMixByAlpha(u8 on);
void screen_setOffset(s64 x, s64 y);    /* moves everything that is drawn, in 1/16 of a pixel */
void screen_setFlickerFilter(u8 on);
/* These two return the old value. */
u8 screen_setCopyOff(u32 off);
u8 screen_setClearOff(u32 off);
u8 screen_isCopyOff();
void screen_doNothingWithNumber(f32 value);          /* does nothing; its only user calls it with 1.0 */

/* The small pictures. */
void subScreen_create();
void subScreen_setClearColor(s32 red, s32 green, s32 blue, s32 alpha);
/* Begins one. It takes the drawing lists layer and layer + 1; what comes after them goes into the picture itself again. */
void subScreen_begin(s32 layer, s32 width, s32 height);
s64 subScreen_getDrawPage();
/* Returns the mark for the end of the drawing list, 0 if eight small pictures are under way. */
s32 subScreen_addRequest(s32 packet, SubScreenTarget *target);
void subScreen_removeRequest(u16 mark);
s32 subScreen_getPacket(s32 mark);
SubScreenTarget *subScreen_getTarget(s32 mark);
void subScreen_forgetTarget(SubScreenTarget *target);
void subScreen_runThread();
s32 subScreen_onInterrupt(s32 cause);

/* The methods behind these functions. */
void Screen_construct(Screen *self, s32 width, s32 height, s32 centerX, s32 centerY);
void Screen_present(Screen *self);
void Screen_sendBegin(Screen *self);
void Screen_sendBeginDropped(Screen *self);
void Screen_setShare(Screen *self, s64 share);
void SubScreen_construct(SubScreen *self, s32 width, s32 height, s32 centerX, s32 centerY);
void SubScreen_begin(SubScreen *self, s32 layer, s32 width, s32 height);
s32 SubScreen_addRequest(SubScreen *self, s32 packet, SubScreenTarget *target);
void SubScreen_forgetTarget(SubScreen *self, SubScreenTarget *target);

/* These fill the packets. Sizes in pixels, buffers as numbers of pages. In the space of the GS the middle of a buffer lies at
 * 2048, 2048. */
void DisplayRegisters_set(DisplayRegisters *self, u32 width, s32 height, u32 x, s32 y, u64 displayPage, u8 flickerFilter);
void CopyPacket_set(CopyPacket *self, u32 width, s32 height, u32 shownWidth, u32 shownHeight, u64 displayPage, u32 drawPage,
                    u8 flickerFilter);
void ClearPacket_set(ClearPacket *self, u64 width, u64 height);
void DrawEnvironment_set(DrawEnvironment *self, u64 width, u64 height, u64 centerX, u64 centerY, u64 drawPage, u64 depthPage);
void BorderPacket_set(BorderPacket *self, u32 width, u32 height, u64 displayPage, s32 drawPage);
void SubScreenEnvironment_set(SubScreenEnvironment *self, u64 width, u64 height, u64 centerX, u64 centerY, u64 drawPage,
                              u64 depthPage);
void SubScreenCopy_set(SubScreenCopy *self, u32 width, s32 height, u64 displayPage, u32 drawPage);
void FrameTimes_set(FrameTimes *self);
}

#endif
