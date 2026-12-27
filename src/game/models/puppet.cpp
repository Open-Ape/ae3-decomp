/*
 * Puppet: a model with a skeleton that stands in a scene and plays motions (puppet.h). In front of it are the full-screen
 * effects of puppet_screen.h, which retail has in the same source file.
 */
#include "game/models/puppet.h"
#include "game/models/puppet_screen.h"
#include "game/models/i3d.h"
#include "game/models/motion_nodes.h"
#include "game/models/animator.h"
#include "game/models/scene.h"
#include "game/entity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Floats Floats;

/* matching device: the constant register of the vector unit, (0, 0, 0, 1) */
register Floats unit asm("vf0");

/* What this file needs of a drawn object of a scene. */
struct Model {
    u8 unknown_00[0x20];
    u64 mask;                   /* 0x20: drawn if the mask of the scene has one of these bits; bit n: EntityKind n */
    u8 unknown_28[8];
    u8 shown;                   /* 0x30: 0 or 1 */
    u8 unknown_31;
    u8 culls;                   /* 0x32: it is left out when the camera does not see it */
    u8 unknown_33[5];
    f32 drawScale;              /* 0x38 */
    u8 unknown_3C[0x14];
    SceneMatrix matrix;         /* 0x50: where it stands */
    u8 unknown_90[0x30];
    simd::Vector bounds;        /* 0xC0: the ball around it: middle, radius in the last lane */
    u8 unknown_D0[0x2C];
    Animator *animator;         /* 0xFC */
};

/* A layer of a puppet. matching device: the place of the layer is added to the address of the puppet, and all fields are read from
 * there. With self->layers[i] the compiler would add the place of the array first. */
struct PuppetAtLayer {
    u8 unknown_00[0xD8];
    PuppetLayer layer;
};
#define LAYER(self, i) (((PuppetAtLayer *)((i) * (s32)sizeof(PuppetLayer) + (s32)(self)))->layer)

struct ModelMarks;              /* points on the skeleton */
struct ModelShapes;             /* bodies for hit tests */
struct ModelCollision;          /* what others bump into */
struct ShapeLibrary;
struct CollisionLibrary;

/* A row of the table ExdbAnimAttribute. */
struct AnimAttribute {
    simd::Octaword motion;      /* 0x00 */
    f32 rate;                   /* 0x20 */
};

extern "C" {
extern f32 game_pictureRate;          /* frames for each second */
extern f32 game_pictureTime;          /* seconds for each frame */
extern const f32 levelDirection_shortest;   /* 1e-10 */
extern u8 preference_photo_mode;           /* the photo mode for the developers is on */

f32 fastSin(f32);
f32 fastCos(f32);
f32 angleOfDirection(u128 direction);          /* the angle of a direction around the y axis */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
simd::Octaword Octaword_fromText(const char *text);
void Matrix_setRows(Matrix *self, u128 x, u128 y, u128 z, u128 w) throw(); /* a matrix from its rows */

/* The model */
s32 Model_setMatrix(Model *self, const void *matrix);                 /* puts it somewhere */
void Model_setLevelRange(Model *self, s32 level, f32 nearest, f32 farthest);
ModelShapes *Model_getShapes(Model *self);
ModelCollision *Model_getCollision(Model *self);
ModelMarks *Model_getMarks(Model *self);
u8 Model_attach(Model *self, const simd::Octaword *other);         /* attaches another model */
u8 Model_detach(Model *self, const simd::Octaword *other);         /* takes it off */
u8 Model_showAttached(Model *self, const simd::Octaword *other, u8 shown);
void Model_setTint(Model *self, simd::Vector color, f32 share);     /* tint */
void Model_enableTint(Model *self, s32);
u8 Model_replaceTexture(Model *self, const simd::Octaword *texture, const simd::Octaword *other);
u8 Model_replaceTextureFrom(Model *self, const simd::Octaword *texture, const simd::Octaword *other, s32 level);
u8 Model_replaceTextureIn(Model *self, const simd::Octaword *texture, const simd::Octaword *other, const simd::Octaword *material, s32);
u8 Model_replaceTextureNumber(Model *self, s32 texture, s32 other);
void Model_restoreTextures(Model *self);
void Model_setFog(Model *self, simd::Vector color, f32 density);   /* fog */
void Model_enableFog(Model *self, s32);
void Model_showShape(Model *self, const simd::Octaword *shape, u8 shown);
s32 Model_createSimulations(Model *self);
void Model_setContext(Model *self, s32 context);
u8 Model_hasContext(Model *self);
s32 Model_getContext(Model *self);
void Model_clearContext(Model *self);

/* Marks and shapes */
s32 LocatorSet_find(ModelMarks *self, const simd::Octaword *mark);    /* the number of a mark, or -1 */
s32 LocatorSet_getMatrix(ModelMarks *self, s32 mark, void *out);           /* its matrix in the world */
s32 LocatorSet_getMatrixByName(ModelMarks *self, const simd::Octaword *mark, void *out);
const Matrix *LocatorSet_getLocal(ModelMarks *self, s32 mark);            /* its matrix in the space of its node */
const Matrix *LocatorSet_getLocalByName(ModelMarks *self, const simd::Octaword *mark);
ShapeLibrary *getShapeFiles();
void ShapeFiles_applyTo(ShapeLibrary *self, const simd::Octaword *set, Model *model);
CollisionLibrary *getCollisionMeshes();
void CollisionMeshes_attachTo(CollisionLibrary *self, const simd::Octaword *set, Model *model);
s32 SensorSet_getCount(ModelShapes *self);
const simd::Octaword *SensorSet_getName(ModelShapes *self, s32 shape);
s32 SensorSet_submit(ModelShapes *self, Entity *owner, s32 mask, s32 first);   /* enters them for the hit tests of this frame */
s32 ModelCollision_submit(ModelCollision *self, Entity *owner);
void addShadow(Floats position, Entity *owner, f32 size, f32 height) asm("shadow_addBelow");      /* a shadow for this frame */

/* The zones of a stage */
void ZoneTracker_setScene(Puppet::Zone *self, Scene *scene);
s32 ZoneTracker_update(Puppet::Zone *self, simd::Vector position);       /* finds the zone; Puppet::zoneState */

/* Motions */
AnimAttribute *ExdbAnimAttribute_findRow(void *table, const simd::Octaword &motion);

/* matching device: the same functions with other forms of their types. A result that is a matrix can be handed on at once, and a
 * placement is taken without the constructor of Matrix. */
Model *createModel(Scene *scene, const simd::Octaword *type, const Matrix &matrix, s32 isBackground) asm("Scene_createModel");
Model *createModelWithFar(Scene *scene, const simd::Octaword *type, const simd::Octaword *farType, const Matrix &matrix,
                          s32 isBackground) asm("Scene_createModelWithFar");
SceneMatrix placementOf(const simd::Vector *position, const simd::Vector *direction, const simd::Vector *up,
                        const simd::Vector *scale, const simd::Vector *offset) asm("makePlacement");
extern const simd::Octaword Puppet_defaultScene, Puppet_defaultSceneFar;   /* "default" */
extern simd::Octaword Puppet_emptyName;  /* never changed; matching device: not const */

/* Functions of this file that only it uses. */
Matrix makePlacement(const simd::Vector *position, const simd::Vector *direction, const simd::Vector *up,
                     const simd::Vector *scale, const simd::Vector *offset);
void levelDirection(simd::Vector *out, const simd::Vector *direction);
s32 clipText_sameLabel(const char *a, const char *b);
char *clipText_copyLabel(char *out, const char *text);
s32 splitWords(char *text, char **words, s32 limit);
void Puppet_updateLayer(Puppet *self, s32 layer);
s32 PuppetLayer_endClip(PuppetLayer *self);
const simd::Octaword *PuppetLayer_getMotion(PuppetLayer *self);
const simd::Octaword *PuppetLayer_getNextMotion(PuppetLayer *self);
const char *PuppetLayer_getOptions(PuppetLayer *self);
const char *PuppetLayer_getNextOptions(PuppetLayer *self);
PuppetGroup::Turns *PuppetGroup_getTurns(Puppet *puppet, s32 interval);
s32 PuppetGroup_takeTurn(PuppetGroup::Turns *self, s32 interval, u8 onlyLook);
PuppetGroup *PuppetGroup_find(Scene *scene);
void PuppetRing_add(PuppetRing *self, Puppet *puppet);
void PuppetRing_remove(PuppetRing *self, Puppet *puppet);
void PuppetGroupRing_add(PuppetGroupRing *self, PuppetGroup *group);
void PuppetGroupRing_remove(PuppetGroupRing *self, PuppetGroup *group);
PuppetGroup *PuppetGroupRing_next(PuppetGroupRing *self, PuppetGroup *group);
void PuppetLink_destruct_group(PuppetLink<PuppetGroup> *self);
void PuppetLink_destruct(PuppetLink<Puppet> *self);
void puppetFile_initStatics(s32 initializes, s32 priority);
extern Matrix Puppet_noMarkPlace;           /* the identity */
}

/* ---------------------------------------- Full-screen effects ---------------------------------------- */

extern "C" const u32 pauseMenu_greyWeights[3];

static inline void fillGreyPalette(u32 *palette)
{
    s32 i = 0;
    for (u32 *color = palette; i < 256; ++i)
        *color++ = i | ((i << 16) | (i << 8)) | 0x80000000;
}

/* A picture without colors: red, green and blue are taken out one after the other, weighted with 38, 75 and 14 of 128 (as bright as
 * the eye sees them) and added up in the page of i3dManager_getTexturePage. The sum stays in the 8-bit texture for pauseMenu_drawGrey. */
extern "C" void pauseMenu_filterPicture(void)
{
    /* matching device: the key begins at a multiple of 16. */
    DrawKey key __attribute__((aligned(16)));
    s32 texture;
    /* matching device: the page keeps 32 bits up to the loop. */
    register s32 page asm("s5") = i3dManager_getTexturePage();
    asm("" : "+r"(page));
    RenderContext *context = renderContexts[11];
    u32 *palette = (u32 *)drawPacket_allocateData(256 * sizeof(u32));
    fillGreyPalette(palette);

    s32 channel = 0;
    GsState_construct(&key);
    texture = TexDb_findText(getTexDb(), "freeAll");
    key.sort = 100000.0f;
    key.textures = &texture;
    key.textureCount = 1;
    RenderContext_useState(context, RenderContext_getState(context, &key));
    u64 *packet = packet_addPalette(RenderContext_beginPacket(context, 0.0f), palette);
    /* matching device: the packet stays in s1 while the page is widened. */
    asm("" : "+r"(packet));
    for (; channel < 3; ++channel) {
        u64 screen = screen_getDrawPage();
        packet = packet_copyChannel(packet, channel, screen, screen_getDisplayPage());
        /* The first one replaces what is there, the others are added. */
        packet = packet_drawIndexed(packet, (u32)page, TEST_COLOR_ALWAYS, channel == 0 ? 0x28 : 0x8000000068ULL,
                                    (s32)pauseMenu_greyWeights[channel], 0);
    }
    packet = packet_copyChannel(packet, 0, (u32)page, screen_getDisplayPage());
    RenderContext_endPacket(context, packet);
}

extern "C" void softenScreen(s32 unused)
{
    if (screen_isPictureDropped() == 0)
        softenScreen_draw(unused);
}

extern "C" void pauseMenu_drawGrey(s32 frames)
{
    if (screen_isPictureDropped())
        return;
    /* matching device: the two registers. */
    register s32 grown asm("t7") = frames * 8;
    register s32 share asm("a2") = 128;
    if ((u32)grown <= 128)
        share = grown;
    drawIndexedPicture(renderContexts[11], TEST_COLOR_ALWAYS, ((u64)share << 32) | BLEND_MIX_FIXED, (s32)0x80704040, 0);
    softenScreen_draw(frames);
}

/* Registers in one block. */
static inline u64 *addRegisters(u64 *packet, const GsWrite *writes, s32 count)
{
    packet = dmaPacket_addDirect(packet, (u16)(count + 1), 0x10, 0);
    packet[0] = (1ULL << 60) | 0x8000 | count;
    packet[1] = 0xE;
    packet += 2;
    memcpy(packet, writes, count * sizeof(GsWrite));
    packet += count * 2;
    return packet;
}

/* The power of two that is not smaller than the size. */
static inline u64 sizeBits(u64 size)
{
    u64 bits = 1;
    while ((1ULL << (s32)bits) < size)
        ++bits;
    return bits;
}

static inline u64 scissor(u64 right, u64 bottom) { return (right << 16) | (bottom << 48); }
static inline u64 origin(u64 x, u64 y) { return (y << 32) | x; }
static inline u64 corner(u64 x, u64 y, u64 depth) { return (y << 20) | x | (depth << 32); }

/* From here on drawing goes into this picture. */
static inline u64 *setTarget(u64 *packet, GsWrite *writes, u64 frame, u64 area, u64 middle)
{
    writes[0].set(GS_FRAME_1, frame);
    writes[1].set(GS_SCISSOR_1, area);
    writes[2].set(GS_XYOFFSET_1, middle);
    return addRegisters(packet, writes, 3);
}

/* From here on this picture is the texture. */
static inline u64 *setSource(u64 *packet, GsWrite *writes, u64 page, u64 width, u64 height)
{
    writes[0].address = GS_TEX0_1;
    u64 texture = (page << 5) | (1ULL << 34);
    u64 sized = texture | (sizeBits(width) << 26);
    writes[0].value = sized | ((width / 64) << 14 | (sizeBits(height) << 30));
    writes[1].set(GS_TEX1_1, 0x60);
    writes[2].set(GS_CLAMP_1, (height << 34) | (width << 14) | 0xA);
    return addRegisters(packet, writes, 3);
}

