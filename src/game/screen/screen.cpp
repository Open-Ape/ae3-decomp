/*
 * The picture: its buffers, the copy to the television and the waiting for it, and the small pictures that go back to main
 * memory. screen.h describes the buffers.
 *
 * In each round of the main loop screen_beginFrame sends the packets for the head of the picture, and screen_present waits for
 * the television and writes the display registers. If the game is too slow, it goes on at half rate: every second picture is
 * left out until there is time again.
 */
#include "gs.h"
#include "game/game/play_status.h"
#include "game/screen/screen.h"

/* Registers of the GS in packets. */
enum GsRegister {
    GS_PRIM = 0x00,
    GS_RGBAQ = 0x01,
    GS_UV = 0x03,
    GS_XYZ2 = 0x05,
    GS_TEX0_1 = 0x06,
    GS_CLAMP_1 = 0x08,
    GS_XYZ3 = 0x0D,             /* a corner that does not draw yet */
    GS_TEX1_1 = 0x14,
    GS_XYOFFSET_1 = 0x18,
    GS_PRMODECONT = 0x1A,
    GS_SCISSOR_1 = 0x40,
    GS_ALPHA_1 = 0x42,
    GS_DTHE = 0x45,
    GS_COLCLAMP = 0x46,
    GS_TEST_1 = 0x47,
    GS_FBA_1 = 0x4A,
    GS_FRAME_1 = 0x4C,
    GS_ZBUF_1 = 0x4E
};

/* The register PRIM: the kind of figure and what it uses. */
enum {
    PRIM_SPRITE = 0x006,
    PRIM_TEXTURE = 0x010,
    PRIM_BLEND = 0x040,
    PRIM_UV = 0x100             /* places in the texture in 1/16 of its pixels */
};

/* The register ALPHA: how what is drawn is mixed with what is there. */
#define ALPHA_REPLACE 0x28                          /* only what is drawn */
#define ALPHA_REPLACE_FIXED 0x24                    /* the same result by another formula */
#define ALPHA_BY_PICTURE 0x8000000044ULL            /* the alpha of each pixel is its share */
#define FULL_SHARE 0x80
#define DROPPED_SHARE 0x18

/* The register TEST. */
#define TEST_OFF SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1)     /* everything passes */
#define TEST_DEPTH_ONLY 0x32001                     /* no pixel passes the test of alpha, and then only the depth is written */
/* Passes what is not behind the depth; pixels with an alpha up to 0x60 leave the depth as it is. */
#define TEST_USUAL SCE_GS_SET_TEST(1, 6, 0x60, 1, 0, 0, 1, 2)
#define FORMAT_DEPTH_24 0x30

/* Registers that the processor writes itself. */
#define REG_GS_PMODE (*(volatile u64 *)0x12000000)
#define REG_GS_SMODE2 (*(volatile u64 *)0x12000020)
#define REG_GS_DISPFB1 (*(volatile u64 *)0x12000070)
#define REG_GS_DISPLAY1 (*(volatile u64 *)0x12000080)
#define REG_GS_DISPFB2 (*(volatile u64 *)0x12000090)
#define REG_GS_DISPLAY2 (*(volatile u64 *)0x120000A0)
#define REG_VIF1_FBRST (*(volatile u32 *)0x10003C10)
#define REG_VIF1_MARK (*(volatile u32 *)0x10003C30)

#define VIF1_GO_ON 8                                /* FBRST: ends the stop after an interrupt */
#define INTERRUPT_VIF1 5
#define DMA_VIF1 1

/* Marks in the drawing lists. Each stops VIF1 and calls the interrupt handler. */
#define MARK_END 0x2000                             /* all lists of a frame are done */
#define MARK_SUB_SCREEN 0x4000                      /* a small picture is done; the low bits are the number of its request */

/* The address goes first, as in the original. */
#define WRITE(target, number, bits) ((target).address = (number), (target).value = (bits))

/* The corners of a sprite of this size around the middle of the buffer. */
#define FIRST_CORNER(width, height) \
    SCE_GS_SET_XYZ(((0x1000 - (width)) >> 1) << 4, ((0x1000 - (height)) >> 1) << 4, 0)
#define LAST_CORNER(width, height) \
    SCE_GS_SET_XYZ(((0x1000 + (width)) >> 1) << 4, ((0x1000 + (height)) >> 1) << 4, 0)

enum VideoMode {
    VIDEO_NTSC = 2,
    VIDEO_PAL = 3,
    VIDEO_480P = 0x50
};

/* What the GS was set to at the start (sceGsGParam). */
struct GParam {
    s16 interlaced;
    s16 outMode;                /* VideoMode */
    s16 wholeFrames;            /* each half picture reads all lines of the buffer */
    s16 version;
};

/* The parameters of CreateThread. */
struct ThreadParam {
    s32 status;
    void (*entry)();
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
    s32 waitType;
    s32 waitId;
    s32 wakeupCount;
};

struct DrawLayer;

