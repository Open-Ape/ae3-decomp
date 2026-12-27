/*
 * Draws snow, rain, mist and lens flares; include/game/effects/weather_and_flares.h says how the weather works and who calls
 * these functions. Each one writes packets for the vector unit and the graphics chip into the layer that it gets.
 */
#include "game/effects/weather_and_flares.h"
#include "game/collision/geometry.h"

struct Camera;                              /* the camera of the game */
struct TextureTable;                        /* all textures of the game by name */

/* What the graphics library knows of a camera. */
struct RenderCamera {
    u8 unknown_000[0x2E0];
    Matrix edges;                           /* 0x2E0: turns a point into its distances to the four edges of the view */
};

/* What a packet needs: its place in the layer and the textures that have to be loaded. */
struct TextureRequest;
extern "C" void GsState_construct(TextureRequest *);

struct TextureRequest {
    f32 order;                              /* 0x00 */
    s32 *textures;                          /* 0x04 */
    u32 count;                              /* 0x08 */
    s32 unknown_0C[3];

    TextureRequest() { GsState_construct(this); }
};

/* The registers of the graphics chip that are set here. */
enum {
    REGISTER_TEX0_1 = 0x06,                 /* where the texture lies, and its size */
    REGISTER_CLAMP_1 = 0x08,                /* which part of the texture is used */
    REGISTER_TEX1_1 = 0x14,                 /* smooth steps between the pixels of the texture */
    REGISTER_XYOFFSET_1 = 0x18,             /* the coordinates of the first pixel */
    REGISTER_TEXFLUSH = 0x3F,               /* the texture has changed */
    REGISTER_SCISSOR_1 = 0x40,              /* the part that may be drawn on */
    REGISTER_ALPHA_1 = 0x42,                /* how something new is mixed with the picture */
    REGISTER_TEST_1 = 0x47,                 /* which pixels are drawn */
    REGISTER_FRAME_1 = 0x4C                 /* where the picture lies */
};

/* TEST_1 */
enum {
    TEST_DEPTH_AND_WRITE = 0x51000,         /* only in front of the stage; may write the depth too */
    TEST_DEPTH = 0x51001,                   /* only in front of the stage; the depth stays as it is */
    TEST_ALWAYS = 0x31001,                  /* everywhere; the depth stays as it is */
    TEST_COLOR_ONLY = 0x33001               /* everywhere; the depth and the alpha of the picture stay as they are */
};

/* ALPHA_1 */
static const u64 BLEND_NORMAL = 0x8000000044ULL;                /* the usual mixture by the alpha of what is drawn */
static const u64 BLEND_ADD_BY_PICTURE_ALPHA = 0x8000000058ULL;  /* added, multiplied with the alpha of the picture */
/* Both keep the color of the picture, so that only its alpha is written: for one color and for a texture. */
static const u64 BLEND_ONLY_ALPHA_PLAIN = 0x68;
static const u64 BLEND_ONLY_ALPHA = 0x64;

/* The programs in the vector unit make a quarter of the particles each time, so they are started four times in a packet. */
enum { WEATHER_PARTS = 4 };

extern "C" {
extern const simd::Octaword weather_snowTexture;        /* "f_snw_yuki01" */
extern const simd::Octaword weather_mistTexture;        /* "fx_mist" */
extern Camera *D_0064943C;                              /* the camera of the game */
extern u8 D_00628260[];                                 /* a packet that loads the programs into the vector unit */
/* The addresses of the programs for snow, rain and mist in the memory of the vector unit. */
extern u8 D_0[], D_4A0[], D_A18[];

f32 fastSin(f32);
f32 fastCos(f32);
f32 SceneCamera_getZoom(Camera *);                            /* 60 / the angle of view in degrees */

/* The picture (file screen). */
extern s32 pictureHeight;                                  /* its height: 448, or 512 on PAL; its width is always 512 */
extern s32 isWideScreen;                                  /* 1: for a screen of 16:9 */
s64 screen_getDrawPage();                                    /* the page of the picture memory in which it is drawn */
s64 screen_getDisplayPage();                                    /* the page of the other picture buffer */
u64 *screen_addDrawEnvironment(u64 *packet);                        /* from now on drawing goes into the picture again */
void *memcpy(void *, const void *, u32);

TextureTable *getTexDb();
s32 TexDb_find(TextureTable *, const simd::Octaword *name);      /* the number of a texture */

/* The graphics library. */
s32 RenderContext_getState(RenderLayer *, const TextureRequest *);           /* a group of textures for the request */
s32 RenderContext_useState(RenderLayer *, s32 textureGroup);
u8 *RenderContext_beginPacket(RenderLayer *, f32);                              /* opens a packet */
void RenderContext_endPacket(RenderLayer *, u8 *end);                         /* closes it */
RenderCamera *RenderContext_getCamera(RenderLayer *);                         /* the camera of the layer */
const Matrix *I3dPreparedCamera_getWorldToView(RenderCamera *);                        /* from the stage to the camera */
const Matrix *I3dPreparedCamera_getViewToClip(RenderCamera *);                        /* the perspective */
const Matrix *I3dPreparedCamera_getClipToScreen(RenderCamera *);                        /* to the coordinates of the graphics chip */
const Matrix *I3dPreparedCamera_getViewToWorld(RenderCamera *);                        /* from the camera to the stage: its axes and position */

/* These write at the first argument and return the end. */
u8 *dmaPacket_addGsRegister(u8 *packet, u64 registerNumber, u64 value);
/* A tag for the DMA controller, with two codes for the vector unit. matching device: the address has 32 bits here. */
u8 *dmaPacket_addTag(u8 *packet, s32 quadwords, s32 id, s32 address, u32 code0, s64 code1);
u8 *dmaPacket_addTextureSettings(u8 *packet, s32 textureRegisters);
s32 GsStateEntry_useTexture(s32 textureGroup, s32 slot);          /* the registers of a texture of the group */
u64 *dmaPacket_addDirect(u64 *packet, s32 quadwords, s32 id, s64 address);
u64 *dmaPacket_addSprite(u64 *packet, u64 from, u64 to, u64 color);       /* a rectangle */
/* The same with the texture. */
u64 *dmaPacket_addUvSprite(u64 *packet, u64 from, u64 to, u64 textureFrom, u64 textureTo, u64 color);
u8 *dmaPacket_addVu1Program(u8 *packet);                          /* loads the usual programs into the vector unit again */
}

