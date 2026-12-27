/*
 * How the game draws its effects. RunningEffects_draw is called once for each EffectLayer: one uses the camera of the game, the
 * other a camera that never moves. Each time there is a begin, then the particles hand over their quads (drawQuad), then an end.
 * The quads go into one packet of the graphics chip, which is drawn together with the rest of its layer.
 */
#include "game/effects/game_graphics.h"

/* A camera of the game; only what is needed here. */
struct Camera {
    void *settings;
    s32 handle;                 /* 0x04: what the graphics library knows it by */
};

/* Asks for the memory of textures: a list of textures that have to be there while a packet is drawn. */
struct TextureRequest {
    f32 order;
    s32 *textures;
    u32 count;
    s32 unknown_0C[3];
};

/* The registers of the graphics chip that are set here. */
enum {
    REGISTER_CLAMP_1 = 0x08,
    REGISTER_ALPHA_1 = 0x42,
    REGISTER_TEST_1 = 0x47
};

/* For TEST_1: only what is not behind the picture is drawn, and it does not write a depth of its own. (The test of alpha always
 * fails, and what fails writes only its color.) */
static const u64 PARTICLE_TEST = 0x51001;

/* From this blend type on a quad is drawn twice, each time with another setting. */
enum { FIRST_DOUBLE_BLEND_TYPE = 6 };

extern "C" {
extern const u64 effects_blendSettings[][2];
extern void **renderContexts;               /* the layers of the picture */
extern Camera *D_0064943C;              /* the camera of the game */
extern s32 pictureHeight;                  /* the height of the picture */
extern Camera effects_fixedCamera;
/* matching device: declared as an array, so that its load keeps its place behind the store of the layer. */
extern char D_00731E08[];               /* 1 as soon as effects_fixedCamera is constructed */

int atexit(void (*)());
void GameEffectGraphics_destructCamera();
void SceneCamera_construct(Camera *);           /* constructor */
void SceneCamera_destruct(Camera *);           /* destructor */
void SceneCamera_setLens(Camera *, f32 angle, f32 near, f32 far);
void SceneCamera_setSize(Camera *, s32 width, s32 height);
void SceneCamera_lookAt(Camera *, u128 eye, u128 target, u128 up, f32 roll);
void SceneCamera_update(Camera *);           /* the new values count from now on */

/* The graphics library. Its functions for packets write at the first argument and return the end. */
void GsState_construct(TextureRequest *);   /* constructor */
s32 RenderContext_getState(void *layer, TextureRequest *);
s32 RenderContext_useState(void *layer, s32 textureGroup);
s32 RenderContext_setCamera(void *layer, s32 camera);
u64 *RenderContext_beginPacket(void *layer, f32 order);         /* opens a packet */
void RenderContext_endPacket(void *layer, u64 *end);          /* closes it */
const Matrix *I3dPreparedCamera_getWorldToView(s32 camera);            /* the view, the projection, and the last one: probably from the projection to
                                                     * the coordinates of the chip, although it is stored as cameraAxes */
const Matrix *I3dPreparedCamera_getViewToClip(s32 camera);
const Matrix *I3dPreparedCamera_getClipToScreen(s32 camera);
s32 GsStateEntry_useTexture(s32 textureGroup, s32 slot);      /* the texture registers of this slot */
u64 *dmaPacket_addGsRegister(u64 *packet, u64 registerNumber, u64 value);
u64 *dmaPacket_addCameraCall(u64 *packet, void *layer);
u64 *dmaPacket_addTextureSettings(u64 *packet, s32 textureRegisters);
/* Two triangles: with one color and a shifted depth, and with a color for each corner. */
u64 *drawPacket_addTriangleStrip(u64 *packet, const Matrix *world, s32 count, const simd::Vector *places, u128 color,
                   const simd::Vector *corners, const Matrix *projection, f32 depthOffset);
u64 *dmaPacket_addColoredTriangleStrip(u64 *packet, const Matrix *world, s32 count, const simd::Vector *places, const simd::Vector *colors,
                   const simd::Vector *corners, s32);

/* All textures of the game by name. */
struct TextureTable;
TextureTable *getTexDb();
s32 TexDb_findText(TextureTable *, const char *name);                    /* the number of a texture; negative: none */
s32 TexDb_add(TextureTable *, const char *name, void *data, s32);   /* adds one */
void TexDb_removeAt(TextureTable *, s32 texture, s32);                   /* removes one */
void TexDb_giveToRenderer(TextureTable *);                                     /* sends the new ones to the graphics chip */

/* Files in memory. */
void *FileBuffer_getDefaultAllocator();                  /* the usual allocator */
void FileBuffer_construct(LoadedFile *, const char *path, void *allocator, u8);
void FileBuffer_destruct(LoadedFile *);

extern bool D_00635548;
extern const void *EffectTexture_vtable[], *GameEffectTexture_vtable[];
}