extern "C" {
extern u8 preference_prefer_wide;               /* "my:prefer_wide", a setting for tests */
extern u8 preference_pseudo_wide;               /* "my:pseudo_wide": the picture is shown with 3/4 of its height and borders */
extern u8 preference_overscan_dtv;               /* "my:overscan_dtv": 480p with wider pixels */
extern DrawLayer **renderContexts;      /* the drawing lists of the frame, sent in their order */
extern s8 D_00734070;               /* the middle of the small data (register gp) */

extern s32 subScreenThread;
extern volatile s32 finishedDrawings;
extern u8 subScreenStack[0x1000];
extern s32 subScreenTransfer[];     /* a sceGsStoreImage */
extern s64 lastFrameTime;           /* the end of the last Screen_present */
extern s64 lastPictureTime;         /* when the display registers were written */
extern s32 framesInTime;            /* 0, or how well it goes since the half rate has ended: 1 to 200 */

void *operator_new(s32 size);      /* malloc */
void operator_delete(void *block);    /* free */
void scePrintf(const char *text, ...);
simd::Octaword Octaword_fromText(const char *text);
s64 GetTimerSystemTime();

/* Packets in a drawing list: the first function returns the place, the second takes the new end. */
u32 RenderContext_beginFirstPacket(DrawLayer *layer);
s32 RenderContext_endFirstPacket(DrawLayer *layer, s32 end);
/* The same two for a packet that probably stands behind everything that the list draws. */
u32 RenderContext_beginLastPacket(DrawLayer *layer);
s32 RenderContext_endLastPacket(DrawLayer *layer, s32 end);
/* Appends the DMA tag for a number of blocks of 16 bytes. */
u64 *dmaPacket_addDirect(void *packet, u16 blocks, u8 id, s64 address);
/* matching device: with a name of its own memcpy stays a call. */
void *copyBytes(void *target, const void *source, u32 size) asm("memcpy");

GParam *sceGsGetGParam();
s32 sceGsSyncPath(s32 mode, u16 timeout);
s32 sceGsSyncV(s32 mode);           /* waits for the next half picture; 1 for an odd one */
s32 sceGsSetDefStoreImage(void *self, s16 page, s16 width64, s16 format, s16 x, s16 y, s16 width, s16 height);
s32 sceGsExecStoreImage(void *self, s32 target);
u32 *sceDmaGetChan(s32 channel);
s32 sceDmaSync(u32 *channel, s32 mode, s32 timeout);
s32 sceDmaSend(u32 *channel, s32 tag);
void FlushCache(s32 mode);
s32 DIntr();
s32 EIntr();
s32 SleepThread();
s32 iWakeupThread(s32 thread);
s32 CreateThread(ThreadParam *param);
s32 StartThread(s32 thread, void *argument);
s32 AddIntcHandler(s32 cause, s32 (*handler)(s32), s32 next);
s32 EnableIntc(s32 cause);

/* An interrupt handler ends with this macro of the SDK (eekernel.h). */
#define ExitHandler() __asm__ __volatile__("sync.l; ei")

/* A tag for the GS: the number of entries, whether no other packet follows, and the registers in each entry. */
static inline u64 gifTag(s32 count, s32 isLast, s32 registers)
{
    return (u64)count | ((u64)isLast << 15) | ((u64)registers << 60);
}

/* Begins a packet of writes into registers of the GS and returns the place of the first one. */
static inline u64 *beginWrites(void *packet, s32 count)
{
    u64 *place = dmaPacket_addDirect(packet, count + 1, 0x10, 0);
    place[0] = gifTag(count, 1, 1);
    place[1] = 0xE;             /* each entry is A+D: a value and the number of its register */
    place += 2;
    return place;
}

/* matching device: a request as it is seen from the begin of the object; its address is calculated without the offset of the
 * requests. */
struct RequestPlace {
    u8 before[0x1D8];
    SubScreenRequest request;
};

static inline RequestPlace *placeOf(SubScreen *self, s32 number)
{
    return (RequestPlace *)(number * sizeof(SubScreenRequest) + (u32)self);
}

void screen_setClearColor(s32 red, s32 green, s32 blue, s32 alpha)
{
    Screen *screen = theScreen;
    screen->clear.color.red = red;
    screen->clear.color.green = green;
    screen->clear.color.blue = blue;
    screen->clear.color.alpha = alpha;
}

void screen_getClearColor(u8 *red, u8 *green, u8 *blue, u8 *alpha)
{
    const Screen *screen = theScreen;
    *red = screen->clear.color.red;
    *green = screen->clear.color.green;
    *blue = screen->clear.color.blue;
    *alpha = screen->clear.color.alpha;
}

/* Nothing in the program calls it. */
void screen_setPictureColor(s32 red, s32 green, s32 blue)
{
    Screen *screen = theScreen;
    screen->copy.color.red = red;
    screen->copy.color.green = green;
    screen->copy.color.blue = blue;
}

/* Called at the start of the program, after the video mode was chosen. */
void screen_create()
{
    isWideScreen = preference_prefer_wide != 0;
    if (sceGsGetGParam()->outMode == VIDEO_PAL)
        pictureHeight = 512;
    else
        pictureHeight = 448;
    Screen *screen = (Screen *)operator_new(sizeof(Screen));
    Screen_construct(screen, 512, pictureHeight, 2048, 2048);
    theScreen = screen;

    ScreenOptions options;
    options.alwaysWaits = false;
    options.framesPerPicture = 1;
    options.mayDropPictures = false;
    options.blendsDropped = false;
    options.field = SCREEN_FIELD_ANY;
    screen_setOptions(&options);
}

/* Called later in the start of the program: by then the settings are known, and the video mode may be another one. */
void screen_recreate()
{
    operator_delete(theScreen);
    theScreen = 0;
    screen_create();
}

/* A step of the main loop: sends what stands before everything that is drawn in this frame. */
void screen_beginFrame()
{
    Screen *screen = theScreen;
    u64 frames = screen->halfRateFrames;
    if (frames != 0 && (u8)(frames & 1)) {
        Screen_sendBeginDropped(screen);
        return;
    }
    Screen_sendBegin(theScreen);
}

/* Takes the shape of the television from the options: when they change, or come from a save. */
void screen_readShape()
{
    if ((u8)getGameValues()->getNumber(Octaword_fromText("wide_screen_flag")))
        isWideScreen = 1;
    else
        isWideScreen = 0;
}

/* A step of the main loop, after everything was drawn. */
void screen_present()
{
    Screen_present(theScreen);
}

s64 screen_getDrawPage()
{
    return theScreen->drawPage;
}

s64 screen_getDisplayPage()
{
    return theScreen->displayPage;
}

s64 screen_getDepthPage()
{
    return theScreen->depthPage;
}

/* For those who have drawn into another buffer and come back to the picture. */
u64 *screen_addDrawEnvironment(void *packet)
{
    Screen *screen = theScreen;
    u64 *place = beginWrites(packet, sizeof(DrawEnvironment) / sizeof(GsWrite));
    copyBytes(place, &screen->environment, sizeof(DrawEnvironment));
    return place + sizeof(DrawEnvironment) / sizeof(u64);
}

u64 *screen_addDepthClear(void *packet)
{
    Screen *screen = theScreen;
    u64 *place = beginWrites(packet, sizeof(DepthClearPacket) / sizeof(GsWrite));
    copyBytes(place, &screen->depthClear, sizeof(DepthClearPacket));
    return place + sizeof(DepthClearPacket) / sizeof(u64);
}

u64 *screen_addClear(void *packet)
{
    Screen *screen = theScreen;
    u64 *place = beginWrites(packet, sizeof(ClearPacket) / sizeof(GsWrite));
    copyBytes(place, &screen->clear, sizeof(ClearPacket));
    return place + sizeof(ClearPacket) / sizeof(u64);
}

/* Its only user, the slow change between two pictures (ScreenFadeValue_advanceSpiral), calls it with 0. */
u8 screen_setCopyOff(u32 off)
{
    u8 old = theScreen->copyOff;
    theScreen->copyOff = off;
    return old;
}

/* Nothing in the program calls it, nor the next one. */
u8 screen_isCopyOff()
{
    return theScreen->copyOff;
}

u8 screen_setClearOff(u32 off)
{
    u8 old = theScreen->clearOff;
    theScreen->clearOff = off;
    return old;
}

/*
 * While it is on, the alpha in the draw buffer says for each pixel how much of the new picture is shown, and
 * Screen_setShare does nothing. For the slow change from one picture to the next.
 */
void screen_setMixByAlpha(u8 on)
{
    Screen *screen = theScreen;
    screen->mixesByAlpha = on;
    if (on)
        screen->copy.alpha.value = ALPHA_BY_PICTURE;
    else
        screen->copy.alpha.value = ALPHA_REPLACE_FIXED;
}

void screen_setShare(s64 share)
{
    Screen_setShare(theScreen, share);
}

/* Empty in the finished game. The end of the knight's guard calls it with 1.0, probably to put a setting of the
 * picture back to normal. */
void screen_doNothingWithNumber(f32)
{
}

/*
 * FineShot_takeNext draws a picture 16 times, each time a quarter of a pixel further, for a finer picture of the screen.
 * 0, 0 is the usual place.
 */
void screen_setOffset(s64 x, s64 y)
{
    x += 0x7000;
    y += 0x8000;
    u64 height = pictureHeight;
    theScreen->environment.xyoffset.value = x | ((y - ((height >> 1) * 16)) << 32);
}

s32 screen_isPictureDropped()
{
    u64 frames = theScreen->halfRateFrames;
    s32 dropped = 0;
    if (frames != 0) {
        u64 odd = frames & 1;
        /* matching device: the bit is taken out first and made a byte after that. */
        asm("" : "+r"(odd));
        dropped = (u8)odd;
    }
    return dropped;
}

/*
 * The next frame counts as one frame long at most: it does not begin the half rate, however long it took, and may end it. The
 * pages of the pause menu call it in every frame.
 */
void screen_ignoreDelay()
{
    theScreen->ignoresDelay = true;
}

/*
 * The filter mixes each line with the next one, so that thin lines do not flicker on a television with half pictures. The
 * screen that plays the films (MpegDemoScene_update) switches it off for most of them, and on again when it goes away.
 */
void screen_setFlickerFilter(u8 on)
{
    Screen *screen = theScreen;
    screen->flickerFilter = on;
    CopyPacket_set(&screen->copy, screen->width, screen->height, screen->width, screen->height, screen->displayPage,
                   screen->drawPage, on);
    DisplayRegisters_set(&screen->display, screen->width, screen->height, 0, 0, screen->displayPage, on);
}

ScreenOptions *screen_getOptions()
{
    return &screenOptions;
}

/* Goes back to the full rate as well. A stage allows that pictures are dropped; loading, demos and films do not. */
void screen_setOptions(const ScreenOptions *options)
{
    screenOptions = *options;
    theScreen->halfRateFrames = 0;
}

/*
 * The thread for the small pictures. The interrupt handler wakes it at the mark behind a small picture. It stores the pixels in
 * the image of the request and then sends the rest of the drawing list.
 */
void subScreen_runThread()
{
    ImageInfo info;

    while (true) {
        SleepThread();
        u32 mark = REG_VIF1_MARK;
        REG_VIF1_MARK = 0;
        if (mark & MARK_SUB_SCREEN) {
            u16 id = mark;
            REG_VIF1_FBRST = VIF1_GO_ON;
            s32 packet = subScreen_getPacket(id);
            SubScreenTarget *target = subScreen_getTarget(id);
            if (packet) {
                u32 *channel = sceDmaGetChan(DMA_VIF1);
                if (target) {
                    target->getInfo(&info);
                    if (info.pixels) {
                        /* the place in blocks of 256 bytes, 32 to a page */
                        sceGsSetDefStoreImage(subScreenTransfer, (u16)(subScreen_getDrawPage() * 32), info.width / 64, 0, 0, 0,
                                              info.width, info.height);
                        FlushCache(0);
                        sceDmaSync(channel, 0, 0);
                        sceGsExecStoreImage(subScreenTransfer, info.pixels);
                        sceDmaSync(channel, 0, 0);
                    }
                } else {
                    sceDmaSync(channel, 0, 0);
                }
                *channel |= 0x40;               /* the tags of the list go to VIF1 as well */
                sceDmaSend(sceDmaGetChan(DMA_VIF1), packet);
                subScreen_removeRequest(id);
            }
        }
    }
}

/* Called when VIF1 has met a mark. */
s32 subScreen_onInterrupt(s32 cause)
{
    DIntr();
    if (cause == INTERRUPT_VIF1) {
        u32 mark = REG_VIF1_MARK;
        if (mark & MARK_SUB_SCREEN) {
            iWakeupThread(subScreenThread);
        } else if (mark == MARK_END) {
            finishedDrawings++;
            REG_VIF1_FBRST = VIF1_GO_ON;
        }
    }
    ExitHandler();
    return 0;
}

/* Nothing in the program calls it. */
void subScreen_setClearColor(s32 red, s32 green, s32 blue, s32 alpha)
{
    SubScreen *subScreen = theSubScreen;
    subScreen->environment.color.red = red;
    subScreen->environment.color.green = green;
    subScreen->environment.color.blue = blue;
    subScreen->environment.color.alpha = alpha;
}

/* Called once at the start of the program, right after screen_create. */
void subScreen_create()
{
    ThreadParam param;

    scePrintf("init subscreen\n");
    SubScreen *subScreen = (SubScreen *)operator_new(sizeof(SubScreen));
    SubScreen_construct(subScreen, 256, 224, 2048, 2048);
    theSubScreen = subScreen;
    param.entry = subScreen_runThread;
    param.stack = subScreenStack;
    param.stackSize = sizeof(subScreenStack);
    param.initPriority = 2;
    param.gpReg = &D_00734070;
    subScreenThread = CreateThread(&param);
    StartThread(subScreenThread, 0);
    AddIntcHandler(INTERRUPT_VIF1, subScreen_onInterrupt, 0);
    EnableIntc(INTERRUPT_VIF1);
}

/* Called at the end of each round of the main loop; the memory of the drawing lists is free when it returns. */
void screen_waitForDrawing()
{
    while (finishedDrawings == 0)
        sceGsSyncPath(0, 0);
    finishedDrawings = 0;
}

void subScreen_begin(s32 layer, s32 width, s32 height)
{
    SubScreen_begin(theSubScreen, layer, width, height);
}

s64 subScreen_getDrawPage()
{
    return theSubScreen->drawPage;
}

/* References, so that the caller calls the method and does not jump to it, as in the original. */
static inline s32 addRequest(SubScreen *const &self, const s32 &packet, SubScreenTarget *target)
{
    return SubScreen_addRequest(self, packet, target);
}

s32 subScreen_addRequest(s32 packet, SubScreenTarget *target)
{
    return addRequest(theSubScreen, packet, target);
}

s32 subScreen_getPacket(s32 mark)
{
    return theSubScreen->requests[mark & 7].packet;
}

SubScreenTarget *subScreen_getTarget(s32 mark)
{
    return theSubScreen->requests[mark & 7].target;
}

void subScreen_removeRequest(u16 mark)
{
    SubScreen *subScreen = theSubScreen;
    s32 enabled = DIntr();
    RequestPlace *place = placeOf(subScreen, mark & 7);
    place->request.packet = 0;
    place->request.target = 0;
    if (enabled)
        EIntr();
}

/* Called when an image goes away. */
void subScreen_forgetTarget(SubScreenTarget *target)
{
    SubScreen_forgetTarget(theSubScreen, target);
}

/* This one and screen_initialize have the form that the compiler makes for the variables of a file that have a constructor.
 * Nothing is left to do in it. */
void screen_initializeVariables(s32, s32)
{
}

/*
 * PAL and NTSC show 2560 clocks of the video signal in a line. The mixture of the two circuits is the flicker filter: with it,
 * the first circuit shows the picture one line lower than the second. 480p has no half pictures and needs none.
 */
void DisplayRegisters_set(DisplayRegisters *self, u32 width, s32 height, u32 x, s32 y, u64 displayPage, u8 flickerFilter)
{
    GParam *mode = sceGsGetGParam();
    s32 lines;
    s32 bits;
    const u64 interlacedFields = 1;
    const u64 progressive = 2;
    const u64 interlacedFrames = 3;

    self->pmode.value = 0x8063; /* both circuits, mixed with 0x80 */
    if (mode->interlaced != 0) {
        /* matching device: both branches calculate the width in units of 64 pixels, the compiler joins them. */
        if (mode->wholeFrames != 0) {
            self->smode2.value = interlacedFrames;
            bits = (width >> 6) & 0x3F;
        } else {
            self->smode2.value = interlacedFields;
            bits = (width >> 6) & 0x3F;
        }
    } else {
        self->smode2.value = progressive;
        bits = (width >> 6) & 0x3F;
    }
    self->displayBuffer2.value = ((u64)bits << 9) | displayPage;
/* The parts of a value for DISPLAY: clocks for each pixel, left and top edge, and the width of all clocks of a line. */
#define PIXEL_CLOCKS ((u64)((width + 2559) / width - 1) << 23)
#define PLACE_X(left) ((dx + (left)) & 0xFFF)
#define PLACE_Y ((dy & 0xFFF) << 12)
#define ALL_CLOCKS ((u64)2559 << 32)
    /* matching device: the number of lines goes through a variable inside the expression, and the parts have two orders. */
    if (mode->outMode == VIDEO_NTSC) {
        if (mode->wholeFrames == 1) {
            u64 dx = x * (2560 / width);
            u64 dy = y + 50;
            self->display2.value = PIXEL_CLOCKS | PLACE_X(652) | PLACE_Y | ((u64)(lines = height * 2 - 1) << 44) | ALL_CLOCKS;
        } else {
            u64 dx = x * (2560 / width);
            u64 dy = y + 50;
            self->display2.value = PIXEL_CLOCKS | ((u64)(bits = height - 1) << 44) | PLACE_X(652) | PLACE_Y | ALL_CLOCKS;
        }
    } else if (mode->outMode == VIDEO_PAL) {
        if (mode->wholeFrames == 1) {
            u64 dx = x * (2560 / width);
            u64 dy = y + 66;
            self->display2.value = PIXEL_CLOCKS | PLACE_X(684) | PLACE_Y | ((u64)(lines = height * 2 - 1) << 44) | ALL_CLOCKS;
        } else {
            u64 dx = x * (2560 / width);
            u64 dy = y + 66;
            self->display2.value = PIXEL_CLOCKS | ((u64)(bits = height - 1) << 44) | PLACE_X(684) | PLACE_Y | ALL_CLOCKS;
        }
    } else {
        self->display2.bits.height = 447;
        self->display2.bits.y = 35;
        if (preference_overscan_dtv) {
            self->display2.bits.x = 184;
            self->display2.bits.width = 1535;
            self->display2.bits.pixelClocks = 2;
        } else {
            self->display2.bits.x = 440;
            self->display2.bits.width = 1023;
            self->display2.bits.pixelClocks = 1;
        }
    }
    self->displayBuffer1.value = self->displayBuffer2.value;
    self->display1.value = self->display2.value;
    if (mode->outMode != VIDEO_480P && flickerFilter) {
        u64 left = self->display1.words[0];
        u64 top;
        self->display1.value = (self->display1.value & ~0xFFFULL) | (left & 0xFFF);
        lines = self->display1.bits.y;
        lines++;
        top = lines;
        self->display1.value = (self->display1.value & ~0x7FF000ULL) | ((top & 0x7FF) << 12);
    }
}

/*
 * The texture is read between its pixels (u and v in 1/16 of a pixel, 8 is the middle): with the flicker filter each line is
 * the mixture of two. shownWidth and shownHeight are the size on the television.
 */
void CopyPacket_set(CopyPacket *self, u32 width, s32 height, u32 shownWidth, u32 shownHeight, u64 displayPage, u32 drawPage,
                    u8 flickerFilter)
{
    u32 v = (sceGsGetGParam()->outMode == VIDEO_480P) ? 8 : 0;
    u32 u = (sceGsGetGParam()->outMode == VIDEO_480P) ? 8 : 4;
    if (flickerFilter == 0) {
        v = 8;
        u = 8;
    }
    if (preference_pseudo_wide)
        shownHeight = (shownHeight * 9) / 12;
    /* all bits but the alpha */
    WRITE(self->frame, GS_FRAME_1, ((width >> 6) << 16) | displayPage | ((u64)0xFF000000 << 32));
    WRITE(self->zbuf, GS_ZBUF_1, SCE_GS_SET_ZBUF(0, FORMAT_DEPTH_24, 1));
    WRITE(self->scissor, GS_SCISSOR_1, SCE_GS_SET_SCISSOR(0, width - 1, 0, height - 1));
    WRITE(self->xyoffset, GS_XYOFFSET_1,
          SCE_GS_SET_XYOFFSET((2048 - (u64)(width >> 1)) << 4, (2048 - (u64)((u32)height >> 1)) << 4));
    WRITE(self->test, GS_TEST_1, 0x30000);
    /* a texture of 512 x 512 with alpha */
    WRITE(self->tex0, GS_TEX0_1, (u64)(drawPage << 5) | ((u64)(width >> 6) << 14) | ((u64)0x199 << 26));
    WRITE(self->tex1, GS_TEX1_1, 0x60);
    WRITE(self->clamp, GS_CLAMP_1, ((u64)height << 34) | 9);
    WRITE(self->alpha, GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 2, 2, 0, 0));
    WRITE(self->prim, GS_PRIM, PRIM_SPRITE | PRIM_TEXTURE | PRIM_BLEND | PRIM_UV);
    self->color.address = GS_RGBAQ;
    self->color.red = 0x80;
    self->color.green = 0x80;
    self->color.blue = 0x80;
    self->color.alpha = 0x80;
    self->color.q = 0.0f;
    WRITE(self->uv0, GS_UV, (u64)u | ((u64)v << 16));
    WRITE(self->xyz0, GS_XYZ2, FIRST_CORNER(shownWidth, shownHeight));
    WRITE(self->uv1, GS_UV, (u64)((width << 4) + u) | ((u64)(((u32)height << 4) + v) << 16));
    WRITE(self->xyz1, GS_XYZ2, LAST_CORNER(shownWidth, shownHeight));
    WRITE(self->clampOff, GS_CLAMP_1, 0);
}