/* Codes for the vector unit: wait until the graphics chip is done; start the program at an address (in units of 8 bytes); take
 * the numbers that follow, 18 or 17 vectors. */
static const u32 VIF_FLUSH = 0x11000000;
static const u32 VIF_START = 0x14000000;
static const u32 VIF_UNPACK_WEATHER = 0x6C128000;
static const u32 VIF_UNPACK_RAIN = 0x6C118000;

/* Write one value at the end of a packet and return the new end. */
static inline u8 *append(u8 *packet, u128 value)
{
    *(u128 *)packet = value;
    return packet + 16;
}
static inline u8 *append(u8 *packet, Vec value)
{
    *(Vec *)packet = value;
    return packet + 16;
}
static inline u8 *append(u8 *packet, const Matrix &m)
{
    *(Matrix *)packet = m;
    return packet + sizeof(Matrix);
}
/* One quadword of a packet. matching device: a union, so that the compiler keeps these writes apart from others. */
union Quadword {
    u128 all;
    u64 pair[2];
    s32 word[4];
};
static inline u8 *append(u8 *packet, s32 x, s32 y, s32 z, s32 w)
{
    ((Quadword *)packet)->word[0] = x;
    ((Quadword *)packet)->word[1] = y;
    ((Quadword *)packet)->word[2] = z;
    ((Quadword *)packet)->word[3] = w;
    return packet + 16;
}
static inline u8 *append(u8 *packet, s32 value)
{
    *(s32 *)packet = value;
    return packet + 16;
}
static inline u8 *append(u8 *packet, u64 low, u64 high)
{
    ((u64 *)packet)[0] = low;
    ((u64 *)packet)[1] = high;
    return packet + 16;
}
static inline u64 *writeRegister(u64 *packet, u64 registerNumber, u64 value)
{
    return (u64 *)dmaPacket_addGsRegister((u8 *)packet, registerNumber, value);
}
/* Codes for the vector unit; the first half of the quadword stays empty. */
static inline u8 *appendCodes(u8 *packet, u32 first, u32 second)
{
    ((u64 *)packet)[0] = 0;
    ((u32 *)packet)[2] = first;
    ((u32 *)packet)[3] = second;
    return packet + 16;
}

static inline Matrix inverse(const Matrix &m)
{
    Matrix r;
    Matrix_invert(&r, &m);
    return r;
}
static inline Vec multiply(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }
static inline Vec smaller(Vec a, Vec b) { return __builtin_mips5900_vmini(15, a, b, a); }
static inline Vec larger(Vec a, Vec b) { return __builtin_mips5900_vmax(15, a, b, a); }
static inline Vec withoutFraction(Vec v)
{
    Vec whole = __builtin_mips5900_vftoi0(15, v, v);
    Vec r;                                  /* every lane is written by the conversion */
    return __builtin_mips5900_vitof0(15, whole, r);
}

/* A number of a vector, written in place. matching device: as Lane::set, but the mask is a plain number of 128 bits. */
struct SwingLane : Lane {
    SwingLane(simd::Vector &v, s32 i) : Lane(&v, i) {}
    static u128 replaced(u128 v, s32 i, f32 value)
    {
        u128 mask = 0xFFFFFFFF;
        VecPairs word;
        asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
        asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(16 - i * 4));
        VecPairs others = __builtin_mips5900_pnor((VecPairs)mask, (VecPairs)(u128)0);
        return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((VecPairs)v, others), word);
    }
    void operator=(f32 value) const { vector->quad = replaced(vector->quad, index, value); }
};