static inline u64 *beginAt(RenderContext *context, f32 sort)
{
    DrawKey key;
    GsState_construct(&key);
    key.textureCount = 0;
    key.sort = sort;
    RenderContext_useState(context, RenderContext_getState(context, &key));
    return RenderContext_beginPacket(context, 0);
}

/* First the alpha of the picture is set: 128 where it is far away, otherwise 0. Then the picture shrinks to 256 x 256 and,
 * in 16 strips with shifted ends, to 128 x 128. That is drawn back over the screen, as strong as the alpha says. */
extern "C" void drawShimmer(u32 rows, s32 on)
{
    u64 height = pictureHeight;
    u64 half = height >> 1;
    u64 large = screen_getDepthPage();
    u64 screen = screen_getDrawPage();
    u64 small = large + 0x20;
    RenderContext *context = renderContexts[11];

    u64 *packet = beginAt(context, 19999.0f);
    packet = dmaPacket_addGsRegister(packet, GS_TEST_1, TEST_COLOR_ALWAYS);
    packet = dmaPacket_addGsRegister(packet, GS_ALPHA_1, 0x68);
    u64 first = ((0x800 - half) << 20) | 0x7000;
    u64 last = ((0x800 + half) << 20) | 0x9000;
    packet = dmaPacket_addSprite(packet, first, last, 0);
    packet = dmaPacket_addGsRegister(packet, GS_TEST_1, 0x71001);
    packet = dmaPacket_addGsRegister(packet, GS_ALPHA_1, 0x68);
    if (on > 0)
        packet = dmaPacket_addSprite(packet, first | (0x2000ULL << 32), last | (0x2000ULL << 32), 0x80000000);
    RenderContext_endPacket(context, packet);

    GsWrite target[3] __attribute__((aligned(16)));
    GsWrite source[3] __attribute__((aligned(16)));
    packet = beginAt(context, 20001.0f);
    packet = setTarget(packet, target, large | 0x40000, scissor(255, 255), origin(0x7800, 0x7800));
    packet = setSource(packet, source, screen, 512, height);
    packet = dmaPacket_addGsRegister(packet, GS_TEST_1, TEST_COLOR_ALWAYS);
    packet = dmaPacket_addGsRegister(packet, GS_ALPHA_1, 0x28);
    packet = dmaPacket_addUvSprite(packet, (0x7800 << 16) | 0x7800, (0x8800 << 16) | 0x8800, 0x10, ((height * 16 + 16) << 16) | 0x2010,
                           0x80808080);

    packet = setTarget(packet, target, small | 0x20000, scissor(127, 127), origin(0x7C00, 0x7C00));
    packet = setSource(packet, source, large, 256, 256);
    for (s32 y = 0; y < 128; y += 8) {
        s32 next = y + 8;
        u64 top = ((u64)y + 0x7C0) << 20;
        u64 bottom = ((u64)next + 0x7C0) << 20;
        u64 v = y * 32;
        const u64(*shift)[2] = (const u64(*)[2])(y / 8 * 16 + rows);
        packet = fullScreenPass_addQuad(packet, top | 0x7C00, top | 0x8400, bottom | 0x7C00, bottom | 0x8400,
                                        shift[0][0] + ((v + 16) << 16 | 0x10), shift[0][1] + ((v + 16) << 16 | 0x1010),
                                        shift[1][0] + ((v + 272) << 16 | 0x10), shift[1][1] + ((v + 272) << 16 | 0x1010),
                                        0x80808080);
    }

    packet = setTarget(packet, target, screen | 0x80000, scissor(511, height - 1), origin(0x7000, (0x800 - (height >> 1)) << 4));
    packet = setSource(packet, source, small, 128, 128);
    packet = dmaPacket_addGsRegister(packet, GS_ALPHA_1, BLEND_MIX_ALPHA);
    packet = dmaPacket_addUvSprite(packet, corner(0x7000, 0x800 - (height >> 1), 0), corner(0x9000, 0x800 + (height >> 1), 0), 0x80008,
                           0x8080808, 0x80808080);
    RenderContext_endPacket(context, packet);
}

/* A point in the space of the matrix. */
static inline Floats transform(const simd::Vector *rows, Floats point)
{
    Floats sum = __builtin_mips5900_vmulbc(15, rows[0], point, 1, point);
    sum = __builtin_mips5900_vmaddbc(15, sum, rows[1], point, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, rows[2], point, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, rows[3], point, 8, sum);
}

/* A lane of a vector: 0 to 3 for x, y, z, w. */
struct Lane {
    const simd::Vector *vector;
    s32 index;

    Lane(const simd::Vector *vector, s32 index) : vector(vector), index(index) {}
    operator f32() const
    {
        u128 shifted;
        /* matching device: the game's way to read a lane whose number may be a variable: shifts it into the lowest word. The
         * empty instructions belong to it. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector->quad));
        f32 value;
        asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
        return value;
    }
} __attribute__((aligned(16)));

/* The eight entries of the packet are written as pairs of 64 bits.
 * matching device: volatile keeps their order. */
#define PAIR(high, low) __extension__ ({ \
    s128 pair_; \
    asm volatile("pcpyld %0,%1,%2" : "=r"(pair_) : "r"((u64)(high)), "r"((u64)(low))); \
    pair_; \
})

/* The four corners of a vector in 1/16 points. */
static inline Floats toFixed(Floats v) { return (Floats)__builtin_mips5900_vftoi4(15, v, v); }

static inline s32 lowWord(s128 v)
{
    s32 word;
    /* matching device: reads the lowest word with an instruction of its own. */
    asm("sll %0,%1,0" : "=r"(word) : "r"(v));
    return word;
}

/* x and y of a point in 1/16 points, packed into one word. */
static inline s32 packPosition(Floats v)
{
    s128 words = (s128)v;
    s32 x = lowWord(words), y = lowWord(m2c_ee_prot3w(words));
    return (y << 16) | x;
}

static inline Floats makeFloats(f32 x, f32 y, f32 z, f32 w) { return (Floats)m2c_ee_vec4_bits(x, y, z, w); }

/* matching device: the head of a block with a last argument of 32 bits, which changes the order in which the arguments are loaded. */
typedef u64 *(*AddBlock)(u64 *packet, s32 quadwords, s32 id, s64 address, u32 first, s32 second);
#define ADD_BLOCK ((AddBlock)dmaPacket_addTag)

/* A position at the front of everything. */
#define IN_FRONT(xy) (0xFFFF000000000000ULL | (xy))

/* matching device: the statements without instructions keep the registers t5 for the address of the sort value and a0 for the
 * context. */
static inline void beginOverlay(RenderContext *context, DrawKey &key, f32 sort)
{
    register s32 t6 asm("t6"), t7 asm("t7");
    asm("" : "=r"(t6), "=r"(t7));
    asm("" : "+f"(sort) : "r"(t6), "r"(t7) : "v0");
    register RenderContext *target asm("a0") = context;
    asm("" : "+f"(sort) : "r"(target));
    key.sort = sort;
    key.textures = 0;
    key.textureCount = 0;
    RenderContext_useState(context, RenderContext_getState(target, &key));
}

extern "C" void overlay_drawPicture(RenderContext *context, const Matrix *matrix, u64 color)
{
    DrawKey key;
    GsState_construct(&key);
    s32 texture = TexDb_findText(getTexDb(), ".disp");
    beginOverlay(context, key, 100000.0f);

    /* matching device: the packet stays in s8. */
    register s128 *packet asm("$30") = (s128 *)RenderContext_beginPacket(context, 0.0f);
    s128 *next = (s128 *)TexDb_writeScreenTexture(getTexDb(), (u64 *)packet, texture);

    /* The share of the picture: (255 - alpha) / 2 */
    s64 blend = 255;
    blend -= color >> 24;
    blend <<= 31;
    blend >>= 32;
    blend <<= 32;
    blend |= BLEND_MIX_FIXED;
    next = (s128 *)dmaPacket_addGsRegister((u64 *)next, GS_ALPHA_1, blend);
#ifdef VERSION_SCPS_15096
    packet = (s128 *)dmaPacket_addGsRegister((u64 *)next, GS_TEST_1, TEST_COLOR_ALWAYS);
#else
    next = (s128 *)dmaPacket_addGsRegister((u64 *)next, GS_TEST_1, TEST_COLOR_ALWAYS);
#endif

    Floats topLeft = transform(matrix->row, makeFloats(-1, -1, 0, 1));
    Floats topRight = transform(matrix->row, makeFloats(1, -1, 0, 1));
    Floats bottomLeft = transform(matrix->row, makeFloats(-1, 1, 0, 1));
    Floats bottomRight = transform(matrix->row, makeFloats(1, 1, 0, 1));

#ifdef VERSION_SCPS_15096
    Floats size = makeFloats(256, pictureHeight * 0.5f, 0, 1);
#else
    /* matching device: the height stays in s4, where the place in the texture is made of it. */
    register s32 height asm("s4") = pictureHeight;
    Floats size = makeFloats(256, height * 0.5f, 0, 1);
#endif
    Floats middle = makeFloats(2048, 2048, 0, 0);
    Floats topLeft1 = __builtin_mips5900_vmul(15, topLeft, size, topLeft);
    Floats topRight1 = __builtin_mips5900_vmul(15, topRight, size, topRight);
    Floats bottomLeft1 = __builtin_mips5900_vmul(15, bottomLeft, size, bottomLeft);
    Floats bottomRight1 = __builtin_mips5900_vmul(15, bottomRight, size, bottomRight);
    Floats topLeft2 = __builtin_mips5900_vadd(15, topLeft1, middle, topLeft1);
    Floats topRight2 = __builtin_mips5900_vadd(15, topRight1, middle, topRight1);
    Floats bottomLeft2 = __builtin_mips5900_vadd(15, bottomLeft1, middle, bottomLeft1);
    Floats bottomRight2 = __builtin_mips5900_vadd(15, bottomRight1, middle, bottomRight1);
    Floats topLeft3 = toFixed(topLeft2), topRight3 = toFixed(topRight2);
    Floats bottomLeft3 = toFixed(bottomLeft2), bottomRight3 = toFixed(bottomRight2);
    s32 topLeftPosition = packPosition(topLeft3);
    s32 topRightPosition = packPosition(topRight3);
    s32 bottomLeftPosition = packPosition(bottomLeft3);
    s32 bottomRightPosition = packPosition(bottomRight3);

#ifdef VERSION_SCPS_15096
    const u64 uvTopLeft = 8;
    const u64 uvTopRight = 0x2008;

    next = (s128 *)ADD_BLOCK((u64 *)packet, 8, 0x10, 0, 0, 0x50000008);
#else
    s64 v = (s64)height << 4;
    v += 8;
    v <<= 16;
    u64 uvBottomLeft = v | 8;
    /* matching device: this one stays in s6. */
    register u64 uvBottomRight asm("s6") = v | 0x2008;

    next = (s128 *)ADD_BLOCK((u64 *)next, 8, 0x10, 0, 0, 0x50000008);
#endif
    u64 xy0 = topLeftPosition, xy1 = topRightPosition, xy2 = bottomLeftPosition, xy3 = bottomRightPosition;
    next[0] = PAIR(0x5135135135130ULL, (53ULL << 58) | 0x8001);
#ifdef VERSION_SCPS_15096
    /* The texture has 448 lines, also with another height of the picture. */
    next[1] = PAIR(uvTopLeft, 0x15C);
    next[2] = PAIR(IN_FRONT(xy0), color);
    next[3] = PAIR(color, uvTopRight);
    /* matching device: the place in the texture stays apart from the packed pair. */
    register u64 uvBottomLeft asm("t5") = 0x1C080008;
    s128 pair;
    asm volatile("pcpyld %0,%1,%2" : "=&r"(pair) : "r"(uvBottomLeft), "r"(IN_FRONT(xy1)));
    next[4] = pair;
    next[5] = PAIR(IN_FRONT(xy2), color);
    next[6] = PAIR(color, 0x1C082008);
#else
    u64 uv = 8;
    next[1] = PAIR(uv, 0x15C);
    next[2] = PAIR(IN_FRONT(xy0), color);
    uv = 0x2008;
    next[3] = PAIR(color, uv);
    next[4] = PAIR(uvBottomLeft, IN_FRONT(xy1));
    next[5] = PAIR(IN_FRONT(xy2), color);
    next[6] = PAIR(color, uvBottomRight);
#endif
    next[7] = PAIR(0, IN_FRONT(xy3));
    packet = next + 8;
    RenderContext_endPacket(context, (u64 *)packet);
}

/* The value without its sign. */
static inline f32 absolute(f32 x) { return __builtin_fabsf(x); }

/* Four copies of the picture, each less sharp than the one before. Copy i is drawn at its own distance, from the near end of the
 * range to the far one, and only the points behind it take it. */