/* The color is black until screen_setClearColor changes it. */
void ClearPacket_set(ClearPacket *self, u64 width, u64 height)
{
    WRITE(self->test, GS_TEST_1, TEST_OFF);
    WRITE(self->prim, GS_PRIM, PRIM_SPRITE);
    self->color.address = GS_RGBAQ;
    self->color.red = 0;
    self->color.green = 0;
    self->color.blue = 0;
    self->color.alpha = 0;
    self->color.q = 0.0f;
    WRITE(self->xyz0, GS_XYZ3, FIRST_CORNER(width, height));
    WRITE(self->xyz1, GS_XYZ2, LAST_CORNER(width, height));
    WRITE(self->testAfter, GS_TEST_1, TEST_USUAL);
    WRITE(self->alpha, GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80));
}

void DrawEnvironment_set(DrawEnvironment *self, u64 width, u64 height, u64 centerX, u64 centerY, u64 drawPage, u64 depthPage)
{
    WRITE(self->frame, GS_FRAME_1, ((width >> 6) << 16) | drawPage);
    WRITE(self->zbuf, GS_ZBUF_1, SCE_GS_SET_ZBUF(depthPage, FORMAT_DEPTH_24, 0));
    WRITE(self->xyoffset, GS_XYOFFSET_1, SCE_GS_SET_XYOFFSET((centerX - (width >> 1)) << 4, (centerY - (height >> 1)) << 4));
    WRITE(self->scissor, GS_SCISSOR_1, SCE_GS_SET_SCISSOR(0, width - 1, 0, height - 1));
    WRITE(self->prmodecont, GS_PRMODECONT, 1);
    WRITE(self->colclamp, GS_COLCLAMP, 1);
    WRITE(self->dthe, GS_DTHE, 0);
    WRITE(self->fba, GS_FBA_1, 0);
    WRITE(self->test, GS_TEST_1, TEST_USUAL);
    WRITE(self->alpha, GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80));
}