s32 GameEffectGraphics::start()
{
    return 0;
}

s32 GameEffectGraphics::stop()
{
    return 0;
}

static inline Vec negated(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, vecUnit, vecUnit, vecUnit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/*
 * Opens the packet for the quads that follow. The effects in the world use the camera of the game. Those on the screen use one at
 * the origin that looks along the z axis with an angle of 10 degrees, and they go into another layer of the picture. If the
 * camera is not ready, nothing is drawn until the next begin.
 */
void GameEffectGraphics::begin(s32 effectLayer)
{
    if (effectLayer == EFFECT_IN_WORLD) {
        layer = renderContexts[11];
        camera = D_0064943C->handle;
    } else {
        layer = renderContexts[12];
        u128 eye = makeVecHighFirst(0.0f, 0.0f, 0.0f, 0.0f);
        u128 target = makeVecHighFirst(0.0f, 0.0f, 1.0f, 0.0f);
        if (!D_00731E08[0]) {
            SceneCamera_construct(&effects_fixedCamera);
            D_00731E08[0] = 1;
            atexit(GameEffectGraphics_destructCamera);
        }
        SceneCamera_setLens(&effects_fixedCamera, 10.0f, 0.1f, 6000.0f);
        SceneCamera_setSize(&effects_fixedCamera, 512, pictureHeight);
        Vec down = negated(upAxis());
        SceneCamera_lookAt(&effects_fixedCamera, eye, target, (u128)down, 0.0f);
        SceneCamera_update(&effects_fixedCamera);
        camera = effects_fixedCamera.handle;
        RenderContext_setCamera(layer, camera);
    }

    const Matrix *newView = I3dPreparedCamera_getWorldToView(camera);
    const Matrix *newProjection = I3dPreparedCamera_getViewToClip(camera);
    const Matrix *inverse = I3dPreparedCamera_getClipToScreen(camera);
    if (!camera || !newProjection || !newView || !inverse) {
        packet = 0;
        return;
    }

    Matrix viewCopy = *newView;
    Matrix projectionCopy = *newProjection;
    EffectGraphics *graphics = effects_graphics;
    graphics->view = viewCopy;
    graphics->toScreen = graphics->projection * viewCopy;
    EffectGraphics *again = effects_graphics;
    again->projection = projectionCopy;
    again->toScreen = projectionCopy * again->view;
    Matrix_invert(&effects_graphics->cameraAxes, &effects_graphics->view);

    TextureRequest request;
    GsState_construct(&request);
    request.textures = used;
    request.count = MOST_EFFECT_TEXTURES;
    textureGroup = RenderContext_getState(layer, &request);
    RenderContext_useState(layer, textureGroup);
    packet = RenderContext_beginPacket(layer, 0.0f);
    packet = dmaPacket_addGsRegister(packet, REGISTER_CLAMP_1, 0);
    packet = dmaPacket_addCameraCall(packet, layer);
}

void GameEffectGraphics::end()
{
    if (packet)
        RenderContext_endPacket(layer, packet);
}

/* Writes one quad with its texture into the packet. The matrix moves its corners into the world. */
void GameEffectGraphics::drawQuad(const EffectQuad *quad, const Matrix *world)
{
    u64 *next = packet;
    if (!next)
        return;
    next = dmaPacket_addTextureSettings(next, GsStateEntry_useTexture(textureGroup, ((EffectTexture *)quad->texture)->handle()->slot));
    next = dmaPacket_addGsRegister(next, REGISTER_TEST_1, PARTICLE_TEST);

    const f32 *picture = quad->picture;
    simd::Vector places[4];             /* in the picture, for each corner */
    u128 zw = packPair(1.0f, 0.0f);
    f32 bottom = picture[3], right = picture[2], top = picture[1], left = picture[0];
    places[0] = (u128)__builtin_mips5900_ppacw((VecWords)zw, (VecWords)packPair(left, bottom));
    places[1] = (u128)__builtin_mips5900_ppacw((VecWords)zw, (VecWords)packPair(left, top));
    places[2] = (u128)__builtin_mips5900_ppacw((VecWords)zw, (VecWords)packPair(right, bottom));
    places[3] = (u128)__builtin_mips5900_ppacw((VecWords)zw, (VecWords)packPair(right, top));

    s32 passes = 2;
    if (quad->blendType < FIRST_DOUBLE_BLEND_TYPE)
        passes = 1;
    for (s32 pass = 0; pass < passes; pass++) {
        u64 setting = effects_blendSettings[quad->blendType][pass];
        next = dmaPacket_addGsRegister(next, REGISTER_ALPHA_1, setting);
        if (quad->colorCount == 1)
            next = drawPacket_addTriangleStrip(next, world, 4, places, quad->colors->quad, quad->corners, I3dPreparedCamera_getViewToClip(camera),
                                 quad->depthOffset);
        else
            next = dmaPacket_addColoredTriangleStrip(next, world, 4, places, quad->colors, quad->corners, 0);
    }
    packet = next;
}

/* Called once by the host of the effects when they start. */
GameEffectGraphics *GameEffectGraphics_create()
{
    return new GameEffectGraphics;
}

/* At the end of the program, if there was such a camera. */
void GameEffectGraphics_destructCamera()
{
    SceneCamera_destruct(&effects_fixedCamera);
}

/*
 * Called for each folder in which textures of effects can lie, until one has the file. If a texture with this name is loaded
 * already, that one is used.
 */
s32 GameEffectTexture::load(const char *path, const char *textureName)
{
    s32 number = TexDb_findText(getTexDb(), textureName);
    if (number >= 0) {
        place.texture = number;
        file = 0;
        place.slot = effects_graphics->textures()->add(number);
        return 0;
    }

    LoadedFile *loaded = (LoadedFile *)operator new(sizeof(LoadedFile));
    FileBuffer_construct(loaded, path, FileBuffer_getDefaultAllocator(), 0);
    file = loaded;
    if (!loaded->data) {
        FileBuffer_destruct(loaded);
        operator delete(loaded);
        file = 0;
        return EFFECT_FAILED;
    }
    TextureTable *table = getTexDb();
    s32 added = TexDb_add(table, textureName, file->data, 0);
    place.texture = added;
    place.slot = effects_graphics->textures()->add(added);
    TexDb_giveToRenderer(table);
    return 0;
}

/*
 * Called for the first element that uses a texture with this name. The steps of the constructor stand here one by one.
 * matching device: a real constructor sets the last table of virtual functions one store too early.
 */
GameEffectTexture *GameEffectTexture_create(const simd::Octaword *name)
{
    GameEffectTexture *self = (GameEffectTexture *)operator new(sizeof(GameEffectTexture));
    *(const void ***)self = EffectTexture_vtable;
    new (NamePlace(&self->name)) simd::Octaword(Octaword_fromText(""));
    self->columns = 0;
    self->rows = 0;
    self->users = 0;
    self->name = *name;
    EffectTexture_readDivision(self, name);
    self->place.owner = self;
    self->place.texture = 0;
    const void **table = GameEffectTexture_vtable;
    /* matching device: the table is known only behind the store above. */
    asm("" : "+r"(table));
    *(const void ***)self = table;
    self->place.slot = 0;
    self->file = 0;
    return self;
}

/* The inline functions. */

GameEffectGraphics::GameEffectGraphics() : slots(this), packet(0), textureGroup(0), layer(0)
{
    for (s32 i = 0; i < MOST_EFFECT_TEXTURES; i++)
        used[i] = 0;
}

EffectTextures *GameEffectGraphics::textures()
{
    return &slots;
}

EffectTexture *GameEffectGraphics::makeTexture(const simd::Octaword *name)
{
    return (EffectTexture *)GameEffectTexture_create(name);
}

s32 GameEffectTextures::add(s32 texture)
{
    return GameEffectGraphics_addTexture(graphics, texture);
}

void GameEffectTextures::remove(s32 texture)
{
    GameEffectGraphics_removeTexture(graphics, texture);
}

bool GameEffectTextures::unknown_08()
{
    return D_00635548;
}

s32 GameEffectGraphics_addTexture(GameEffectGraphics *self, s32 texture)
{
    for (s32 slot = 0; slot < MOST_EFFECT_TEXTURES; slot++) {
        if (self->used[slot] == texture)
            return slot;
    }
    /* matching device: the object is moved by one entry in each step; so the compiler had turned the index around. */
    for (s32 slot = 0; slot < MOST_EFFECT_TEXTURES; slot++) {
        if (self->used[0] == 0) {
            self->used[0] = texture;
            return slot;
        }
        self = (GameEffectGraphics *)((s32 *)self + 1);
    }
    return 0;
}

void GameEffectGraphics_removeTexture(GameEffectGraphics *self, s32 texture)
{
    /* matching device: the object is moved by one entry in each step, as above. */
    for (s32 left = MOST_EFFECT_TEXTURES - 1; left >= 0; left--) {
        if (self->used[0] == texture)
            self->used[0] = 0;
        self = (GameEffectGraphics *)((s32 *)self + 1);
    }
}

/* Gives back the slot, the picture in the memory of the graphics chip, and the file. */
GameEffectTexture::~GameEffectTexture()
{
    effects_graphics->textures()->remove(place.texture);
    TextureTable *table = getTexDb();
    if (TexDb_findText(table, (const char *)&name) >= 0)
        TexDb_removeAt(table, place.texture, 0);
    LoadedFile *loaded = file;
    if (loaded) {
        FileBuffer_destruct(loaded);
        operator delete(loaded);
        file = 0;
    }
}

EffectTextureHandle *GameEffectTexture::handle()
{
    return &place;
}