extern "C" void overlay_blurFar(RenderContext *context, const Matrix *range, u64 color)
{
    DrawKey key;
    simd::Vector product[4];

    color >>= 24;
    GsState_construct(&key);
    s32 texture = TexDb_findText(getTexDb(), "freeAll");
    s32 page = i3dManager_getTexturePage();
    SceneCamera *camera = D_0064943C[1];
    key.sort = 100000.0f;
    key.textures = &texture;
    key.textureCount = 1;
    RenderContext_setCamera(context, camera);
    RenderContext_useState(context, RenderContext_getState(context, &key));
    u64 *packet = RenderContext_beginPacket(context, 0);
    const Matrix *second = I3dPreparedCamera_getViewToClip(camera);
    const Matrix *first = I3dPreparedCamera_getClipToScreen(camera);
    Matrix_construct(product);
    Matrix_multiply((Matrix *)product, first, second);

    s32 opacity = (s32)((255 - color) >> 1);
    Lane middleLane(&range->row[3], 2);
    f32 middle = middleLane;
    Lane extentLane(&range->row[2], 2);
    f32 extent = extentLane;
    middle = absolute(middle);
    extent = absolute(extent);
    /* matching device: both are ready before the first call. */
    asm("" : "=m"(key.textureCount) : "f"(middle), "f"(extent));

    packet = gsPacket_addSpriteSettings(packet);
    packet = gsPacket_addSpriteSettings(packet);
    packet = gsPacket_addSpriteSettings(packet);
    for (s32 i = 0; i < 4; i++)
        packet = gsPacket_addShrinkStep(packet, (u32)page, TEST_COLOR_ALWAYS, i);
    for (s32 i = 0; i < 4; i++) {
        f32 distance = (middle - extent * 0.5f) + (extent * i) * 0.3333333f;
        if (distance < 0)
            continue;
        simd::Vector position;
        Floats seen = transform(product, makeFloats(0, 0, distance, 1));
        position.quad = (u128)seen;
        Lane z(&position, 2), w(&position, 3);
        s32 depth = (s32)(z / w * 16.0f);
        /* matching device: the depth is widened in t7 and gets its sign in t1. */
        register s64 wide asm("t7");
        asm("" : "=r"(wide) : "0"(depth));
        register s64 high asm("t1");
        asm("dsll32 %0,%1,0" : "=r"(high) : "r"(wide));
        packet = gsPacket_addEnlargeStep(packet, (u32)page, TEST_COLOR_IN_FRONT, i, opacity, high >> 32,
                               ((u64)opacity << 32) | BLEND_MIX_FIXED);
    }
    RenderContext_endPacket(context, packet);
}

extern "C" void overlay_drawColor(RenderContext *context, const Matrix *matrix, u64 color)
{
    u8 covers = 0;
    if (Lane(&matrix->row[2], 2) >= 0.99f)
        covers = 1;

    u64 *packet = (u64 *)RenderContext_beginLastPacket(context);
    s64 height = pictureHeight;
    u64 blend = 1;
    if (!covers) {
        color = (color & 0xFF000000ULL) | (0xFFFFFF - (color & 0xFFFFFF));
        blend = 0x81;
    }
    packet = dmaPacket_addGsRegister(packet, GS_ALPHA_1, blend);
    packet = dmaPacket_addGsRegister(packet, GS_TEST_1, TEST_COLOR_ALWAYS);
    packet = dmaPacket_addTag(packet, 3, 0x10, 0, 0, 0x50000003);
    packet[3] = color;
    u64 half = (u64)height >> 1;
    packet[0] = (0x11ULL << 58) | 0x8001;
    packet[1] = 0x5510;
    packet[4] = ((0x800 - half) << 20) | 0x7000;
    packet[5] = ((0x800 + half) << 20) | 0x9000;
    packet[2] = 0x46;
    /* matching device: the end is copied into the register of the argument. */
    register u64 *end asm("a1");
    packet += 6;
    asm("move %0,%1" : "=r"(end) : "r"(packet));
    RenderContext_endLastPacket(context, end);
}

/* The chip reads a picture of 32 bits for each point as one of 4 bits with other sizes; in that view each channel is a column that
 * can be copied alone. Works on strips of 32 lines. */
extern "C" u64 *packet_copyChannel(u64 *packet, s32 channel, u64 from, u64 to)
{
    int strip;
    u64 column;
    from <<= 5;
    to <<= 5;
    if (channel == 1)
        column = 8;
    else if (channel == 2)
        column = 16;
    else
        column = 0;
    for (strip = 0; strip < pictureHeight / 32; strip++) {
        /* matching device: the address is read again in each strip. */
        const u64 *source = &from;
        u64 step = strip << 8;
        packet = dmaPacket_addTag(packet, 12, 0x10, 0, 0x13000000, 0x5000000C);
        packet[0] = (1ULL << 60) | 0x800b;
        packet[1] = 0xe;
        packet[2] = ((to + step) << 32) | (*source + step) | 0x1402000014020000ULL;
        packet[3] = GS_BITBLTBUF;
        packet[4] = column | (0x3000003ULL << 35);
        packet[5] = GS_TRXPOS;
        packet[6] = (1ULL << 42) | 8;
        packet[7] = GS_TRXREG;
        packet[8] = 2;
        packet[9] = GS_TRXDIR;
        packet[10] = (column + 32) | (0x3000007ULL << 35);
        packet[11] = GS_TRXPOS;
        packet[12] = 2;
        packet[13] = GS_TRXDIR;
        packet[14] = (column + 64) | (0x300000bULL << 35);
        packet[15] = GS_TRXPOS;
        packet[16] = 2;
        packet[17] = GS_TRXDIR;
        packet[18] = (column + 96) | (0x300000fULL << 35);
        packet[19] = GS_TRXPOS;
        packet[20] = 2;
        packet[21] = GS_TRXDIR;
        packet[22] = 0;
        packet[23] = GS_TEXFLUSH;
        packet += 24;
    }
    return packet;
}

/* Nothing calls it. */
extern "C" void copyChannel(RenderContext *context, s32 channel, u64 from, u64 to)
{
    DrawKey key;
    GsState_construct(&key);
    key.sort = 100000.0f;
    RenderContext_useState(context, RenderContext_getState(context, &key));
    RenderContext_endPacket(context, packet_copyChannel(RenderContext_beginPacket(context, 0.0f), channel, from, to));
}

/* Uses the green channel as brightness. The palette is black up to 176 and grows then to 64; so only bright parts are drawn
 * over the screen, and five blurred copies of them after that. */
extern "C" void drawGlow(RenderContext *context)
{
    DrawKey key;
    GsState_construct(&key);
    s32 page = i3dManager_getTexturePage();
    key.sort = 100000.0f;
    RenderContext_useState(context, RenderContext_getState(context, &key));
    u32 *palette = (u32 *)drawPacket_allocateData(256 * sizeof(u32));

    {
        s32 threshold = 176;
        s32 i = 0;
        u32 *color = palette;
        u32 above = -16U * threshold;
        for (; i < 256; ++i, ++color, above += 16) {
            if (i > threshold) {
                u32 level = above;
                if (level > 64)
                    level = 64;
                *color = level | (level << 8) | (level << 16) | (level << 24);
            } else {
                *color = 0;
            }
        }
    }

    u64 *packet = RenderContext_beginPacket(context, 0.0f);
    u64 screen = screen_getDrawPage();
    packet = packet_copyChannel(packet, 1, screen, screen_getDisplayPage());
    packet = packet_drawIndexed(packet, screen_getDrawPage(), TEST_COLOR_ALWAYS, 100, 0x80808080ULL, palette);
    packet = gsPacket_addSpriteSettings(packet);
    /* matching device: the number of the step stays in s2. */
    register s32 step asm("s2");
    for (step = 0; step < 5; ++step) {
        packet = gsPacket_addShrinkStep(packet, (u32)page, TEST_COLOR_ALWAYS, step);
        packet = gsPacket_addEnlargeStep(packet, (u32)page, TEST_ALWAYS, step, 8, 0, BLEND_ADD_ALPHA);
    }
    RenderContext_endPacket(context, packet);
}

/* The palette goes into the page of i3dManager_getTexturePage. */
extern "C" u64 *packet_addPalette(u64 *packet, u32 *palette)
{
    /* matching device: the address stays in one saved register for both shifts. */
    register s32 address asm("s1");
    s64 paletteField;

    address = i3dManager_getTexturePage();
    address <<= 5;
    paletteField = (s64)address << 37;
    packet = drawPacket_addImage(packet, 0, 16, 16, address, (u8 *)palette);
    packet = dmaPacket_addTag(packet, 3, 16, 0, 0x13000000, 0x50000003);
    packet[0] = 0x1000000000008002;
    packet[1] = 0xE;
    packet[2] = 0;
    packet[3] = GS_TEXFLUSH;
    /* 512 x 512 points of 8 bits, the palette with 32 */
    packet[4] = ((u64)screen_getDisplayPage() << 5) | paletteField | 0x2000000665B20000ULL;
    packet[5] = GS_TEX0_1;
    packet += 6;
    return packet;
}

/* matching device: written as a member of a union, a word could be any type, so the height is read after the words before it. */
union PacketWord {
    u64 value;
    s32 halves[2];
};
#define WORD(packet, i) (((PacketWord *)(packet))[i].value)

extern "C" u64 *packet_drawIndexed(u64 *packet, u64 to, u64 test, u64 blend, u64 color, u32 *palette)
{
    GsWrite target[3] __attribute__((aligned(16)));

    if (palette)
        packet = packet_addPalette(packet, palette);
    u64 lines = pictureHeight;
    target[0].value = to | 0x80000;
    target[0].address = GS_FRAME_2;
    target[1].value = ((lines - 1) << 48) | 0x1FF0000;
    target[1].address = GS_SCISSOR_2;
    target[2].value = ((0x800 - (lines >> 1)) << 36) | 0x7000;
    target[2].address = GS_XYOFFSET_2;
    {
        u64 *out = dmaPacket_addDirect(packet, 4, 0x10, 0);
        s32 size = sizeof(target);  /* matching device: a variable, so that the copy is a call. */

        out[0] = (1ULL << 60) | 0x8003;
        out[1] = 0xE;
        out += 2;
        packet = out + 6;
        memcpy(out, target, size);
    }
    packet = dmaPacket_addTag(packet, 0xD, 0x10, 0, 0x13000000, 0x5000000D);
    WORD(packet, 0) = (1ULL << 60) | 0x800C;
    WORD(packet, 1) = 0xE;
    WORD(packet, 2) = 0;
    WORD(packet, 3) = GS_TEXFLUSH;
    {
        u64 texture = (u64)screen_getDisplayPage() << 5;
#ifdef VERSION_SCPS_15096
        const s32 height = 448;
        u64 top = (0x800 - height / 2) * 16;
        u64 bottom = (0x800 + height / 2) * 16;
#else
        s32 height = pictureHeight;
        /* matching device: the two registers keep each widening apart from the shift that follows it. */
        register u64 top asm("t5") = (0x800 - height / 2) * 16;
        s32 lastLine = 0x800 + height / 2;
        register u64 bottom asm("t6") = lastLine * 16;
#endif

        WORD(packet, 4) = texture | (0x332D9ULL << 17);
        WORD(packet, 5) = GS_TEX0_2;
        WORD(packet, 6) = 0x60;
        WORD(packet, 7) = GS_TEX1_2;
        WORD(packet, 8) = 5;
        WORD(packet, 9) = GS_CLAMP_2;
        WORD(packet, 10) = test;
        WORD(packet, 11) = GS_TEST_2;
        WORD(packet, 12) = blend;
        WORD(packet, 13) = GS_ALPHA_2;
        WORD(packet, 14) = 0x356;
        WORD(packet, 15) = GS_PRIM;
        WORD(packet, 16) = color;
        WORD(packet, 17) = GS_RGBAQ;
        WORD(packet, 18) = 0x80008;
        WORD(packet, 19) = GS_UV;
        WORD(packet, 20) = 0x7000 | (top << 16);
        WORD(packet, 21) = GS_XYZ3;
        WORD(packet, 22) = ((u64)(height * 16 + 8) << 16) | 0x2008;
        WORD(packet, 23) = GS_UV;
        WORD(packet, 24) = 0x9000 | (bottom << 16);
        WORD(packet, 25) = GS_XYZ2;
    }
    packet += 26;
    return packet;
}

extern "C" void drawIndexedPicture(RenderContext *context, s32 test, u64 blend, u64 color, u32 *palette)
{
    /* matching device: the key begins at a multiple of 16. */
    DrawKey key __attribute__((aligned(16)));
    s32 texture;

    GsState_construct(&key);
    texture = TexDb_findText(getTexDb(), "freeAll");
    key.sort = 100000.0f;
    key.textures = &texture;
    key.textureCount = 1;
    RenderContext_useState(context, RenderContext_getState(context, &key));
    if (palette == 0) {
        u32 *grey = (u32 *)drawPacket_allocateData(256 * sizeof(u32));
        fillGreyPalette(grey);
        palette = grey;
    }
    u64 *packet = RenderContext_beginPacket(context, 0.0f);
    RenderContext_endPacket(context, packet_drawIndexed(packet, screen_getDrawPage(), test, blend, color, palette));
}