void BorderPacket_set(BorderPacket *self, u32 width, u32 height, u64 displayPage, s32)
{
    WRITE(self->frame, GS_FRAME_1, (u64)((width >> 6) << 16) | displayPage);
    WRITE(self->zbuf, GS_ZBUF_1, SCE_GS_SET_ZBUF(0, FORMAT_DEPTH_24, 1));
    WRITE(self->scissor, GS_SCISSOR_1, SCE_GS_SET_SCISSOR(0, width - 1, 0, (s32)(height - 1)));
    WRITE(self->xyoffset, GS_XYOFFSET_1,
          SCE_GS_SET_XYOFFSET(((u64)0x800 - (width >> 1)) << 4, ((u64)0x800 - (height >> 1)) << 4));
    WRITE(self->test, GS_TEST_1, TEST_OFF);
    WRITE(self->prim, GS_PRIM, PRIM_SPRITE | PRIM_UV);
    self->color.red = 0x60;
    self->color.green = 0x60;
    self->color.blue = 0x60;
    self->color.alpha = 0x80;
    self->color.q = 0.0f;
    self->color.address = GS_RGBAQ;
    WRITE(self->xyz0, GS_XYZ2, FIRST_CORNER(width, height));
    WRITE(self->xyz1, GS_XYZ2, LAST_CORNER(width, height));
}