/* The number of a texture, in memory for a TextureRequest. */
struct TextureNumber {
    s32 number;
    TextureNumber(const simd::Octaword &name) : number(TexDb_find(getTexDb(), &name)) {}
};

/*
 * Draws the snow. The middle of the box lies in front of the camera, half a box away, but the box does not leave the region from
 * minimum to maximum. When the box moves, the particles stay where they are in the stage: what its corner is away from a
 * multiple of its size goes into the offset. Each of the four parts swings in another direction, by 1/200 of the box.
 */
void weather_drawSnow(RenderLayer *layer, u128 box, s32 count, u128 moved, u128 size, u128 maximum, u128 minimum, f32 phase)
{
    RenderCamera *camera = RenderContext_getCamera(layer);
    const Matrix *view = I3dPreparedCamera_getWorldToView(camera);
    const Matrix *projection = I3dPreparedCamera_getViewToClip(camera);
    const Matrix *screen = I3dPreparedCamera_getClipToScreen(camera);
    Matrix viewProjection = *projection * *view;
    Matrix cameraMatrix = inverse(*view);

    f32 depth = getZ(box);
    Vec center = (Vec)makeVecHighFirst(0.0f, 0.0f, depth * 0.5f, 1.0f);
    center = transform(cameraMatrix, center);
    Vec corner = subtract(center, scale((Vec)box, 0.5f));
    corner = smaller(subtract((Vec)maximum, (Vec)box), corner);
    corner = larger((Vec)minimum, corner);
    u128 origin = (u128)corner;
    Vec inverseBox = (Vec)makeVecHighFirst(1.0f / getX(box), 1.0f / getY(box), 1.0f / depth, 0.0f);
    Vec whole = multiply(withoutFraction(multiply(corner, inverseBox)), (Vec)box);
    Vec one = (Vec)makeVec(1.0f, 1.0f, 1.0f, 0.0f);
    Vec first = add(one, multiply(subtract(whole, corner), inverseBox));
    u128 still = (u128)first;

    TextureRequest request;
    simd::Octaword name = weather_snowTexture;
    TextureNumber texture(name);
    request.order = 100000.0f;
    request.textures = &texture.number;
    request.count = 1;
    s32 group = RenderContext_getState(layer, &request);
    RenderContext_useState(layer, group);
    u8 *packet = RenderContext_beginPacket(layer, 0.0f);
    packet = dmaPacket_addTextureSettings(packet, GsStateEntry_useTexture(group, 0));
    packet = dmaPacket_addGsRegister(packet, REGISTER_ALPHA_1, BLEND_NORMAL);
    packet = dmaPacket_addGsRegister(packet, REGISTER_TEST_1, TEST_DEPTH);
    packet = dmaPacket_addTag(packet, 0, 0x50, (s32)D_00628260, 0, 0);
    /* The size belongs to an angle of view of 60 degrees; with a smaller angle the particles are larger. */
    f32 zoom = SceneCamera_getZoom(D_0064943C);
    Vec seenSize = scale((Vec)size, zoom);
    u128 sizeInView = (u128)seenSize;

    for (s32 i = 0; i < WEATHER_PARTS; i++) {
        simd::Vector swing = { makeVecHighFirst(0.0f, 0.0f, 0.0f, 0.0f) };
        f32 angle = phase + i * 1.2f;
        SwingLane(swing, 0) = fastSin(angle) * 0.005f;
        lane(swing, 2) = fastCos(angle) * 0.005f;
        packet = dmaPacket_addTag(packet, 19, 0x10, 0, 0, VIF_UNPACK_WEATHER);
        f32 start = i * 0.2f;
        /* What the program reads. The places of the particles in the box are random numbers plus the offset, from 0 to 1. */
        packet = append(packet, viewProjection);
        packet = append(packet, *screen);
        packet = append(packet, origin);                                             /* corner of the box; its size */
        packet = append(packet, box);
        packet = append(packet, add(add(add((Vec)still, (Vec)moved), (Vec)swing.quad),
                                    (Vec)makeVecHighFirst(1.0f, 1.0f, 1.0f, 0.0f)));
        packet = append(packet, count / WEATHER_PARTS);                              /* particles of this part */
        packet = append(packet, makeVecHighFirst(start + 0.123f, start + 0.456f, 0.789f - start, 0.0f)); /* the random start */
        packet = append(packet, makeVecHighFirst(0.0f, 0.0f, 0.0f, 0.0f));           /* the texture from here ... */
        packet = append(packet, makeVecHighFirst(1.0f, 1.0f, 0.0f, 0.0f));           /* ... to here */
        packet = append(packet, sizeInView);
        packet = append(packet, 255, 255, 255, 128);                                 /* red, green, blue, alpha */
        packet = append(packet, 0x502B400000008001ULL, (u64)0x52521);                /* the chip gets sprites */
        packet = appendCodes(packet, VIF_FLUSH, VIF_START | ((u32)D_0 / 8));
    }
    RenderContext_endPacket(layer, dmaPacket_addVu1Program(packet));
}

/*
 * Draws the rain, as the snow, but with lines in place of pictures and without a region: it falls everywhere in the stage.
 */