extern "C" void drawZoomedPicture(RenderContext *context, s32 amount, u32 color, f32 scale)
{
    if (screen_isPictureDropped())
        return;
    DrawKey key;
    GsState_construct(&key);
    key.sort = 100000.0f;
    RenderContext_useState(context, RenderContext_getState(context, &key));
    u64 *packet = RenderContext_beginPacket(context, 0.0f);
    u64 height = pictureHeight / 2;
    u64 half;
    /* matching device: the height is used once before it becomes a number of 32 bits. */
    asm("" : "=r"(half) : "0"(height));
    /* The part of the picture that is seen, from its middle. */
    u64 seenWidth = (u32)(s32)(256.0f / scale);
    u64 seenHeight = (u32)(s32)((f32)(s32)height / scale);
    packet = dmaPacket_addTag(packet, 13, 0x10, 0, 0x13000000, 0x5000000D);

    packet[0] = (1ULL << 60) | 0x800C;
    packet[1] = 0xE;
    packet[2] = 0;
    packet[3] = GS_TEXFLUSH;
    packet[4] = ((u64)screen_getDisplayPage() << 5) | (0x33201ULL << 17);
    packet[5] = GS_TEX0_1;
    packet[6] = 0x60;
    packet[7] = GS_TEX1_1;
    packet[8] = 5;
    packet[9] = GS_CLAMP_1;
    packet[10] = TEST_COLOR_ALWAYS;
    packet[11] = GS_TEST_1;
    packet[12] = ((u64)amount << 32) | BLEND_MIX_FIXED;
    packet[13] = GS_ALPHA_1;
    packet[14] = 0x156;
    packet[15] = GS_PRIM;
    packet[16] = (u32)color;
    packet[17] = GS_RGBAQ;
    packet[18] = ((256 - seenWidth) * 16 + 8) | (((half - seenHeight) * 16 + 8) << 16);
    packet[19] = GS_UV;
    packet[20] = 0x7000 | ((0x800 - half) << 20);
    packet[21] = GS_XYZ3;
    packet[22] = ((256 + seenWidth) * 16 + 8) | (((half + seenHeight) * 16 + 8) << 16);
    packet[23] = GS_UV;
    packet[24] = 0x9000 | ((0x800 + half) << 20);
    packet[25] = GS_XYZ2;

    packet += 26;
    RenderContext_endPacket(context, packet);
}

/* ---------------------------------------- Directions and places ---------------------------------------- */

/* A vector with another y, z or w. matching device: the new word is packed beside the one that stays. */
#define PACK_WORDS(high, low) __extension__ ({ s128 words_; asm("pextlw %0,%1,%2" : "=r"(words_) : "r"(high), "r"(low)); words_; })
static inline s128 withY(s128 v, f32 y) { return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), PACK_WORDS(y, v)); }
static inline s128 withZ(s128 v, f32 z) { return m2c_ee_pcpyld(m2c_ee_prot3w(PACK_WORDS(z, m2c_ee_pcpyud(v, v))), v); }
static inline s128 withW(s128 v, f32 w)
{
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v));
    return m2c_ee_pcpyld(zw, v);
}

static inline s128 cross(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Floats)a, (Floats)b), (Floats)b, (Floats)a);
}

/* matching device: as a function, so that the value stays in a register. */
static inline Floats asFloats(u128 v) { return (Floats)v; }

/* Four floats as a vector, x and y packed first. */
static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* The vector with the length 1. */
static inline Floats normalized(Floats v)
{
    Floats d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inverse, v);
    return v;
}

typedef m2c_ee_v2di Pairs;
typedef m2c_ee_v4si Words;

/* matching device: three classes for the same matrix. Retail copies the rows of each kind in another way: as whole registers, as
 * pairs of 64 bits, as floats. */
struct RowsMatrix {
    s128 row[4];
    RowsMatrix() { Matrix_construct(this); }
    RowsMatrix(s128 x, s128 y, s128 z, s128 w) { Matrix_setRows((Matrix *)this, x, y, z, w); }
};