void SubScreenEnvironment_set(SubScreenEnvironment *self, u64 width, u64 height, u64 centerX, u64 centerY, u64 drawPage,
                              u64 depthPage)
{
    WRITE(self->frame, GS_FRAME_1, ((width >> 6) << 16) | drawPage);
    WRITE(self->zbuf, GS_ZBUF_1, SCE_GS_SET_ZBUF(depthPage, FORMAT_DEPTH_24, 0));
    WRITE(self->xyoffset, GS_XYOFFSET_1, SCE_GS_SET_XYOFFSET((centerX - (width >> 1)) << 4, (centerY - (height >> 1)) << 4));
    WRITE(self->scissor, GS_SCISSOR_1, SCE_GS_SET_SCISSOR(0, width - 1, 0, height - 1));
    WRITE(self->prmodecont, GS_PRMODECONT, 1);
    WRITE(self->colclamp, GS_COLCLAMP, 1);
    WRITE(self->dthe, GS_DTHE, 0);
    WRITE(self->fba, GS_FBA_1, 0);
    WRITE(self->test, GS_TEST_1, TEST_OFF);
    WRITE(self->prim, GS_PRIM, PRIM_SPRITE);
    self->color.address = GS_RGBAQ;
    self->color.red = 0;
    self->color.green = 0;
    self->color.blue = 0;
    self->color.alpha = 0;
    self->color.q = 0;
    WRITE(self->xyz0, GS_XYZ3, FIRST_CORNER(width, height));
    WRITE(self->xyz1, GS_XYZ2, LAST_CORNER(width, height));
    WRITE(self->testAfter, GS_TEST_1, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2));
}