void weather_drawRain(RenderLayer *layer, s32 boxSize, s32 count, u128 moved, u128 streak)
{
    RenderCamera *camera = RenderContext_getCamera(layer);
    const Matrix *view = I3dPreparedCamera_getWorldToView(camera);
    const Matrix *projection = I3dPreparedCamera_getViewToClip(camera);
    const Matrix *screen = I3dPreparedCamera_getClipToScreen(camera);
    Matrix viewProjection = *projection * *view;
    Matrix cameraMatrix = inverse(*view);

    f32 size = boxSize;
    f32 half = size * 0.5f;
    Vec one = (Vec)makeVec(1.0f, 1.0f, 1.0f, 0.0f);
    Vec toCenter = scale(one, half);
    Vec center = (Vec)makeVecHighFirst(0.0f, 0.0f, half, 1.0f);
    center = transform(cameraMatrix, center);
    f32 inverseSize = 1.0f / size;
    Vec corner = subtract(center, toCenter);
    u128 origin = (u128)corner;
    Vec whole = scale(withoutFraction(scale(corner, inverseSize)), size);
    Vec first = add(one, scale(subtract(whole, corner), inverseSize));
    u128 still = (u128)first;

    TextureRequest request;
    request.order = 100000.0f;
    request.textures = 0;
    request.count = 0;
    RenderContext_useState(layer, RenderContext_getState(layer, &request));
    u8 *packet = RenderContext_beginPacket(layer, 0.0f);
    packet = dmaPacket_addGsRegister(packet, REGISTER_ALPHA_1, BLEND_NORMAL);
    packet = dmaPacket_addGsRegister(packet, REGISTER_TEST_1, TEST_DEPTH_AND_WRITE);
    packet = dmaPacket_addTag(packet, 0, 0x50, (s32)D_00628260, 0, 0);

    for (s32 i = 0; i < WEATHER_PARTS; i++) {
        packet = dmaPacket_addTag(packet, 18, 0x10, 0, 0, VIF_UNPACK_RAIN);
        f32 start = i * 0.2f;
        /* What the program reads. The places of the particles in the box are random numbers plus the offset, from 0 to 1. */
        packet = append(packet, viewProjection);
        packet = append(packet, *screen);
        packet = append(packet, origin);                                             /* corner of the box; its size */
        packet = append(packet, makeVecHighFirst(300.0f, 300.0f, 300.0f, 0.0f));     /* boxSize does not count here */
        packet = append(packet, add(add((Vec)still, (Vec)moved), (Vec)makeVecHighFirst(1.0f, 1.0f, 1.0f, 0.0f)));
        packet = append(packet, count / WEATHER_PARTS);                              /* particles of this part */
        packet = append(packet, makeVecHighFirst(start + 0.123f, start + 0.456f, 0.789f - start, 0.0f)); /* the random start */
        packet = append(packet, 176, 176, 176, 0);                                   /* color and alpha at one end */
        packet = append(packet, 176, 176, 176, 16);                                  /* and at the other end */
        packet = append(packet, streak);
        packet = append(packet, 0x4064C00000008001ULL, (u64)0x5151);                 /* the chip gets smooth lines */
        packet = appendCodes(packet, 0, VIF_START | ((u32)D_4A0 >> 3));
    }
    RenderContext_endPacket(layer, dmaPacket_addVu1Program(packet));
}

/* ---- The lens flare ---- */

/* A vector as an object, for the squares on the screen. matching device: a plain Vec would be kept in another register. */
struct ScreenVector : simd::Vector {
    ScreenVector() {}
    ScreenVector(Vec v) { quad = (u128)v; }
};
static inline ScreenVector operator*(ScreenVector a, ScreenVector b)
{
    Vec r;                                  /* every lane is written, here and below */
    return ScreenVector(__builtin_mips5900_vmul(15, (Vec)a.quad, (Vec)b.quad, r));
}
static inline ScreenVector operator-(ScreenVector a, ScreenVector b)
{
    Vec r;
    return ScreenVector(__builtin_mips5900_vsub(15, (Vec)a.quad, (Vec)b.quad, r));
}
static inline ScreenVector smaller(ScreenVector a, ScreenVector b)
{
    Vec r;
    return ScreenVector(__builtin_mips5900_vmini(15, (Vec)a.quad, (Vec)b.quad, r));
}
static inline ScreenVector larger(ScreenVector a, ScreenVector b)
{
    Vec r;
    return ScreenVector(__builtin_mips5900_vmax(15, (Vec)a.quad, (Vec)b.quad, r));
}
static inline Vec screenVec(f32 x, f32 y) { return (Vec)makeVecHighFirst(x, y, 0.0f, 0.0f); }
static inline ScreenVector screenVector(f32 x, f32 y) { return ScreenVector(screenVec(x, y)); }