struct MoveMatrix {
    Pairs x, y, z;
    Floats w;
    MoveMatrix() { Matrix_construct(this); }
    MoveMatrix(const MoveMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct ScaleMatrix {
    s128 row[4];
    ScaleMatrix() { Matrix_construct(this); }
    ScaleMatrix(const ScaleMatrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
};

template <class A, class B>
static inline RowsMatrix operator*(const A &a, const B &b)
{
    RowsMatrix product;
    Matrix_multiply((Matrix *)&product, (const Matrix *)&a, (const Matrix *)&b);
    return product;
}

static inline Matrix multiply(const RowsMatrix &a, const MoveMatrix &b)
{
    Matrix product;
    Matrix_multiply(&product, (const Matrix *)&a, (const Matrix *)&b);
    return product;
}

/* The matrix that only moves. */
static inline MoveMatrix moving(s128 to)
{
    MoveMatrix m;
    Floats w;       /* the two moves write all four lanes */
    w = __builtin_mips5900_vmove(7, (Floats)to, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pairs zero = (Pairs)(s128)0;
    Pairs lastRow = __builtin_mips5900_pcpyud(zero, (Pairs)__builtin_mips5900_prot3w((Words)unit));
    Pairs y = __builtin_mips5900_pcpyud(lastRow, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (Pairs)x;
    m.y = (Pairs)y;
    m.z = (Pairs)z;
    return MoveMatrix(m);
}

/* The matrix that only scales. */
static inline ScaleMatrix scaling(s128 scale)
{
    ScaleMatrix m;
    Floats s = (Floats)scale;
    m.row[0] = (s128)__builtin_mips5900_vsub(14, s, s, s);
    m.row[1] = (s128)__builtin_mips5900_vsub(13, s, s, s);
    m.row[2] = (s128)__builtin_mips5900_vsub(11, s, s, s);
    m.row[3] = (s128)unit;
    return ScaleMatrix(m);
}

/* Where a model stands: moved by the offset, scaled, tilted until its y axis points along up, turned until its z axis looks into
 * the direction, moved to the position. */
extern "C" Matrix makePlacement(const simd::Vector *position, const simd::Vector *direction, const simd::Vector *up,
                                const simd::Vector *scale, const simd::Vector *offset)
{
    s128 y = withY(0, 1.0f);
    s128 front = direction->quad;
    RowsMatrix turn(withW(cross(y, front), 0.0f), y, withW(front, 0.0f), (s128)unit);
    s128 z = withZ(0, 1.0f);
    s128 top = up->quad;
    s128 across = cross(top, z);
    Floats side = normalized((Floats)across);
    s128 x = withW((s128)side, 0.0f);
    RowsMatrix tilt(x, withW(top, 0.0f), withW(cross(x, top), 0.0f), (s128)unit);
    return multiply(moving(position->quad) * turn * tilt * scaling(scale->quad), moving(offset->quad));
}

/* The same direction without its height, with the length 1. out stays as it is if nothing is left. */
extern "C" void levelDirection(simd::Vector *out, const simd::Vector *direction)
{
    s128 level = withY(direction->quad, 0);
    Floats v = (Floats)level, d;
    f32 square, length;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);

    /* matching device: from here on the instructions of retail with their registers and waits: the lowest word through t5, */
    register s128 bits asm("t5") = (s128)d;
    asm("sll %0,%1,0" : "=r"(square) : "r"(bits));
    /* the address of the limit in t5 during the square root, */
    register const f32 *limit asm("t5") = &levelDirection_shortest;
    asm("" : "+r"(limit) : "f"(square));
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(length) : "f"(square), "r"(limit) : "memory");

    const f32 *shortest = limit;
    if (*shortest < length) {
        f32 factor;
        asm("nop\n\tnop\n\tdiv.s %0,%1,%2" : "=&f"(factor) : "f"(1.0f), "f"(length));
        register s128 lane asm("t5");
        asm("mfc1 %0,%1" : "=r"(lane) : "f"(factor));
        *out = __builtin_mips5900_vmulbc(15, v, (Floats)lane, 1, v);
    }
}

/* ---------------------------------------- Texts of clips ---------------------------------------- */

/* The options of a clip can begin with a label: "WALK:bl2". A jump names the label of the clip to go to. */

/* The letter, or 0 at the colon behind a label. */
extern "C" s8 clipText_endLabel(s8 letter)
{
    return ((letter ^ ':') == 0) ? 0 : letter;
}

/* Whether two texts begin with the same label. */
extern "C" s32 clipText_sameLabel(const char *a, const char *b)
{
    s32 letter;
    while (clipText_endLabel(*a) != 0) {
        letter = clipText_endLabel(*a++);
        if (letter != clipText_endLabel(*b++))
            return 0;
    }
    letter = clipText_endLabel(*a);
    letter ^= clipText_endLabel(*b);
    return letter == 0;
}

/* Copies a text up to the colon. */
extern "C" char *clipText_copyLabel(char *out, const char *text)
{
    char *end = out;
    while (clipText_endLabel(*text))
        *end++ = *text++;
    *end = 0;
    return out;
}

/* Cuts a text at spaces and tabs into words. Returns how many, at most limit. */
extern "C" s32 splitWords(char *text, char **words, s32 limit)
{
    s32 count = 0;
    u8 first;

    /* matching device: the first letter is read without a sign, all others with one. */
    while ((first = *(u8 *)text) != 0) {
        for (s8 c = first; c == ' ' || c == '\t'; c = *text)
            ++text;
        if (!*text)
            break;
        *words++ = text;
        ++count;
        while (*text && *text != ' ' && *text != '\t')
            ++text;
        if (*text)
            *text++ = 0;
        if (count == limit)
            break;
    }
    return count;
}

/* ---------------------------------------- Groups ---------------------------------------- */

static inline PuppetGroupRing *puppetGroups()
{
    static PuppetGroupRing groups;
    return &groups;
}

PuppetGroup::PuppetGroup(Scene *scene) : scene(scene), counted(false)
{
    PuppetGroupRing_add(puppetGroups(), this);
}

PuppetGroup::~PuppetGroup() throw()
{
    PuppetGroupRing_remove(puppetGroups(), this);
}

/* The group of a scene, or 0. */
extern "C" PuppetGroup *PuppetGroup_find(Scene *scene)
{
    PuppetGroup *group = 0;
    while ((group = PuppetGroupRing_next(puppetGroups(), group)) != 0) {
        if (group->scene == scene)
            break;
    }
    return group;
}

/* The same with the name of the scene. Nothing calls it. */
extern "C" PuppetGroup *PuppetGroup_findByName(const simd::Octaword *scene)
{
    return PuppetGroup_find(SceneManager_find(getSceneManager(), *scene));
}

/* ---------------------------------------- Making a puppet ---------------------------------------- */

/* matching device: read as a member of a union, the name could be any type, so it is read after the fields that are set before. */
union AnyName {
    simd::Octaword name;
    s32 words[8];
};

static inline bool isEmpty(const simd::Octaword &name)
{
    const AnyName &any = (const AnyName &)name;
    bool empty = false;
    if (sameNameAsm3(any.name.lo, 0))
        empty = sameNameAsm3(any.name.hi, 0) != 0;
    return empty;
}

/* What all constructors do in the end: finds the scene and its group (the first puppet of a scene makes the group), puts the model
 * into the scene, begins the motion and sets everything else to its start. The model of a game object
 * gets the bit of its kind, so a scene can leave out all objects of a kind. */
extern "C" void Puppet_initialize(Puppet *self, Entity *owner, const simd::Octaword *scene, simd::Vector position,
                                  simd::Vector direction, const simd::Octaword *model, const simd::Octaword *farModel,
                                  const simd::Octaword *motion)
{
    self->enabled = true;
    self->owner = owner;
    self->scene = SceneManager_find(getSceneManager(), *scene);
    PuppetGroup *group = PuppetGroup_find(self->scene);
    if (!group)
        group = new PuppetGroup(self->scene);
    PuppetRing_add(&group->puppets, self);
    self->group = group;
    self->turn = -1;
    self->adaptsInterval = false;
    Puppet_setInterval(self, PUPPET_EVERY_FRAME);
    self->position = position;
    self->direction = direction;
    self->up.quad = withY(0, 1.0f);
    self->scale.quad = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f);
    self->drawScale = 1.0f;
    self->attributes = 0;
    self->listener = 0;
    self->eventFilter = 0;
    self->offset = unit;
    /* matching device: the addresses are taken before the test. */
    simd::Vector *offset = &self->offset;
    simd::Vector *place = &self->position;
    simd::Vector *front = &self->direction;
    simd::Vector *up = &self->up;
    simd::Vector *scale = &self->scale;
    if (isEmpty(*farModel))
        self->model = createModel(self->scene, model, makePlacement(place, front, up, scale, offset), 0);
    else
        self->model = createModelWithFar(self->scene, model, farModel, makePlacement(place, front, up, scale, offset), 0);
    if (owner)
        self->model->mask = (u64)1 << owner->kind;
    ZoneTracker_setScene(self->zone, self->scene);
    bool moves = !isEmpty(*motion);
    if (moves) {
        Animator_setMotionByName(self->model->animator, motion);
        Animator_setWeight(self->model->animator, 1, 0.0f);
    }
    for (s32 i = 0; i < PUPPET_LAYERS; i++) {
        LAYER(self, i).loops = true;
        LAYER(self, i).nextClip = 0;
        LAYER(self, i).clip = 0;
        LAYER(self, i).nextClipRef = 0;
        LAYER(self, i).clipRef = 0;
        AnimOptions_clear(LAYER(self, i).options);
        LAYER(self, i).attributeRate = 1.0f;
        if (moves) {
            LAYER(self, i).rate = 1.0f;
            LAYER(self, i).stopped = false;
        } else {
            LAYER(self, i).rate = 1.0f;
            LAYER(self, i).stopped = true;
        }
        LAYER(self, i).newOptions = 0;
        if ((u32)i < PUPPET_LAYERS)
            LAYER(self, i).blendTime = 0.083333f;
        LAYER(self, i).usesRefs = false;
        LAYER(self, i).unknown_46 = 0;
        LAYER(self, i).unknown_47 = 0;
        LAYER(self, i).lastRuns = false;
        LAYER(self, i).lastLoops = false;
        LAYER(self, i).blends = true;
        LAYER(self, i).playing.motion = -1;
        LAYER(self, i).blend = LAYER(self, i).playing.time = LAYER(self, i).last.time = 0.0f;
        LAYER(self, i).slot = i * 2;
        LAYER(self, i).last.motion = -1;
    }
    self->layers[0].playing.motion = Animator_getMotionId(self->model->animator, 0);
    self->shadowSize = 6.0f;
    self->shadowHeight = 20.0f;
    self->turnSpeed = 1.5707961f;
    self->layerCount = 1;
    self->unknown_174 = false;
    self->events = PUPPET_EVENT_SOUND | PUPPET_EVENT_EFFECT;
    self->shown = true;
    self->placesModel = true;
    self->isSolid = true;
    self->firstShape = 0;
    self->shapeMask = -1;
    self->shadowMark = -1;
    self->hasShadow = true;
    self->shadowAtMark = false;
    self->turns = false;
    self->playsEvents = false;
    self->onScreen = false;
    self->zoneState = 2;
    self->rests = true;
}

/* In the scene "default". */
Puppet::Puppet(Entity *owner, simd::Vector position, simd::Vector direction, const simd::Octaword &model,
               const simd::Octaword &motion)
    : eventSlots(new EventSlots), zone(new Zone)
{
    for (s32 i = 0; i < PUPPET_LAYERS; i++)
        LAYER(this, i).options = new AnimOptions;
    simd::Octaword scene = Puppet_defaultScene;
    simd::Octaword none = Octaword_fromText(0);
    Puppet_initialize(this, owner, &scene, position, direction, &model, &none, &motion);
}

/* In the scene with this name. */
Puppet::Puppet(Entity *owner, const simd::Octaword &scene, simd::Vector position, simd::Vector direction,
               const simd::Octaword &model, const simd::Octaword &motion)
    : eventSlots(new EventSlots), zone(new Zone)
{
    for (s32 i = 0; i < PUPPET_LAYERS; i++)
        LAYER(this, i).options = new AnimOptions;
    simd::Octaword none = Octaword_fromText(0);
    Puppet_initialize(this, owner, &scene, position, direction, &model, &none, &motion);
}

/* With a second model for the distance, in the scene "default". */
Puppet::Puppet(Entity *owner, simd::Vector position, simd::Vector direction, const simd::Octaword &model,
               const simd::Octaword &farModel, const simd::Octaword &motion)
    : eventSlots(new EventSlots), zone(new Zone)
{
    for (s32 i = 0; i < PUPPET_LAYERS; i++)
        LAYER(this, i).options = new AnimOptions;
    simd::Octaword scene;
    simd::Octaword *name = &scene;
    *name = Puppet_defaultSceneFar;
    Puppet_initialize(this, owner, name, position, direction, &model, &farModel, &motion);
}

/* With a second model, in the scene with this name. */
Puppet::Puppet(Entity *owner, const simd::Octaword &scene, simd::Vector position, simd::Vector direction,
               const simd::Octaword &model, const simd::Octaword &farModel, const simd::Octaword &motion)
    : eventSlots(new EventSlots), zone(new Zone)
{
    for (s32 i = 0; i < PUPPET_LAYERS; i++)
        LAYER(this, i).options = new AnimOptions;
    Puppet_initialize(this, owner, &scene, position, direction, &model, &farModel, &motion);
}

/* Takes the model out of the scene. The last puppet of a scene deletes the group. */
Puppet::~Puppet()
{
    Scene_deleteModel(scene, model);
    for (s32 i = 0; i < PUPPET_LAYERS; i++)
        delete layers[i].options;
    if (zone)
        delete zone;
    delete eventSlots;
    PuppetRing_remove(&group->puppets, this);
    if (group->puppets.first == 0)
        delete group;
}

/* ---------------------------------------- Shapes, drawing, place ---------------------------------------- */

extern "C" const simd::Octaword *Puppet_getMotionName(Puppet *self, s32 layer)
{
    s32 motion = self->layers[layer].playing.motion;
    static simd::Octaword none = Octaword_fromText(0);
    const simd::Octaword *name;
    if (motion >= 0)
        name = MotionTable_getName(getMotionTable(), motion);
    else
        name = &none;
    return name;
}

extern "C" void Puppet_addShapes(Puppet *self, const simd::Octaword *set)
{
    ShapeFiles_applyTo(getShapeFiles(), set, self->model);
}

extern "C" s32 Puppet_getShapeCount(Puppet *self)
{
    return SensorSet_getCount(Model_getShapes(self->model));
}

extern "C" const simd::Octaword *Puppet_getShapeName(Puppet *self, s32 shape)
{
    return SensorSet_getName(Model_getShapes(self->model), shape);
}

extern "C" void Puppet_addCollision(Puppet *self, const simd::Octaword *set)
{
    CollisionMeshes_attachTo(getCollisionMeshes(), set, self->model);
}

extern "C" void Puppet_setDetailRange(Puppet *self, s32 level, f32 nearest, f32 farthest)
{
    Model_setLevelRange(self->model, level, nearest, farthest);
}

extern "C" void Puppet_setCulling(Puppet *self, s32 culls)
{
    self->model->culls = culls;
}

extern "C" s32 Puppet_hasCulling(Puppet *self)
{
    return self->model->culls != 0;
}

extern "C" u8 Puppet_isOnScreen(Puppet *self, s32 checksZone)
{
    if (!(checksZone & 0xFF))
        return self->onScreen;
    return self->onScreen && self->zoneState != 0;
}

extern "C" s32 Puppet_isDrawn(Puppet *self, u8 checksScene, u8 checksShown)
{
    if (checksScene) {
        if (checksShown)
            return (self->scene->mask & self->model->mask) && self->model->shown;
        return (self->scene->mask & self->model->mask) != 0;
    }
    if (checksShown)
        return self->model->shown != 0;
    return 0;
}

/* The point in the space of a matrix; w of the result is 1. */
static inline Floats placeOf(const simd::Vector *rows, Floats point)
{
    Floats sum = __builtin_mips5900_vmulbc(15, rows[0], point, 1, point);
    sum = __builtin_mips5900_vmaddbc(15, sum, rows[1], point, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, rows[2], point, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, rows[3], unit, 8, sum);
}

extern "C" s32 Puppet_setMatrix(Puppet *self, const Matrix *matrix)
{
    Floats moved[4];
    u128 offset = self->offset.quad;
    if (sameNameAsm2(offset, (u128)unit))
        return Model_setMatrix(self->model, matrix);

    Floats x = matrix->row[0];
    moved[0] = x;
    Floats y = matrix->row[1];
    moved[1] = y;
    /* matching device: the register. */
    register Floats z asm("vf4") = matrix->row[2];
    moved[2] = z;
    Floats place = (Floats)offset;
    Floats sum = __builtin_mips5900_vmulbc(15, x, place, 1, place);
    sum = __builtin_mips5900_vmaddbc(15, sum, y, place, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, z, place, 4, sum);
    moved[3] = __builtin_mips5900_vmaddbc(15, sum, matrix->row[3], place, 8, sum);
    return Model_setMatrix(self->model, moved);
}

/* The matrix of the model minus the offset. */
extern "C" Matrix *Puppet_getMatrix(Puppet *self)
{
    if (sameNameAsm2(self->offset.quad, (u128)unit))
        return (Matrix *)&self->model->matrix;

    /* It is given the matrix of the first model only: the rotation of later ones is not copied. Probably a mistake. */
    static SceneMatrix result = self->model->matrix;
    Floats back = __builtin_mips5900_vsub(15, unit, unit, back);
    back = __builtin_mips5900_vsub(15, back, self->offset, back);
    simd::Vector *rows = &result.x;
    rows[3] = placeOf(rows, back);
    return (Matrix *)rows;
}

/* The same, written to out; here it is right for every model. Nothing calls it. */
extern "C" SceneMatrix *Puppet_copyMatrix(Puppet *self, SceneMatrix *out)
{
    if (sameNameAsm2(self->offset.quad, (u128)unit)) {
        *out = self->model->matrix;
    } else {
        const SceneMatrix &matrix = self->model->matrix;
        Floats x = matrix.x;
        out->x = x;
        Floats y = matrix.y;
        out->y = y;
        Floats z = matrix.z;
        out->z = z;
        Floats w = matrix.w;
        out->w = w;
        Floats back = __builtin_mips5900_vsub(15, unit, unit, back);
        back = __builtin_mips5900_vsub(15, back, self->offset, back);
        Floats sum = __builtin_mips5900_vmulbc(15, x, back, 1, sum);
        sum = __builtin_mips5900_vmaddbc(15, sum, y, back, 2, sum);
        sum = __builtin_mips5900_vmaddbc(15, sum, z, back, 4, sum);
        out->w = __builtin_mips5900_vmaddbc(15, sum, w, unit, 8, sum);
    }
    return out;
}

extern "C" void *Puppet_getMarks(Puppet *self)
{
    return Model_getMarks(self->model);
}

extern "C" Animator *Puppet_getAnimator(Puppet *self)
{
    return self->model->animator;
}

extern "C" void Puppet_setOffset(Puppet *self, const simd::Vector *offset, bool keepsPlace)
{
    if (keepsPlace) {
        SceneMatrix before = placementOf(&self->position, &self->direction, &self->up, &self->scale, &self->offset);
        s128 old = (s128)before.w.quad;
        SceneMatrix after = placementOf(&self->position, &self->direction, &self->up, &self->scale, offset);
        Floats way = __builtin_mips5900_vsub(15, (Floats)old, after.w, (Floats)old);
        self->position = __builtin_mips5900_vadd(15, self->position, way, self->position);
    }
    self->offset.quad = withW(offset->quad, 1.0f);
}

extern "C" void Puppet_setPosition(Puppet *self, const simd::Vector *position)
{
    self->position = *position;
}

extern "C" void Puppet_setTint(Puppet *self, simd::Vector color, f32 share)
{
    Model_setTint(self->model, color, share);
}

extern "C" void Puppet_clearTint(Puppet *self)
{
    Model_enableTint(self->model, 0);
}

extern "C" void Puppet_setFog(Puppet *self, simd::Vector color, f32 density)
{
    if (preference_photo_mode == 0)
        Model_setFog(self->model, color, density);
}

extern "C" void Puppet_clearFog(Puppet *self)
{
    Model_enableFog(self->model, 0);
}

extern "C" void Puppet_setContext(Puppet *self, s32 context)
{
    Model_setContext(self->model, context);
}

extern "C" s32 Puppet_hasContext(Puppet *self)
{
    return Model_hasContext(self->model);
}

extern "C" s32 Puppet_getContext(Puppet *self)
{
    return Model_getContext(self->model);
}

extern "C" void Puppet_clearContext(Puppet *self)
{
    Model_clearContext(self->model);
}

extern "C" u32 Puppet_setShadowMark(Puppet *self, const simd::Octaword *mark)
{
    s32 number = LocatorSet_find(Model_getMarks(self->model), mark);
    self->shadowMark = number;
    return number >= 0;
}

/* ---------------------------------------- Skeleton ---------------------------------------- */

extern "C" s32 Puppet_getNodeCount(Puppet *self)
{
    return self->model->animator->nodeSet.count;
}

extern "C" s32 Puppet_findNode(Puppet *self, const simd::Octaword *node, s32 unused)
{
    return Animator_findNode(self->model->animator, node);
}

extern "C" Matrix Puppet_getNodeMatrix(Puppet *self, s32 node)
{
    /* matching device: the address as a number. */
    u32 nodes = (u32)Animator_getModelMtxArray(self->model->animator);
    const Matrix *world = Puppet_getMatrix(self);
    const Matrix *matrix = (const Matrix *)(nodes + node * sizeof(Matrix));
    Matrix result;
    Matrix_multiply(&result, world, matrix);
    return result;
}

extern "C" Matrix Puppet_getNodeMatrixByName(Puppet *self, const simd::Octaword *node)
{
    s32 number = Animator_findNode(self->model->animator, node);
    const Matrix *matrix = Animator_getModelMtxArray(self->model->animator);
    const Matrix *world = Puppet_getMatrix(self);
    matrix += number;
    /* matching device: the sum is ready before the result is made. */
    asm("" : "+r"(matrix));
    Matrix result;
    Matrix_multiply(&result, world, matrix);
    return result;
}

extern "C" Matrix *Puppet_getLocalMatrices(Puppet *self)
{
    return Animator_getLocalMtxArray(self->model->animator);
}

extern "C" void Puppet_onLocalMatricesChanged(Puppet *self)
{
    Animator_onLocalMtxChanged(self->model->animator);
}

extern "C" Matrix *Puppet_getNodeMatrices(Puppet *self)
{
    return Animator_getModelMtxArray(self->model->animator);
}

extern "C" void Puppet_onNodeMatricesChanged(Puppet *self)
{
    Animator_onModelMtxChanged(self->model->animator);
}

/* ---------------------------------------- Looking somewhere ---------------------------------------- */

extern "C" void Puppet_show(Puppet *self, s32 shown)
{
    u8 value = shown;
    (u8 &)self->shown = value;
    self->model->shown = value;
}

extern "C" s32 Puppet_isShown(Puppet *self)
{
    return self->shown;
}

extern "C" void Puppet_setDirection(Puppet *self, simd::Vector direction)
{
    levelDirection(&self->direction, &direction);
}

extern "C" void Puppet_setUp(Puppet *self, simd::Vector up)
{
    self->up = normalized(up);
}

extern "C" f32 Puppet_getAngle(Puppet *self)
{
    return angleOfDirection(self->direction);
}

extern "C" void Puppet_setAngle(Puppet *self, f32 angle)
{
    f32 zero = 0.0f;
    f32 sine = fastSin(angle);
    f32 cosine = fastCos(angle);
    simd::Vector direction;
    direction.quad = makeVector(sine, zero, cosine, zero);
    Puppet_setDirection(self, direction);
    /* matching device: keeps the last call from becoming a jump. */
    asm("");
}

extern "C" void Puppet_turnTo(Puppet *self, simd::Vector direction)
{
    self->turns = true;
    levelDirection(&self->targetDirection, &direction);
}

/* The matrix that turns around the y axis. */
struct TurnRow {
    u128 quad;
    TurnRow() {}
    TurnRow(u128 value) { quad = value; }
};
struct Turn {
    TurnRow row[4];
    Turn();     /* Matrix_construct */
};
static inline Turn turning(f32 angle)
{
    Turn m;
    f32 sine = fastSin(angle);
    f32 cosine = fastCos(angle);
    u128 x = makeVector(cosine, 0.0f, -sine, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         z = simd_Vector_make(sine, 0.0f, cosine, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].quad = x;
    m.row[1].quad = y;
    m.row[2].quad = z;
    m.row[3].quad = w;
    return Turn(m);
}

static inline Floats operator*(const Turn &turn, const TurnRow &point)
{
    Floats sum, result;
    sum = __builtin_mips5900_vmulbc(15, asFloats(turn.row[0].quad), asFloats(point.quad), 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, asFloats(turn.row[1].quad), asFloats(point.quad), 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, asFloats(turn.row[2].quad), asFloats(point.quad), 4, sum);
    result = __builtin_mips5900_vmaddbc(15, sum, asFloats(turn.row[3].quad), asFloats(point.quad), 8, result);
    return result;
}

static inline Floats turnFloats(const Turn &turn, Floats point)
{
    Floats sum;
    sum = __builtin_mips5900_vmulbc(15, asFloats(turn.row[0].quad), point, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, asFloats(turn.row[1].quad), point, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, asFloats(turn.row[2].quad), point, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, asFloats(turn.row[3].quad), point, 8, sum);
}

extern "C" void Puppet_turnToAngle(Puppet *self, f32 angle)
{
    self->turns = true;
    Turn turn = turning(angle);
    self->targetDirection = turn * TurnRow(makeVector(0.0f, 0.0f, 1.0f, 0.0f));
}

/* ---------------------------------------- Parts of the model ---------------------------------------- */

extern "C" s32 Puppet_attachModel(Puppet *self, const simd::Octaword *model)
{
    return Model_attach(self->model, model);
}

extern "C" s32 Puppet_detachModel(Puppet *self, const simd::Octaword *model)
{
    return Model_detach(self->model, model);
}

extern "C" s32 Puppet_showAttached(Puppet *self, const simd::Octaword *model, s32 shown)
{
    return Model_showAttached(self->model, model, shown);
}

extern "C" void Puppet_showShape(Puppet *self, const simd::Octaword *shape, s32 shown)
{
    Model_showShape(self->model, shape, shown);
}

/* ---------------------------------------- Motions ---------------------------------------- */

static inline void tellMotionSet(Puppet *self, s32 layers)
{
    if (self->listener)
        self->listener->onMotionSet(self, layers);
}

/* Does nothing when it is not the turn of this puppet, or while it rests and cannot be seen. The animator has four slots: 0 and 1
 * for the motion of layer 0 and the one before it, 2 and 3 for layer 1. It gets the motions again only if they have changed. */
extern "C" void Puppet_applyMotions(Puppet *self)
{
    const PuppetGroup::Turns *turns = 0;
    switch (self->interval) {
    case PUPPET_EVERY_FRAME:
        break;
    case PUPPET_EVERY_2ND_FRAME:
        turns = &self->group->every2nd;
        break;
    case PUPPET_EVERY_3RD_FRAME:
        turns = &self->group->every3rd;
        break;
    case PUPPET_EVERY_4TH_FRAME:
        turns = &self->group->every4th;
        break;
    }
    if (turns && turns->now != self->turn)
        return;
    if (self->rests && !Puppet_isOnScreen(self, 1))
        return;

    Animator *animator = self->model->animator;
    if (self->layerCount >= 2) {
        s32 first = self->layers[0].playing.motion;
        if (first < 0)
            return;
        s32 second = self->layers[1].playing.motion;
        if (second < 0)
            return;
        s32 firstLast = self->layers[0].last.motion;
        s32 secondLast = self->layers[1].last.motion;
        if (firstLast < 0)
            firstLast = first;
        if (secondLast < 0)
            secondLast = second;
        if (self->layers[0].restarts || self->layers[1].restarts
            || Animator_getMotionId(animator, 0) != self->layers[0].playing.motion
            || Animator_getMotionId(animator, 1) != firstLast
            || Animator_getMotionId(animator, 2) != self->layers[1].playing.motion
            || Animator_getMotionId(animator, 3) != secondLast) {
            Animator_set4Motions(animator, self->layers[0].playing.motion, firstLast, self->layers[1].playing.motion, secondLast);
            tellMotionSet(self, 3);
        }
        Animator_setWeight(animator, 1, self->layers[0].blend);
        Animator_setWeight(animator, 2, 1.0f);
        Animator_setWeight(animator, 3, self->layers[1].blend);
        Animator_setTime(animator, 0, self->layers[0].playing.time);
        Animator_setTime(animator, 1, self->layers[0].last.time);
        Animator_setTime(animator, 2, self->layers[1].playing.time);
        Animator_setTime(animator, 3, self->layers[1].last.time);
    } else {
        PuppetLayer &layer = self->layers[0];
        if (self->layers[0].blend == 0.0f) {
            if (self->layers[0].playing.motion < 0)
                return;
            if (self->layers[0].restarts || Animator_getMotionId(animator, 0) != self->layers[0].playing.motion) {
                Animator_setMotion(animator, self->layers[0].playing.motion);
                tellMotionSet(self, 1);
            }
            Animator_setWeight(animator, layer.slot + 1, 0.0f);
            s32 slot = layer.slot;
            Animator_setTime(animator, slot, layer.playing.time);
        } else {
            if (self->layers[0].playing.motion < 0 || self->layers[0].last.motion < 0)
                return;
            if (self->layers[0].restarts || Animator_getMotionId(animator, 0) != self->layers[0].playing.motion
                || Animator_getMotionId(animator, 1) != self->layers[0].last.motion) {
                Animator_set2Motions(animator, layer.playing.motion, layer.last.motion, layer.blend);
                tellMotionSet(self, 1);
            }
            Animator *target = animator;
            /* matching device: a copy of its own for this call. */
            asm("" : "+r"(target));
            Animator_setWeight(target, 1, layer.blend);
            f32 time = layer.playing.time;
            Animator_setTime(animator, layer.slot, time);
            Animator_setTime(animator, layer.slot + 1, layer.last.time);
        }
    }
    self->layers[0].restarts = false;
    self->layers[1].restarts = false;
}

/* sameName that leaves t5 alone. */
static inline s32 sameNameT5(u128 a, u128 b)
{
    s32 same;
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(nameDifference(a, b)) : "t5");
    return same;
}

/* Whether the second half of a name is the same too. */
static inline bool isWhole(s32 lowSame, const simd::Octaword &name, u128 high) { return lowSame && sameNameT5(name.hi, high); }

/* The motion that has played so far becomes the last one and is blended out. The table of attributes can give the motion a speed of
 * its own. With the option i0 of the present clip the motion begins without blending. */
extern "C" s32 Puppet_setMotion(Puppet *self, const simd::Octaword *motion, u8 force, u32 layer, f32 time)
{
    const s128 emptyLow = Puppet_emptyName.lo;
    const s128 emptyHigh = Puppet_emptyName.hi;
    simd::Octaword name;
    s128 equal = m2c_ee_pceqw(motion->lo, emptyLow);
    s128 packed = m2c_ee_ppach(0, equal);
    u64 difference = ~(u64)packed;

    name = Puppet_emptyName;
    s32 lowIsEmpty;
    /* matching device: the copy of the empty name is finished before the test, and t5 stays free. */
    asm("sltiu %0,%1,1" : "=r"(lowIsEmpty) : "r"(difference), "m"(name) : "t5");
    if (isWhole(lowIsEmpty, *motion, emptyHigh))
        return 0;
    if (layer >= PUPPET_LAYERS)
        return 0;

    PuppetAtLayer *at = (PuppetAtLayer *)((u8 *)self + layer * sizeof(PuppetLayer));
    PuppetLayer &current = at->layer;
    /* matching device: the number stays in s2. */
    register s32 number asm("s2") = MotionTable_find(getMotionTable(), motion);
    if (number < 0)
        return 0;
    s32 old = at->layer.playing.motion;
    if (!force && number == old)
        return 0;

    if (self->attributes) {
        name.lo = motion->lo;
        name.hi = motion->hi;
        AnimAttribute *attribute = ExdbAnimAttribute_findRow(self->attributes, name);
        f32 *rate = &at->layer.attributeRate;
        f32 value = attribute ? attribute->rate : 1.0f;
        /* matching device: the address is worked out before the choice. */
        asm("swc1 %1,0(%0)" : : "r"(rate), "f"(value) : "memory");
    } else {
        at->layer.attributeRate = 1.0f;
    }

    if (old >= 0) {
        current.last = current.playing;
        current.blend = 1.0f;
    } else {
        current.blend = 0.0f;
    }
    current.playing.motion = number;
    current.playing.time = time;
    /* matching device: both are written before the options are read. */
    asm("" : : "m"(current.playing.time) : "memory");
    if ((current.options->flags & ANIM_OPTION_I) && current.options->unknown_20 == 0.0f)
        current.blends = false;
    current.rate = 1.0f;
    if (current.blends)
        current.blendStep = 1.0f / (game_pictureRate * current.blendTime);
    else
        current.blend = 0.0f;
    current.lastLoops = current.loops;
    if (layer)
        self->layerCount = 2;
    self->unknown_174 = true;
    current.stopped = false;
    return 1;
}

/* A new sequence begins: now, or in the next Puppet_update. */
static inline void beginSequence(Puppet *self, u32 layer, s32 now)
{
    if (layer != 0)
        self->layerCount = 2;
    if (now & 0xFF) {
        Puppet_updateLayer(self, layer);
        Puppet_applyMotions(self);
    }
}

extern "C" void Puppet_playClip(Puppet *self, const PuppetClip *clip, u32 layer, s32 now)
{
    if (layer < PUPPET_LAYERS) {
        LAYER(self, layer).nextClip = clip;
        LAYER(self, layer).clip = 0;
        LAYER(self, layer).restarts = false;
        LAYER(self, layer).usesRefs = false;
        beginSequence(self, layer, now);
    }
}

extern "C" void Puppet_play(Puppet *self, const AnimClip *clip, u32 layer, s32 now)
{
    if (layer < PUPPET_LAYERS) {
        LAYER(self, layer).usesRefs = true;
        LAYER(self, layer).nextClipRef = clip;
        LAYER(self, layer).restarts = false;
        LAYER(self, layer).clipRef = 0;
        beginSequence(self, layer, now);
    }
}

extern "C" void Puppet_replayClip(Puppet *self, const PuppetClip *clip, u32 layer, s32 now)
{
    if (layer < PUPPET_LAYERS) {
        LAYER(self, layer).nextClip = clip;
        LAYER(self, layer).restarts = true;
        LAYER(self, layer).clip = 0;
        LAYER(self, layer).usesRefs = false;
        beginSequence(self, layer, now);
    }
}

extern "C" void Puppet_replay(Puppet *self, const AnimClip *clip, u32 layer, s32 now)
{
    if (layer < PUPPET_LAYERS) {
        LAYER(self, layer).nextClipRef = clip;
        LAYER(self, layer).clipRef = 0;
        LAYER(self, layer).restarts = true;
        LAYER(self, layer).usesRefs = true;
        beginSequence(self, layer, now);
    }
}

/* Counts down the time of a clip that has the option t. At its end the sequence goes on, and the listener learns it. */
static inline __attribute__((always_inline)) void countTime(Puppet *self, PuppetLayer *layer, u8 hasClip)
{
    if (hasClip) {
        AnimOptions *options = layer->options;
        if (options->flags & ANIM_OPTION_TIME) {
            options->time -= game_pictureTime;
            if (options->time <= 0.0f) {
                s32 ended = PuppetLayer_endClip(layer);
                if (self->listener && ended)
                    self->listener->onClipEnd(self);
            }
        }
    }
}

extern "C" void Puppet_setOptions(Puppet *self, const char *options, u32 layer, u8 now)
{
    if (layer < PUPPET_LAYERS) {
        PuppetAtLayer *at = (PuppetAtLayer *)(layer * sizeof(PuppetLayer) + (u32)self);
        at->layer.newOptions = options;
        if (now) {
            PuppetLayer *current = &at->layer;
            AnimOptions_parse(options, at->layer.options);
            at->layer.newOptions = 0;
            s32 hasClip;
            if (at->layer.usesRefs)
                hasClip = at->layer.clipRef != 0;
            else
                hasClip = at->layer.clip != 0;
            countTime(self, current, hasClip);
            Puppet_updateLayer(self, layer);
        }
    }
}

/* matching device: written as a member of a union, the options could be any type, so their address is read again each time. */
union AnyOptions {
    AnimOptions options;
    s32 words[9];
};

/* matching device: the layer from clipRef on. */
struct PuppetLayerRest {
    const AnimClip *clipRef, *nextClipRef;
    AnyOptions *options;
};

extern "C" void Puppet_endClip(Puppet *self, s32 end, u32 layer)
{
    if (layer < PUPPET_LAYERS) {
        if (end == PUPPET_END_STAY) {
            PuppetLayerRest *rest = (PuppetLayerRest *)&LAYER(self, layer).clipRef;
            rest->options->options.flags &= ~ANIM_OPTION_JUMP_BACK;
            rest->options->options.flags &= ~ANIM_OPTION_JUMP_FORWARD;
            LAYER(self, layer).nextClip = 0;
            LAYER(self, layer).nextClipRef = 0;
        }
        if (end == PUPPET_END_NOW) {
            PuppetLayerRest *rest = (PuppetLayerRest *)&LAYER(self, layer).clipRef;
            rest->options->options.flags |= ANIM_OPTION_TIME;
            rest->options->options.flags &= ~ANIM_OPTION_LOOPS;
            rest->options->options.time = 0;
        }
    }
}

extern "C" void Puppet_setRate(Puppet *self, u32 layer, f32 rate)
{
    if (layer < PUPPET_LAYERS)
        LAYER(self, layer).rate = rate;
}

/* ---------------------------------------- Textures ---------------------------------------- */

extern "C" s32 Puppet_replaceTexture(Puppet *self, const simd::Octaword *texture, const simd::Octaword *other)
{
    return Model_replaceTexture(self->model, texture, other);
}

extern "C" s32 Puppet_replaceTextureFrom(Puppet *self, const simd::Octaword *texture, const simd::Octaword *other, s32 level)
{
    return Model_replaceTextureFrom(self->model, texture, other, level);
}

extern "C" s32 Puppet_replaceTextureNumber(Puppet *self, s32 texture, s32 other)
{
    return Model_replaceTextureNumber(self->model, texture, other);
}

extern "C" s32 Puppet_replaceMaterialTexture(Puppet *self, const simd::Octaword *texture, const simd::Octaword *other,
                                             const simd::Octaword *material)
{
    return Model_replaceTextureIn(self->model, texture, other, material, 0);
}

extern "C" void Puppet_restoreTextures(Puppet *self)
{
    Model_restoreTextures(self->model);
}

/* ---------------------------------------- Events, turns ---------------------------------------- */

extern "C" void Puppet_visitEvents(Puppet *self, MotionEventReceiver *receiver)
{
    if (self->layers[0].playing.motion >= 0) {
        MotionTable motions;
        f32 span = game_pictureTime * (self->layers[0].rate * self->layers[0].attributeRate);
        motions = *getMotionTable();
        MotionTable_visitEvents(&motions, self->layers[0].playing.motion, receiver, self->layers[0].playing.time, span);
    }
}

/* The counters for this interval, 0 for every frame. */
extern "C" PuppetGroup::Turns *PuppetGroup_getTurns(Puppet *puppet, s32 interval)
{
    PuppetGroup::Turns *turns = 0;
    switch (interval) {
    case PUPPET_EVERY_FRAME:
        break;
    case PUPPET_EVERY_2ND_FRAME:
        turns = &puppet->group->every2nd;
        break;
    case PUPPET_EVERY_3RD_FRAME:
        turns = &puppet->group->every3rd;
        break;
    case PUPPET_EVERY_4TH_FRAME:
        turns = &puppet->group->every4th;
        break;
    }
    return turns;
}

/* Gives back the turn for the old interval and takes the one with the fewest puppets for the new one. */
extern "C" void Puppet_setInterval(Puppet *self, s32 interval)
{
    PuppetGroup::Turns *turns;

    if (self->turn >= 0) {
        turns = PuppetGroup_getTurns(self, self->interval);
        if (turns != 0) {
            s32 *users = turns->users;
            users[self->turn]--;
        }
    }
    self->interval = interval;
    turns = PuppetGroup_getTurns(self, interval);
    switch (interval) {
    case PUPPET_EVERY_FRAME:
        self->turn = -1;
        break;
    case PUPPET_EVERY_2ND_FRAME:
        self->turn = PuppetGroup_takeTurn(turns, 2, 0);
        break;
    case PUPPET_EVERY_3RD_FRAME:
        self->turn = PuppetGroup_takeTurn(turns, 3, 0);
        break;
    case PUPPET_EVERY_4TH_FRAME:
        self->turn = PuppetGroup_takeTurn(turns, 4, 0);
        break;
    }
}

extern "C" void Puppet_reserveSounds(Puppet *self, u32 count)
{
    MotionEventSlots_reserveSounds(self->eventSlots, count);
}

/* Nothing calls it. */
extern "C" void Puppet_freeSounds(Puppet *self)
{
    MotionEventSlots_freeSounds(self->eventSlots);
}

extern "C" void Puppet_reserveEffects(Puppet *self, u32 count)
{
    MotionEventSlots_reserveEffects(self->eventSlots, count);
}

/* Nothing calls it. */
extern "C" void Puppet_freeEffects(Puppet *self)
{
    MotionEventSlots_freeEffects(self->eventSlots);
}

extern "C" s32 Puppet_createSimulations(Puppet *self)
{
    return Model_createSimulations(self->model);
}

/* ---------------------------------------- Time and sequences ---------------------------------------- */

/* The motion that plays and the one before it lie side by side and are chosen by a number (PuppetMotion).
 * matching device: the place is worked out in bytes. */
struct PuppetAtMotion {
    u8 unknown_00[0xFC];
    PuppetLayer::Playing playing;
};

/* The same place, seen from PuppetLayer::clipRef. */
struct PuppetAtSecondWord {
    u8 unknown_00[0x1C];
    s32 motion;
    f32 time;
};

extern "C" f32 Puppet_getMotionLength(Puppet *self, s32 motion, s32 layer)
{
    s32 offset = motion * sizeof(PuppetLayer::Playing);
    /* matching device: the whole sum stays in t7. */
    register u8 *at asm("t7") = (u8 *)self + layer * sizeof(PuppetLayer) + offset;
    asm("" : "+r"(at));
    s32 number = ((PuppetAtMotion *)at)->playing.motion;
    if (number < 0)
        return 0.0f;
    I3dMotionHandle handle = I3dMotionHandle_construct(number);
    return handle.motion->getLength();
}

extern "C" s32 Puppet_advanceMotion(Puppet *self, u8 loops, s32 motion, s32 layer, f32 seconds)
{
    s32 result = 0;
    s32 ended = 0;
    if (seconds != 0.0f) {
        s32 offset = motion * sizeof(PuppetLayer::Playing);
        u8 *base = (u8 *)self + layer * sizeof(PuppetLayer);
        s32 number = ((PuppetAtMotion *)(base + offset))->playing.motion;
        PuppetLayer *current = (PuppetLayer *)(base + 0xD8);
        if (number >= 0) {
            /* matching device: the same place twice, from two different sums. */
            PuppetAtSecondWord *playing = (PuppetAtSecondWord *)(offset + (u32)(base + 0xE0));
            playing->time += seconds;
            {
                I3dMotionHandle handle = I3dMotionHandle_construct(number);
                f32 length = handle.motion->getLength();
                if (playing->time < 0.0f) {
                    if (loops)
                        playing->time += length;
                    else
                        playing->time = 0.0f;
                    ended = 1;
                }

                PuppetAtSecondWord *again = (PuppetAtSecondWord *)(offset + (u32)&current->clipRef);
                if (length <= again->time) {
                    if (loops)
                        again->time -= length;
                    else
                        again->time = length;
                    ended = 1;
                }
            }
            result = ended;
        }
    }
    return result;
}

/* These four hide which of the two kinds of sequences a layer has. */
extern "C" const simd::Octaword *PuppetLayer_getMotion(PuppetLayer *self)
{
    if (self->usesRefs)
        return (const simd::Octaword *)self->clipRef->motion;
    return &self->clip->motion;
}

extern "C" const simd::Octaword *PuppetLayer_getNextMotion(PuppetLayer *self)
{
    if (self->usesRefs)
        return (const simd::Octaword *)self->nextClipRef->motion;
    return &self->nextClip->motion;
}

extern "C" const char *PuppetLayer_getOptions(PuppetLayer *self)
{
    if (self->usesRefs)
        return self->clipRef->options;
    return self->clip->options;
}

extern "C" const char *PuppetLayer_getNextOptions(PuppetLayer *self)
{
    if (self->usesRefs)
        return self->nextClipRef->options;
    return self->nextClip->options;
}

inline bool operator==(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameNameAsm2(a.lo, b.lo) && sameNameAsm2(a.hi, b.hi);
}
inline bool operator!=(const simd::Octaword &a, const simd::Octaword &b) { return !(a == b); }

/* How fast the motion of a layer moves on; 1 = as it was made. */
static inline f32 speedOf(const Puppet *self, u32 index)
{
    f32 speed = 0.0f;
    if (index >= PUPPET_LAYERS)
        return speed;
    speed = self->layers[index].rate * self->layers[index].attributeRate;
    return speed;
}

/* How far it moves in this time. */
static inline f32 moveOf(const Puppet *self, f32 seconds, u32 index) { return seconds * speedOf(self, index); }

/* Hands the words of a signal ("sf..." and "sl..." in the options) to the listener. */
static inline void tellSignal(Puppet *self, const char *signal)
{
    char text[32];
    char *words[8];
    clipText_copyLabel(text, signal);
    s32 count = splitWords(text, words, 8);
    self->listener->onSignal(self, count, words);
}

/* One frame of a layer: begins the next clip if there is one, moves the time of its motion on, and blends out the last
 * motion. A clip ends when it has been played as often (option l) or as long (option t) as its options say. */
extern "C" void Puppet_updateLayer(Puppet *self, s32 index)
{
    PuppetLayer *layer = &self->layers[index];
    if (LAYER(self, index).stopped)
        return;

    for (;;) {
        if (self->listener) {
            s32 usesRefs = layer->usesRefs;
            if (layer->hasNextClip(usesRefs)) {
                if (layer->hasClip(usesRefs) && (layer->options->flags & ANIM_OPTION_SIGNAL) && layer->options->endSignal)
                    tellSignal(self, layer->options->endSignal);
                AnimOptions next;
                AnimOptions_parse(PuppetLayer_getNextOptions(layer), &next);
                if ((next.flags & ANIM_OPTION_SIGNAL) && next.startSignal)
                    tellSignal(self, next.startSignal);
                /* Never true: layerCount is 2 as soon as layer 1 has a clip. */
                if (index == 1 && self->layerCount == index)
                    return;
            }
        }
        if (layer->hasNextClip()) {
            layer->clip = layer->nextClip;
            layer->clipRef = layer->nextClipRef;
            s32 mistake = AnimOptions_parse(PuppetLayer_getOptions(layer), layer->options);
            AnimOptions *options = layer->options;
            if (((options->flags & ANIM_OPTION_TIME) && options->time == 0.0f)
                || ((options->flags & ANIM_OPTION_LOOPS) && options->loops == 0)) {
                PuppetLayer_endClip(layer);
                continue;
            }
            if (!mistake) {
                /* A clip that stands still appears at once. */
                bool blends = options->rate != 0.0f;
                if ((u32)index < PUPPET_LAYERS)
                    self->layers[index].blends = blends;
                if (options->position == 0.0f && ((AnyOptions *)options)->options.rate < 0.0f)
                    options->position = Puppet_getMotionLength(self, PUPPET_MOTION, index);
                Puppet_setMotion(self, PuppetLayer_getMotion(layer), layer->restarts, index, layer->options->position);
                Puppet_setRate(self, index, layer->options->rate);
            }
            layer->nextClip = 0;
            layer->nextClipRef = 0;
        }
        break;
    }

    if (layer->newOptions) {
        AnimOptions_parse(layer->newOptions, layer->options);
        layer->newOptions = 0;
    }
    countTime(self, layer, layer->hasClip());
    if (layer->playing.motion < 0)
        return;

    bool atEnd;
    if (speedOf(self, index) < 0.0f) {
        atEnd = layer->playing.time == 0.0f;
    } else {
        atEnd = layer->playing.time == Puppet_getMotionLength(self, PUPPET_MOTION, index);
        /* A motion of a single pose has no end. */
        if (Puppet_getMotionLength(self, PUPPET_MOTION, index) == 0.0f)
            if (speedOf(self, index) != 0.0f)
                atEnd = false;
    }
    if (layer->loops || !atEnd) {
        f32 step = moveOf(self, game_pictureTime, index);
        if (index == 0 && self->playsEvents) {
            /* Without room for effects the sounds do not get their room either. */
            MotionEventSlots *slots = self->eventSlots;
            if (slots->effects == 0)
                slots = 0;
            motionEvents_play(layer->playing.motion, layer->playing.time, step, self->model, self->events, self->eventFilter, slots);
        }
        if (Puppet_advanceMotion(self, layer->loops, PUPPET_MOTION, index, step)) {
            if (self->listener)
                self->listener->onMotionEnd(self);
            if (layer->hasClip() && (layer->options->flags & ANIM_OPTION_LOOPS)) {
                if (--layer->options->loops <= 0) {
                    s32 ended = PuppetLayer_endClip(layer);
                    if (self->listener && ended)
                        self->listener->onClipEnd(self);
                    /* The motion has begun again already. If another one follows, the last pose stays for the blending. */
                    if (*PuppetLayer_getMotion(layer) != *PuppetLayer_getNextMotion(layer))
                        Puppet_advanceMotion(self, 1, PUPPET_MOTION, index, -step);
                }
            }
        }
    }

    f32 blend = layer->blend;
    if (blend == 0.0f)
        return;
    if (layer->lastRuns)
        Puppet_advanceMotion(self, layer->lastLoops, PUPPET_LAST_MOTION, index, moveOf(self, game_pictureTime, index));
    const f32 &blendStep = layer->blendStep;
    blend -= __builtin_fabsf(blendStep * speedOf(self, index));
    if (blend < 0.0f) {
        blend = 0.0f;
        self->unknown_174 = true;
        layer->restarts = true;
    }
    layer->blend = blend;
}

/* ---------------------------------------- Marks ---------------------------------------- */

extern "C" s32 Puppet_findMark(Puppet *self, const simd::Octaword *mark)
{
    return LocatorSet_find(Model_getMarks(self->model), mark);
}

extern "C" s32 Puppet_getMarkMatrix(Puppet *self, s32 mark, Matrix *out)
{
    s32 found;
    if (self->rests && (found = 1, !Puppet_isOnScreen(self, 1)))
        *(SceneMatrix *)out = self->model->matrix;
    else
        found = LocatorSet_getMatrix(Model_getMarks(self->model), mark, out);
    return found;
}

extern "C" s32 Puppet_getMarkMatrixByName(Puppet *self, const simd::Octaword *mark, Matrix *out)
{
    s32 found;
    if (self->rests && (found = 1, !Puppet_isOnScreen(self, 1)))
        *(SceneMatrix *)out = self->model->matrix;
    else
        found = LocatorSet_getMatrixByName(Model_getMarks(self->model), mark, out);
    return found;
}

extern "C" Matrix Puppet_markMatrix(Puppet *self, s32 mark)
{
    if (self->rests && !Puppet_isOnScreen(self, 1))
        return *(const Matrix *)&self->model->matrix;
    Matrix found;
    LocatorSet_getMatrix(Model_getMarks(self->model), mark, &found);
    return found;
}

/* The result of Puppet_markMatrixByName. matching device: made in place by a constructor; with a local variable as above, the
 * compiler would copy it. */
struct MarkMatrix {
    SceneMatrix matrix;

    MarkMatrix(Puppet *puppet, const simd::Octaword *mark)
    {
        if (puppet->rests && !Puppet_isOnScreen(puppet, 1)) {
            matrix = puppet->model->matrix;
        } else {
            ModelMarks *marks = Model_getMarks(puppet->model);
            Matrix_construct(this);
            LocatorSet_getMatrixByName(marks, mark, this);
        }
    }
};
MarkMatrix markMatrixByName(Puppet *self, const simd::Octaword &mark) asm("Puppet_markMatrixByName");

MarkMatrix markMatrixByName(Puppet *self, const simd::Octaword &mark)
{
    return MarkMatrix(self, &mark);
}

/* Where a mark is in the space of its node; the identity for a puppet that rests and cannot be seen. */
extern "C" const Matrix *Puppet_getMarkPlace(Puppet *self, s32 mark)
{
    if (!self->rests || Puppet_isOnScreen(self, 1))
        return LocatorSet_getLocal(Model_getMarks(self->model), mark);
    return &Puppet_noMarkPlace;
}

extern "C" const Matrix *Puppet_getMarkPlaceByName(Puppet *self, const simd::Octaword *mark)
{
    if (!self->rests || Puppet_isOnScreen(self, 1))
        return LocatorSet_getLocalByName(Model_getMarks(self->model), mark);
    return &Puppet_noMarkPlace;
}

/* ---------------------------------------- Each frame ---------------------------------------- */

extern "C" void Puppet_disable(Puppet *self)
{
    self->enabled = false;
    self->model->shown = false;
}

/* The point (0, 0, 0) or another one in the space of a matrix. */
static inline Floats pointIn(const SceneMatrix &m, Floats v)
{
    Floats sum = __builtin_mips5900_vmulbc(15, m.x, v, 1, m.x);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.y, v, 2, m.y);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.z, v, 4, m.z);
    return __builtin_mips5900_vmaddbc(15, sum, m.w, unit, 8, m.w);
}