/* Always for a picture of 512 x 448 with the display buffer at page 0, which is where the draw buffer is now. */
void SubScreenCopy_set(SubScreenCopy *self, u32 width, s32 height, u64, u32 drawPage)
{
    /* matching device: the shifted height stays in the register of the height argument. */
    register u64 clamp asm("$6");

    WRITE(self->frame, GS_FRAME_1, SCE_GS_SET_FRAME(0, 8, 0, 0));
    WRITE(self->zbuf, GS_ZBUF_1, SCE_GS_SET_ZBUF(0, FORMAT_DEPTH_24, 1));
    WRITE(self->xyoffset, GS_XYOFFSET_1, SCE_GS_SET_XYOFFSET(0x7000, 0x7200));
    WRITE(self->scissor, GS_SCISSOR_1, SCE_GS_SET_SCISSOR(0, 511, 0, 447));
    WRITE(self->test, GS_TEST_1, TEST_OFF);
    /* a texture of 256 x 256, not multiplied by a color */
    WRITE(self->tex0, GS_TEX0_1,
          (u64)(drawPage << 5) | ((u64)(width >> 6) << 14) | ((u64)8 << 26) | ((u64)8 << 30) | ((u64)1 << 35));
    WRITE(self->tex1, GS_TEX1_1, 0x60);
    self->clamp.address = GS_CLAMP_1;
    clamp = (u64)height << 34;
    self->clamp.value = clamp | 9;
    WRITE(self->prim, GS_PRIM, PRIM_SPRITE | PRIM_TEXTURE | PRIM_UV);
    WRITE(self->uv0, GS_UV, 8);
    WRITE(self->xyz0, GS_XYZ2, SCE_GS_SET_XYZ((0x1200 - width * 2) << 3, (0x11C0 - (u32)height * 2) << 3, 0));
    WRITE(self->uv1, GS_UV, SCE_GS_SET_XYZ(width * 16 + 8, (u32)height * 16, 0));
    WRITE(self->xyz1, GS_XYZ2, SCE_GS_SET_XYZ(0x9000, 0x8E00, 0));
    WRITE(self->clampOff, GS_CLAMP_1, 0);
}

void screen_initialize()
{
    screen_initializeVariables(1, 0xFFFF);
}

/* centerX, centerY: the middle of the picture in the space of the GS, in pixels. */
void Screen_construct(Screen *self, s32 width, s32 height, s32 centerX, s32 centerY)
{
    self->width = width;
    self->height = height;
#ifndef VERSION_SCPS_15096
    FrameTimes_set(&self->times);
#endif
    /* matching device: as a byte like the three fields after it; the compiler would store a bool later. */
    (u8 &)self->ignoresDelay = 0;
    self->copyOff = 0;
    self->mixesByAlpha = 0;
    self->clearOff = 0;
    self->halfRateFrames = 0;
    self->drawPage = 0;
    self->flickerFilter = 1;
    self->displayPage = (width / 64) * (height / 32);
    self->depthPage = self->displayPage * 2;
    self->paintsBorders = preference_pseudo_wide;
    DrawEnvironment_set(&self->environment, width, height, centerX, centerY, 0, self->depthPage);
    DisplayRegisters_set(&self->display, width, height, 0, 0, self->displayPage, self->flickerFilter);
    CopyPacket_set(&self->copy, width, height, width, height, self->displayPage, self->drawPage, self->flickerFilter);
    ClearPacket_set(&self->clear, width, height);
    self->depthClear.test.value = TEST_DEPTH_ONLY;
    self->depthClear.test.address = GS_TEST_1;
    self->depthClear.prim.value = PRIM_SPRITE;
    self->depthClear.prim.address = GS_PRIM;
    self->depthClear.color.red = 0;
    self->depthClear.color.green = 0;
    self->depthClear.color.blue = 0;
    self->depthClear.color.alpha = 0;
    self->depthClear.color.q = 0;
    self->depthClear.color.address = GS_RGBAQ;
    self->depthClear.xyz0.value = (((0x1000 - (u64)width) >> 1) << 4) | (((0x1000 - (u64)height) >> 1) << 20);
    self->depthClear.xyz0.address = GS_XYZ3;
    self->depthClear.xyz1.value = ((((u64)width + 0x1000) >> 1) << 4) | ((((u64)height + 0x1000) >> 1) << 20);
    self->depthClear.xyz1.address = GS_XYZ2;
    self->depthClear.testAfter.value = TEST_USUAL;
    self->depthClear.testAfter.address = GS_TEST_1;
    BorderPacket_set(&self->borders, width, height, self->displayPage, self->drawPage);
    FlushCache(0);
}