/* Between numbers and the 1/16 of the graphics chip. */
static inline Vec toSixteenths(Vec v) { return (Vec)__builtin_mips5900_vftoi4(15, v, v); }
static inline Vec fromSixteenths(Vec v)
{
    Vec r;
    return __builtin_mips5900_vitof4(15, v, r);
}
static inline ScreenVector toSixteenths(ScreenVector v) { return ScreenVector(toSixteenths((Vec)v.quad)); }
static inline ScreenVector fromSixteenths(ScreenVector v) { return ScreenVector(fromSixteenths((Vec)v.quad)); }
static inline s32 wordX(u128 v)
{
    s32 x;
    /* matching device: the low word as an integer. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline s32 wordY(u128 v) { return wordX((u128)__builtin_mips5900_prot3w((VecWords)v)); }

static inline bool isLess(f32 a, f32 b) { return a < b; }
static inline bool anyBelow(simd::Vector &v, f32 limit)
{
    if (lane(v, 0) < limit || lane(v, 1) < limit || lane(v, 2) < limit || lane(v, 3) < limit)
        return true;
    return false;
}
static inline f32 smallestOf(simd::Vector &v)
{
    f32 smallest = lane(v, 0);
    if (isLess(lane(v, 1), smallest))
        smallest = lane(v, 1);
    if (isLess(lane(v, 2), smallest))
        smallest = lane(v, 2);
    if (isLess(lane(v, 3), smallest))
        smallest = lane(v, 3);
    return smallest;
}

/* Three registers of the graphics chip: for each one its value and then its number. */
struct ThreeRegisters { u64 data[6]; };

static inline u64 *writeRegisters(u64 *packet, const ThreeRegisters &registers)
{
    packet = dmaPacket_addDirect(packet, 4, 0x10, 0);
    packet[0] = (1ULL << 60) | 0x8003;
    packet[1] = 0xE;
    packet += 2;
    memcpy(packet, &registers, sizeof(registers));
    packet += 6;
    return packet;
}

/* The end of the part that may be drawn on; it begins at 0, 0. */
static inline u64 lastPixel(u64 x, u64 y) { return (x << 16) | (y << 48); }

/* From now on everything is drawn into a square of 128 x 128 pixels, which begins at the coordinates 0x7C00, 0x7C00. */
static inline u64 *drawIntoSquare(u64 *packet, ThreeRegisters &r, u64 frame)
{
    r.data[0] = frame;
    r.data[1] = REGISTER_FRAME_1;
    r.data[3] = REGISTER_SCISSOR_1;
    r.data[2] = lastPixel(127, 127);
    r.data[5] = REGISTER_XYOFFSET_1;
    r.data[4] = 0x7C0000007C00ULL;
    return writeRegisters(packet, r);
}

/* The number of bits for the width or height of a texture. */
static inline u64 sizeBits(u64 size)
{
    u64 bits = 1;
    while ((1ULL << bits) < size)
        ++bits;
    return bits;
}

/* A piece of the picture memory becomes the texture; page is where it begins. */
static inline u64 *usePictureAsTexture(u64 *packet, ThreeRegisters &r, u64 page, u64 width, u64 height)
{
    r.data[1] = REGISTER_TEX0_1;
    u64 value = (page << 5) | (1ULL << 34);
    value |= sizeBits(width) << 26;
    /* matching device: an empty statement that keeps the mask of the first size in front of the second count. */
    asm("" : "=m"(r.data[0]));
    r.data[0] = value | ((width << 8) | (sizeBits(height) << 30));
    r.data[3] = REGISTER_TEX1_1;
    r.data[2] = 0x60;
    r.data[5] = REGISTER_CLAMP_1;
    r.data[4] = (height << 34) | (width << 14) | 0xA;
    return writeRegisters(packet, r);
}

/* A rectangle of one color and depth, 4 pixels larger on each side than the square. */
static inline s64 cornerWithDepth(s32 x, s64 y, u64 depth) { return (y << 16) | x | depth; }
static inline u64 *writeAreaOf(u64 *packet, ScreenVector *square, u64 depth, u64 color)
{
    s64 from = cornerWithDepth(wordX(square[0].quad) - 64, (s64)wordY(square[0].quad) - 64, depth);
    s64 to = cornerWithDepth(wordX(square[1].quad) + 64, (s64)wordY(square[1].quad) + 64, depth);
    return dmaPacket_addSprite(packet, from, to, color);
}

static const u64 NEAREST_DEPTH = -1ULL << 32;

/* A corner in front of everything. */
static inline u64 nearCorner(u64 x, u64 y) { return (y << 16) | x | NEAREST_DEPTH; }
static inline u64 screenCorner(u64 x, s64 y) { return y | x; }
static inline s32 texturePlace(s32 x, s32 y) { return (y << 16) | x; }

/*
 * Draws the lens flare of a light. Nothing is drawn if the light is behind the camera or far outside of the screen.
 *
 * How much of the light can be seen is measured by the graphics chip alone, without the processor:
 *   1. In a square of 16 pixels around the light the alpha of the picture becomes 0. Then a second rectangle is drawn at the
 *      greatest distance there is: only where the stage has drawn nothing its alpha of 0x80 gets into the picture.
 *   2. This square is copied into the other picture buffer and made smaller there in steps, from 16 to 8, 4 and 2 pixels. Each
 *      step mixes four pixels, so in the end the alpha says how much of the square is free.
 *   3. A rectangle over the whole screen, in which every pixel has the alpha of that last point, brings it back into the
 *      picture. The color of the picture does not change in all these steps.
 *   4. The ten sprites are added to the picture, multiplied with this alpha.
 */
void lensFlare_draw(RenderLayer *layer, u128 direction)
{
    RenderCamera *camera = RenderContext_getCamera(layer);
    const Matrix *cameraMatrix = I3dPreparedCamera_getViewToWorld(camera);
    const Matrix *view = I3dPreparedCamera_getWorldToView(camera);
    const Matrix *projection = I3dPreparedCamera_getViewToClip(camera);
    const Matrix *screen = I3dPreparedCamera_getClipToScreen(camera);
    u128 eye = cameraMatrix->row[3].quad;
    Vec toLight = scale(normalized((Vec)direction), 1000.0f);
    toLight = __builtin_mips5900_vadd(15, (Vec)eye, toLight, toLight);
    u128 light = (u128)toLight;
    Matrix edges = camera->edges;
    Matrix viewProjection = *projection * *view;

    /* The distances to the four edges of the view; negative: outside. */
    ScreenVector distances = transformPoint(edges, (Vec)light);
    if (anyBelow(distances, -50.0f))
        return;
    f32 nearestEdge = smallestOf(distances);
    f32 fade = 1.0f;

    Vec divided;                            /* w is not used */
    Vec place = transformPoint(viewProjection, (Vec)light);
    f32 inverseW = __builtin_mips5900_vwaitq(__builtin_mips5900_vdiv(vecUnit, 8, place, 8));
    divided = __builtin_mips5900_vmulf(7, place, inverseW, divided);
    ScreenVector center = transformPoint(*screen, divided);
    ScreenVector square[2];                 /* two corners */
    square[0] = toSixteenths(subtract((Vec)center.quad, screenVec(8.0f, 8.0f)));
    square[1] = toSixteenths(add((Vec)center.quad, screenVec(8.0f, 8.0f)));

    u64 *packet;
    {
        TextureRequest request;
        request.order = 10000.0f;
        request.textures = 0;
        request.count = 0;
        RenderContext_useState(layer, RenderContext_getState(layer, &request));
        packet = (u64 *)RenderContext_beginPacket(layer, 0.0f);
    }
    /* 1. */
    packet = writeRegister(packet, REGISTER_ALPHA_1, BLEND_ONLY_ALPHA_PLAIN);
    packet = writeRegister(packet, REGISTER_TEST_1, TEST_ALWAYS);
    packet = writeAreaOf(packet, square, NEAREST_DEPTH, 0);
    packet = writeRegister(packet, REGISTER_ALPHA_1, BLEND_ONLY_ALPHA_PLAIN);
    packet = writeRegister(packet, REGISTER_TEST_1, TEST_DEPTH);
    packet = writeAreaOf(packet, square, 0, 0x80000000ULL);

    /* 2. */
    ThreeRegisters target, source;
    packet = usePictureAsTexture(drawIntoSquare(packet, target, screen_getDisplayPage() | 0x20000), source, screen_getDrawPage(), 512,
                                 pictureHeight);
    packet = writeRegister(packet, REGISTER_TEXFLUSH, 0);

    /* The part of the square that is on the screen, in pixels of the picture. The rest counts as hidden. */
    ScreenVector visible[2];
    visible[0] = larger((fromSixteenths(square[0]) - screenVector(1792.0f, 2048.0f - pictureHeight * 0.5f))
                        * screenVector(1.0f, 1.0f), screenVector(0.0f, 0.0f));
    visible[1] = larger((fromSixteenths(square[1]) - screenVector(1792.0f, 2048.0f - pictureHeight * 0.5f))
                        * screenVector(1.0f, 1.0f), screenVector(0.0f, 0.0f));
    visible[0] = smaller(visible[0], screenVector(512.0f, pictureHeight));
    visible[1] = smaller(visible[1], screenVector(512.0f, pictureHeight));
    /* 128 for the whole square of 16 x 16. */
    s32 alpha = (s32)((getX(visible[1].quad) - getX(visible[0].quad)) * (getY(visible[1].quad) - getY(visible[0].quad)) * 0.5f);
    visible[0] = toSixteenths(visible[0]);
    visible[1] = toSixteenths(visible[1]);
    s32 from = texturePlace(wordX(visible[0].quad), wordY(visible[0].quad));
    s32 to = texturePlace(wordX(visible[1].quad), wordY(visible[1].quad));
    packet = writeRegister(packet, REGISTER_ALPHA_1, BLEND_ONLY_ALPHA);
    packet = writeRegister(packet, REGISTER_TEST_1, TEST_ALWAYS);
    packet = dmaPacket_addUvSprite(packet, 0x7C007C00, 0x7D007D00, from, to, alpha << 24);
    packet = usePictureAsTexture(packet, source, screen_getDisplayPage(), 128, 128);
    packet = writeRegister(packet, REGISTER_TEXFLUSH, 0);
    packet = dmaPacket_addUvSprite(packet, 0x7C007D00, 0x7C807D80, 0x100010, 0x1100110, 0x80808080);
    packet = writeRegister(packet, REGISTER_TEXFLUSH, 0);
    packet = dmaPacket_addUvSprite(packet, 0x7C007D80, 0x7C407DC0, 0x100110, 0x900190, 0x80808080);
    packet = writeRegister(packet, REGISTER_TEXFLUSH, 0);
    packet = dmaPacket_addUvSprite(packet, 0x7C007E00, 0x7C207E20, 0x100190, 0x5001D0, 0x80808080);
    packet = writeRegister(packet, REGISTER_TEXFLUSH, 0);

    /* 3. */
    packet = screen_addDrawEnvironment(packet);
    packet = writeRegister(packet, REGISTER_ALPHA_1, BLEND_ONLY_ALPHA);
    packet = writeRegister(packet, REGISTER_TEST_1, TEST_ALWAYS);
    packet = dmaPacket_addUvSprite(packet, screenCorner(0x7000, (0x800 - pictureHeight / 2) << 20),
                           screenCorner(0x9000, (0x800 + pictureHeight / 2) << 20), 0x100210, 0x100210, 0x80000000ULL);
    RenderContext_endPacket(layer, (u8 *)packet);

    /* 4. Near the edge of the screen the alpha of the sprites goes down to 0. But they are multiplied with the alpha of the
     * picture and not with their own, so this can probably not be seen. */
    if (nearestEdge < 50.0f)
        fade = (nearestEdge + 50.0f) * 0.01f;
    fade = fade >? 0.0f;
    Vec ahead = transform(*cameraMatrix, (Vec)makeVecHighFirst(0.0f, 0.0f, 10.0f, 1.0f));
    u128 middle = (u128)ahead;
    u32 opacity = (u32)(s32)(fade * 255.0f) << 24;
    /* The pixels are not square: the width of a sprite in pixels for each line of its height, on a screen of 16:9 or 4:3. */
    f32 aspect = 0.6428570747f;
    if (isWideScreen != 1)
        aspect = 0.8571428061f;

    for (s32 i = 0; i < 10; i++) {
        s32 texture = TexDb_find(getTexDb(), &lensFlare_sprites[i].texture);
        TextureRequest request;
        request.order = 10001.0f;
        request.textures = &texture;
        request.count = 1;
        LensFlareSprite *sprite = &lensFlare_sprites[i];
        s32 group = RenderContext_getState(layer, &request);
        RenderContext_useState(layer, group);
        u64 *packet = (u64 *)RenderContext_beginPacket(layer, 0.0f);
        packet = (u64 *)dmaPacket_addTextureSettings((u8 *)packet, GsStateEntry_useTexture(group, 0));

        /* A point on the line from the light to the middle of the screen. */
        Vec spot = transformPoint(viewProjection, add(scale((Vec)light, 1.0f - sprite->position),
                                                      scale((Vec)middle, sprite->position)));
        ScreenVector at;
        f32 wide = aspect * sprite->height * 16.0f;
        f32 tall = sprite->height * 16.0f;
        /* matching device: an empty statement that puts the size in front of the first store to the point. */
        asm("" : "+f"(tall) : "m"(at));
        u32 across = (s32)wide;
        u32 height = (s32)tall;
        u64 width = across;
        at = spot;
        f32 inverseDepth = 1.0f / lane(at, 3);
        spot = multiply(spot, (Vec)makeVecHighFirst(inverseDepth, inverseDepth, inverseDepth, 1.0f));
        at = spot;
        Vec pixel = toSixteenths(transformPoint(*screen, spot));
        u128 onScreen = (u128)pixel;
        u32 y = wordY(onScreen) - height / 2;
        u32 x = wordX(onScreen) - across / 2;

        packet = writeRegister(packet, REGISTER_ALPHA_1, BLEND_ADD_BY_PICTURE_ALPHA);
        packet = writeRegister(packet, REGISTER_TEST_1, TEST_COLOR_ONLY);
        packet = (u64 *)dmaPacket_addTag((u8 *)packet, 8, 0x10, 0, 0, 0x50000008);
        u32 color = sprite->color | opacity;
        u32 size = sprite->textureSize;
        /* A strip of two triangles; for each corner the place in the texture, the color and the place on the screen. */
        Quadword *strip = (Quadword *)packet;
        strip[0].pair[0] = 0xD400000000008001ULL;
        strip[0].pair[1] = 0x5135135135130ULL;
        strip[1].pair[0] = 0x15C;
        strip[1].pair[1] = 0;
        strip[2].pair[0] = color;
        strip[2].pair[1] = nearCorner(x, y);
        strip[3].pair[0] = size << 4;
        strip[3].pair[1] = color;
        strip[4].pair[0] = nearCorner(x + width, y);
        strip[4].pair[1] = size << 20;
        strip[5].pair[0] = color;
        strip[5].pair[1] = nearCorner(x, y + height);
        strip[6].pair[0] = (size << 20) | (size << 4);
        strip[6].pair[1] = color;
        strip[7].pair[0] = nearCorner(x + width, y + height);
        strip[7].pair[1] = 0;
        packet += 16;
        RenderContext_endPacket(layer, (u8 *)packet);
    }
}

/*
 * Draws the mist: as the snow, but without swinging, darker and four times as thin. It does not look at the depth: the stage
 * does not hide it.
 */
void weather_drawMist(RenderLayer *layer, u128 box, s32 count, u128 moved, u128 size, u128 maximum, u128 minimum)
{
    RenderCamera *camera = RenderContext_getCamera(layer);
    const Matrix *view = I3dPreparedCamera_getWorldToView(camera);
    const Matrix *projection = I3dPreparedCamera_getViewToClip(camera);
    const Matrix *screen = I3dPreparedCamera_getClipToScreen(camera);
    Matrix viewProjection = *projection * *view;
    Matrix cameraMatrix = inverse(*view);

    f32 depth = getZ(box);
    Vec center = (Vec)makeVecHighFirst(0.0f, 0.0f, depth * 0.5f, 1.0f);
    center = transform(cameraMatrix, center);
    Vec corner = subtract(center, scale((Vec)box, 0.5f));
    corner = smaller(subtract((Vec)maximum, (Vec)box), corner);
    corner = larger((Vec)minimum, corner);
    u128 origin = (u128)corner;
    Vec inverseBox = (Vec)makeVecHighFirst(1.0f / getX(box), 1.0f / getY(box), 1.0f / depth, 0.0f);
    Vec whole = multiply(withoutFraction(multiply(corner, inverseBox)), (Vec)box);
    Vec one = (Vec)makeVec(1.0f, 1.0f, 1.0f, 0.0f);
    Vec first = add(one, multiply(subtract(whole, corner), inverseBox));
    u128 still = (u128)first;

    TextureRequest request;
    simd::Octaword name = weather_mistTexture;
    TextureNumber texture(name);
    request.order = 100000.0f;
    request.textures = &texture.number;
    request.count = 1;
    s32 group = RenderContext_getState(layer, &request);
    RenderContext_useState(layer, group);
    u8 *packet = RenderContext_beginPacket(layer, 0.0f);
    packet = dmaPacket_addTextureSettings(packet, GsStateEntry_useTexture(group, 0));
    packet = dmaPacket_addGsRegister(packet, REGISTER_ALPHA_1, BLEND_NORMAL);
    packet = dmaPacket_addGsRegister(packet, REGISTER_TEST_1, TEST_ALWAYS);
    packet = dmaPacket_addTag(packet, 0, 0x50, (s32)D_00628260, 0, VIF_FLUSH);
    /* The size belongs to an angle of view of 60 degrees; with a smaller angle the particles are larger. */
    f32 zoom = SceneCamera_getZoom(D_0064943C);
    Vec seenSize = scale((Vec)size, zoom);
    u128 sizeInView = (u128)seenSize;

    for (s32 i = 0; i < WEATHER_PARTS; i++) {
        packet = dmaPacket_addTag(packet, 19, 0x10, 0, 0, VIF_UNPACK_WEATHER);
        f32 start = i * 0.2f;
        /* What the program reads. The places of the particles in the box are random numbers plus the offset, from 0 to 1. */
        packet = append(packet, viewProjection);
        packet = append(packet, *screen);
        packet = append(packet, origin);                                             /* corner of the box; its size */
        packet = append(packet, box);
        packet = append(packet, add(add((Vec)still, (Vec)moved), (Vec)makeVecHighFirst(1.0f, 1.0f, 1.0f, 0.0f)));
        packet = append(packet, count / WEATHER_PARTS);                              /* particles of this part */
        packet = append(packet, makeVecHighFirst(start + 0.123f, start + 0.456f, 0.789f - start, 0.0f)); /* the random start */
        packet = append(packet, makeVecHighFirst(0.0f, 0.0f, 0.0f, 0.0f));           /* the texture from here ... */
        packet = append(packet, makeVecHighFirst(1.0f, 1.0f, 0.0f, 0.0f));           /* ... to here */
        packet = append(packet, sizeInView);
        packet = append(packet, 128, 128, 128, 32);                                  /* red, green, blue, alpha */
        packet = append(packet, 0x502B400000008001ULL, (u64)0x52521);                /* the chip gets sprites */
        packet = appendCodes(packet, VIF_FLUSH, VIF_START | ((u32)D_A18 / 8));
    }
    RenderContext_endPacket(layer, dmaPacket_addVu1Program(packet));
}

/* In the file sprites/lensFlare_initStatics.cpp beside this one. */
extern "C" void lensFlare_initStatics(s32 construct, s32 priority);

/* Called when the program starts, together with the functions of this kind of all other files. */
extern "C" void lensFlare_constructStatics()
{
    lensFlare_initStatics(1, 0xFFFF);
}