/* The ball around a model in the world: its middle, with the radius in w. */
static inline simd::Vector ballOf(const Model *model)
{
    Words ball = (Words)model->bounds.quad;
    Floats sum = __builtin_mips5900_vmulbc(15, model->matrix.x, (Floats)ball, 1, model->matrix.x);
    sum = __builtin_mips5900_vmaddbc(15, sum, model->matrix.y, (Floats)ball, 2, model->matrix.y);
    sum = __builtin_mips5900_vmaddbc(15, sum, model->matrix.z, (Floats)ball, 4, model->matrix.z);
    Words middle = (Words)__builtin_mips5900_vmaddbc(15, sum, model->matrix.w, unit, 8, model->matrix.w);
    Words high = __builtin_mips5900_prot3w((Words)__builtin_mips5900_pcpyud((Pairs)ball, (Pairs)(s128)0));
    s32 radius;
    /* matching device: takes the radius out and packs it beside z. */
    asm("sll %0,%1,0" : "=r"(radius) : "r"(high));
    Words zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(radius), "r"(middle));
    simd::Vector result;
    result.quad = (u128)__builtin_mips5900_pcpyld((Pairs)__builtin_mips5900_prot3w(zw), (Pairs)middle);
    return result;
}

/* A puppet that rests is not drawn in a zone that is not in use. The shadow and the shapes are entered anew in each frame. */
extern "C" void Puppet_preDraw(Puppet *self)
{
    f32 distance;
    if (!self->enabled) {
        self->model->shown = false;
        return;
    }
    if (preference_photo_mode)
        self->rests = false;
    if (self->placesModel) {
        SceneMatrix place = placementOf(&self->position, &self->direction, &self->up, &self->scale, &self->offset);
        Model_setMatrix(self->model, &place);
    }
    self->model->drawScale = self->drawScale;
    self->zoneState = ZoneTracker_update(self->zone, self->model->matrix.w);
    /* matching device: stored as a number that is 0 or 1 already. */
    (u8 &)self->onScreen = Scene_isVisible(self->scene, ballOf(self->model), &distance);
    if (self->adaptsInterval) {
        if (distance < 150.0f)
            Puppet_setInterval(self, PUPPET_EVERY_FRAME);
        else if (distance < 250.0f)
            Puppet_setInterval(self, PUPPET_EVERY_2ND_FRAME);
        else if (distance < 350.0f)
            Puppet_setInterval(self, PUPPET_EVERY_3RD_FRAME);
        else
            Puppet_setInterval(self, PUPPET_EVERY_4TH_FRAME);
    }
    if (self->owner) {
        SensorSet_submit(Model_getShapes(self->model), self->owner, self->shapeMask, self->firstShape);
        if (self->isSolid)
            ModelCollision_submit(Model_getCollision(self->model), self->owner);
    }
    if (self->rests && !self->zoneState)
        self->model->shown = false;
    else
        self->model->shown = self->shown;
    s32 seen = self->rests ? Puppet_isOnScreen(self, 1) : 1;
    if (seen && self->hasShadow && self->model->shown && (self->model->mask & self->scene->mask)) {
        if (self->shadowAtMark) {
            if (self->shadowMark >= 0) {
                SceneMatrix mark;
                Matrix_construct(&mark);
                LocatorSet_getMatrix(Model_getMarks(self->model), self->shadowMark, &mark);
                f32 size = self->shadowSize, height = self->shadowHeight;
                addShadow(pointIn(mark, unit), self->owner, size, height);
            }
        } else {
            simd::Vector &place = self->placesModel ? self->position : self->model->matrix.w;
            f32 size = self->shadowSize, height = self->shadowHeight;
            addShadow(place, self->owner, size, height);
        }
    }
    self->group->counted = false;
}