/* The four limits of FrameTimes. */
#ifdef VERSION_SCPS_15096
#define TIME_FRAME(self) 2450000
#define TIME_IN_TIME(self) 2400000
#define TIME_LATE(self) 2600000
#define TIME_MISSED(self) 2800000
#else
#define TIME_FRAME(self) (self)->times.frame
#define TIME_IN_TIME(self) (self)->times.inTime
#define TIME_LATE(self) (self)->times.late
#define TIME_MISSED(self) (self)->times.missed
#endif

typedef int Words __attribute__((vector_size(16)));

/* matching device: the low word of a register as a number, and the smaller one of two numbers without a jump. */
static inline f32 lowFloat(Words v)
{
    f32 result;
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline s32 lowWord(Words v)
{
    s32 result;
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline Words smaller(s32 a, s32 b)
{
    Words result;
    asm("pminw %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

/*
 * Waits until the drawing is done and the television begins a new half picture, then writes the display registers.
 *
 * The time since the last call decides:
 *   shorter than a frame       wait
 *   longer                     show it at once, or wait if alwaysWaits is set
 *   much longer ("missed")     show it at once, and begin the half rate if mayDropPictures is set
 * (With framesPerPicture 2 all these limits are twice as long.) At half rate every second call returns at once; the others wait
 * if the last picture was shown less than two frames ago. After more than 50 frames of it, the first one that is not late ends
 * it; then every second picture comes in softly for a while (framesInTime), so that the change is not seen.
 */
void Screen_present(Screen *self)
{
    ScreenOptions *options = screen_getOptions();
    s64 now;
    s32 duration;
    s32 field;

    if (self->halfRateFrames != 0) {
        self->halfRateFrames++;
        if ((self->halfRateFrames & 1) == 0) {
            now = GetTimerSystemTime();
            goto end;
        }
    }
    {
        /* the place of the picture on the television, from the options */
        ValueTable *values = getGameValues();
        simd::Octaword key = Octaword_fromText("screen_displace");
        simd::Octaword value = values->getName(key);
        Words place = (Words)value.lo;
        DisplayRegisters_set(&self->display, self->width, self->height, (s32)(lowFloat(place) * 10.1f),
                             (s32)(lowFloat(__builtin_mips5900_prot3w(place)) * 10.1f), self->displayPage, self->flickerFilter);
    }
    sceGsSyncPath(0, 0);
    now = GetTimerSystemTime();
    duration = (s32)(now - lastFrameTime);
    if (duration > 20000000)            /* more than 1/8 of a second: something was loaded */
        duration = TIME_IN_TIME(self);
    if (self->ignoresDelay != 0) {
        Words limited = smaller(TIME_FRAME(self), duration);
        self->ignoresDelay = false;
        framesInTime = 0;
        duration = lowWord(limited);
    }

    field = 0;
    if (self->halfRateFrames == 0) {
        if (duration < TIME_FRAME(self) * options->framesPerPicture)
            goto wait;
        if (duration < TIME_MISSED(self) * options->framesPerPicture)
            goto late;
        if (options->mayDropPictures) {
            self->halfRateFrames = 1;
            framesInTime = 0;
        }
    } else {
        if (duration < TIME_LATE(self) * options->framesPerPicture && self->halfRateFrames > 50) {
            self->halfRateFrames = 0;
            framesInTime = 1;
        }
#ifdef VERSION_SCPS_15096
        if ((u64)(now - lastPictureTime) < TIME_IN_TIME(self) * 2)
            goto wait;
#else
        if ((s32)(now - lastPictureTime) < TIME_FRAME(self) * 2)
            goto wait;
#endif
    late:
        if (options->alwaysWaits) {
        wait:
            field = sceGsSyncV(0);
        }
    }

    if (options->mayDropPictures) {
        s32 inTime = framesInTime;
        s64 share = FULL_SHARE;
        if (inTime > 0) {
            if (inTime < 100 || duration < TIME_IN_TIME(self)) {
                if (inTime < 200)
                    framesInTime = inTime + 1;
            } else if (inTime >= 6) {
                framesInTime = inTime - 5;
            } else {
                framesInTime = 6;
            }
            /* every second picture comes in weaker, less and less so */
            if ((framesInTime & 1) == 0 && framesInTime < 200)
                share = framesInTime * (FULL_SHARE - DROPPED_SHARE) / 200 + DROPPED_SHARE;
        }
        Screen_setShare(self, share);
    } else {
        Screen_setShare(self, FULL_SHARE);
    }

    {
        s32 wanted = options->field;    /* field is 1 in an odd half picture, 0 in an even one or without a wait */
        if (wanted == SCREEN_FIELD_EVEN) {
            if (field != 0)
                sceGsSyncV(0);
        } else if (wanted == SCREEN_FIELD_ODD) {
            if (field != wanted)
                sceGsSyncV(0);
        }
    }
    REG_GS_PMODE = self->display.pmode.value;
    REG_GS_SMODE2 = self->display.smode2.value;
    REG_GS_DISPFB2 = self->display.displayBuffer2.value;
    REG_GS_DISPLAY2 = self->display.display2.value;
    REG_GS_DISPFB1 = self->display.displayBuffer1.value;
    REG_GS_DISPLAY1 = self->display.display1.value;
    now = GetTimerSystemTime();
    lastPictureTime = now;
end:
    lastFrameTime = now;
}

/* Sends one packet into the first drawing list: borders, copy of the last picture, draw environment and clear. */
void Screen_sendBegin(Screen *self)
{
    s32 count = sizeof(DrawEnvironment) / sizeof(GsWrite);
    DrawLayer *layer = renderContexts[0];
    u8 *place = (u8 *)RenderContext_beginFirstPacket(layer);
    if (!self->copyOff)
        count = (sizeof(DrawEnvironment) + sizeof(CopyPacket)) / sizeof(GsWrite);
    if (!self->clearOff)
        count += sizeof(ClearPacket) / sizeof(GsWrite);
    if (self->paintsBorders)
        count += sizeof(BorderPacket) / sizeof(GsWrite);
    place = (u8 *)dmaPacket_addDirect(place, count + 1, 0x10, 0);
    ((u64 *)place)[0] = gifTag(count, 1, 1);
    ((u64 *)place)[1] = 0xE;
    place += 2 * sizeof(u64);
    if (self->paintsBorders) {
        copyBytes(place, &self->borders, sizeof(BorderPacket));
        place += sizeof(BorderPacket);
        self->paintsBorders = 0;
    }
    if (!self->copyOff) {
        copyBytes(place, &self->copy, sizeof(CopyPacket));
        place += sizeof(CopyPacket);
    }
    copyBytes(place, &self->environment, sizeof(DrawEnvironment));
    place += sizeof(DrawEnvironment);
    if (!self->clearOff) {
        copyBytes(place, &self->clear, sizeof(ClearPacket));
        place += sizeof(ClearPacket);
    }
    RenderContext_endFirstPacket(layer, (s32)place);
}

/*
 * The same for a frame that is left out: nothing is cleared, for the picture in the draw buffer is needed again. With
 * blendsDropped it comes in with a share of 3/16 now and completely with the next frame.
 */
void Screen_sendBeginDropped(Screen *self)
{
    if (self->mixesByAlpha != 0)
        return;
    DrawLayer *layer = renderContexts[0];
    s32 count = (sizeof(CopyPacket) + sizeof(DrawEnvironment)) / sizeof(GsWrite);
    u8 *place = (u8 *)dmaPacket_addDirect((void *)RenderContext_beginFirstPacket(layer), count + 1, 0x10, 0);
    ((u64 *)place)[0] = gifTag(count, 1, 1);
    ((u64 *)place)[1] = 0xE;
    place += 2 * sizeof(u64);
    copyBytes(place, &self->copy, sizeof(CopyPacket));
    if (screen_getOptions()->blendsDropped)
        ((CopyPacket *)place)->alpha.value = SCE_GS_SET_ALPHA(0, 1, 2, 1, DROPPED_SHARE);
    place += sizeof(CopyPacket);
    copyBytes(place, &self->environment, sizeof(DrawEnvironment));
    place += sizeof(DrawEnvironment);
    RenderContext_endFirstPacket(layer, (s32)place);
}

void Screen_setShare(Screen *self, s64 share)
{
    if (self->mixesByAlpha == 0) {
        if (share == FULL_SHARE) {
            self->copy.alpha.value = ALPHA_REPLACE;
            return;
        }
        self->copy.alpha.value = (share << 32) | 0x64;
    }
}

void SubScreen_construct(SubScreen *self, s32 width, s32 height, s32 centerX, s32 centerY)
{
    self->drawPage = screen_getDrawPage();
    self->displayPage = screen_getDisplayPage();
    self->depthPage = screen_getDepthPage();
    SubScreenEnvironment_set(&self->environment, width, height, centerX, centerY, self->drawPage, self->depthPage);
    SubScreenCopy_set(&self->copy, width, height, self->displayPage, self->drawPage);
    FlushCache(0);
    for (s32 i = 0; i < 8; i++)
        self->requests[i].packet = 0;
}

/*
 * The small picture takes two drawing lists. Its environment stands at the head of the first; that of the usual picture comes
 * back at the end of the second.
 */
void SubScreen_begin(SubScreen *self, s32 layer, s32 width, s32 height)
{
    SubScreenEnvironment_set(&self->environment, width, height, 2048, 2048, self->drawPage, self->depthPage);
    DrawLayer *own = renderContexts[layer++];
    u64 *place = beginWrites((void *)RenderContext_beginFirstPacket(own), sizeof(SubScreenEnvironment) / sizeof(GsWrite));
    copyBytes(place, &self->environment, sizeof(SubScreenEnvironment));

    /* matching device: the end of the packet stays in s4 across the copy. */
    register u64 *end asm("s4") = place + sizeof(SubScreenEnvironment) / sizeof(u64);
    asm("" : "+r"(end));
    RenderContext_endFirstPacket(own, (s32)end);

    DrawLayer *next = renderContexts[layer];
    RenderContext_endLastPacket(next, (s32)screen_addDrawEnvironment((void *)RenderContext_beginLastPacket(next)));
}

/* packet: the rest of the drawing list behind the mark. target may be 0. */
s32 SubScreen_addRequest(SubScreen *self, s32 packet, SubScreenTarget *target)
{
    for (s32 i = 0; i < 8; i++) {
        SubScreenRequest *request = &self->requests[i];
        if (request->packet == 0) {
            request->packet = packet;
            request->target = target;
            return (i | MARK_SUB_SCREEN) & 0xFFFF;
        }
    }
    return 0;
}

void SubScreen_forgetTarget(SubScreen *self, SubScreenTarget *target)
{
    s32 enabled = DIntr();
    for (s32 i = 0; i < 8; i++) {
        RequestPlace *place = placeOf(self, i);
        if (place->request.target == target)
            place->request.target = 0;
    }
    if (enabled != 0)
        EIntr();
}

#ifndef VERSION_SCPS_15096
void FrameTimes_set(FrameTimes *self)
{
    if (sceGsGetGParam()->outMode != VIDEO_PAL) {
        self->frame = 2457060;
        self->inTime = 2410060;
        self->late = 2660060;
        self->missed = 2860060;
    } else {
        self->frame = 2946120;
        self->inTime = 2899120;
        self->late = 3149120;
        self->missed = 3349120;
    }
}
#endif
}