extern "C" void Puppet_draw(Puppet *self)
{
}

extern "C" void Puppet_interact(Puppet *self)
{
}

static inline f32 lowFloat(Floats v)
{
    f32 value;
    asm("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

static inline f32 dot(Floats a, Floats b)
{
    Floats d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return lowFloat(d);
}

static inline Floats crossFloats(Floats a, Floats b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline f32 yOf(Floats v) { return lowFloat((Floats)__builtin_mips5900_prot3w((Words)v)); }

/* The next turn. */
static inline void countOn(PuppetGroup::Turns &turns, s32 interval)
{
    if (++turns.now >= interval)
        turns.now = 0;
}

/* The first puppet of a scene that comes here in a frame also counts the turns of its group on. */
extern "C" void Puppet_update(Puppet *self)
{
    if (!self->enabled)
        return;
    for (s32 i = 0; i < self->layerCount; i++)
        Puppet_updateLayer(self, i);
    Puppet_applyMotions(self);
    if (self->turns) {
        f32 step = self->turnSpeed / game_pictureRate;
        f32 cosine = fastCos(step);
        u128 target = self->targetDirection.quad;
        if (cosine < dot(asFloats(self->direction.quad), asFloats(target))) {
            /* The rest is less than one step. */
            self->direction.quad = target;
            self->turns = false;
        } else {
            f32 angle = 0.0f <= yOf(crossFloats(asFloats(target), asFloats(self->direction.quad))) ? -step : step;
            Turn turn = turning(angle);
            Floats turned = turnFloats(turn, asFloats(self->direction.quad));
            levelDirection(&self->direction, (const simd::Vector *)&turned);
        }
    }
    PuppetGroup *group = self->group;
    if (!group->counted) {
        countOn(group->every2nd, 2);
        countOn(group->every3rd, 3);
        countOn(group->every4th, 4);
        group->counted = true;
    }
}

extern "C" void Puppet_updateSimulations(Puppet *self)
{
    if (self->enabled) {
        u8 seen = 1;
        if (self->rests)
            seen = Puppet_isOnScreen(self, 1);
        if (seen) {
            Animator *animator = self->model->animator;
            if (animator->simulations != 0)
                Animator_updateSimulations(animator);
        }
    }
}

/* The static initialiser of this file. */
extern "C" void puppetFile_runInitStatics(void)
{
    puppetFile_initStatics(1, 0xFFFF);
}

/* ---------------------------------------- Rings ---------------------------------------- */

/* A ring knows its first entry and asks a function for the place where an entry has its links. Retail has these functions once
 * for each kind of entry. */

template <class Ring, class Entry, class Link>
static inline __attribute__((always_inline)) void addToRing(Ring *ring, Entry *entry, Link *)
{
    Link *link = ring->getLink(entry);
    if (link->previous != 0 || link->next != 0)
        return;
    if (ring->first == 0) {
        link->next = entry;
        link->previous = entry;
        ring->first = entry;
        return;
    }
    Link *first = ring->getLink(ring->first);
    Link *last = ring->getLink(first->previous);
    link->previous = first->previous;
    link->next = ring->first;
    first->previous = entry;
    last->next = entry;
}

template <class Ring, class Entry, class Link>
static inline __attribute__((always_inline)) void removeFromRing(Ring *ring, Entry *entry, Link *)
{
    Link *link = ring->getLink(entry);
    if (link->previous && link->next) {
        if (link->previous == entry) {
            ring->first = 0;
        } else {
            Link *before = ring->getLink(link->previous);
            Link *after = ring->getLink(link->next);
            if (ring->first == entry)
                ring->first = link->next;
            before->next = link->next;
            after->previous = link->previous;
        }
        link->previous = 0;
        link->next = 0;
    }
}

/* Destructors of the links; empty. */
extern "C" void PuppetLink_destruct_group(PuppetLink<PuppetGroup> *self)
{
}

extern "C" void PuppetGroupRing_add(PuppetGroupRing *self, PuppetGroup *group)
{
    addToRing(self, group, (PuppetLink<PuppetGroup> *)0);
}

extern "C" void PuppetGroupRing_remove(PuppetGroupRing *self, PuppetGroup *group)
{
    removeFromRing(self, group, (PuppetLink<PuppetGroup> *)0);
}

/* The entry behind this one, 0 behind the last. group 0: the first one. */
extern "C" PuppetGroup *PuppetGroupRing_next(PuppetGroupRing *self, PuppetGroup *group)
{
    if (!group)
        return self->first;
    PuppetGroup *next = self->getLink(group)->next;
    return next == self->first ? 0 : next;
}

extern "C" void PuppetRing_add(PuppetRing *self, Puppet *puppet)
{
    addToRing(self, puppet, (PuppetLink<Puppet> *)0);
}

extern "C" void PuppetLink_destruct(PuppetLink<Puppet> *self)
{
}

extern "C" void PuppetRing_remove(PuppetRing *self, Puppet *puppet)
{
    removeFromRing(self, puppet, (PuppetLink<Puppet> *)0);
}

/* The only functions of the two rings: the links are the first thing in a puppet and in a group. */
extern "C" PuppetLink<Puppet> *PuppetRing_getLink(PuppetRing *self, Puppet *puppet)
{
    return &puppet->link;
}

extern "C" PuppetLink<PuppetGroup> *PuppetGroupRing_getLink(PuppetGroupRing *self, PuppetGroup *group)
{
    return &group->link;
}

/* The turn with the fewest puppets. onlyLook: does not take it. */
extern "C" s32 PuppetGroup_takeTurn(PuppetGroup::Turns *self, s32 interval, u8 onlyLook)
{
    s32 best = 0;
    s32 i;
    s32 fewest = 0x10000;

    for (i = 0; i < interval; i++) {
        s32 *users = self->users;
        s32 count = users[i];
        if (count < fewest) {
            fewest = count;
            best = i;
        }
    }
    if (!onlyLook) {
        s32 *users = self->users;
        users[best]++;
    }
    return best;
}
