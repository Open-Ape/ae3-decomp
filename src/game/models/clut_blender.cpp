/*
 * ClutBlender, which fades a texture between palettes, and the models that are shown in front of everything (clut_blender.h).
 */
#include "game/models/clut_blender.h"
#include "m2c_ee_packed.h"

struct TextureManager;

extern "C" {
void *malloc(u32) throw();
void free(void *) throw();
void *memcpy(void *, const void *, u32);
void *memmove(void *, const void *, u32) throw();
void SyncDCache(void *first, void *last);

TextureManager *getTexDb();
void *TexDb_getColors(TextureManager *, s32 texture);                                 /* its palette; 0 if it has none */
s32 TexDb_findText(TextureManager *, const char *name);                              /* the number of a texture */

/* out = a * weights[0] + b * weights[1] for each byte; the weights are parts of 256. */
void packedPixels_blend(void *out, const void *a, const void *b, u32 bytes, u128 weights, u128 mask);
extern const u64 D_006EA640;

void ClutBlender_release(ClutBlender *self);
}

/* The constructor, ClutBlender::initialize and ClutBlender_release stand in clut_blender/ClutBlender_buffers.cpp */

ClutBlender::~ClutBlender()
{
    ClutBlender_release(this);
}

extern "C" {
/* matching device: the byte offset keeps the buffer base first in both address sums. */
static inline ClutBlender::Buffer *currentBuffer(ClutBlender *self)
{
    return (ClutBlender::Buffer *)((u8 *)self + self->current * 8 + 4);
}

union Weights {
    u128 packed;
    u64 halves[2];
    u32 words[4];
    u16 lanes[8];
};

void ClutBlender_blend(ClutBlender *self, const void *a, const void *b, f32 share)
{
    if (!self->ready || share < 0.0f || share > 1.0f)
        return;

    u32 count = self->has256Colors ? 256 : 16;
    u32 bytes = count * 4;
    if (share == 0.0f) {
        memcpy(currentBuffer(self)->clut, a, bytes);
    } else if (share == 1.0f) {
        memcpy(currentBuffer(self)->clut, b, bytes);
    } else {
        Weights mask, weights;
        mask.halves[0] = mask.halves[1] = D_006EA640;

        /* Each channel uses the same pair of weights, which sum to 256. */
        s32 weight = (s32)(share * 256.0f);
        weights.lanes[1] = weight;
        weights.lanes[0] = 256 - weight;
        weights.words[1] = weights.words[2] = weights.words[3] = weights.words[0];
        packedPixels_blend(currentBuffer(self)->clut, a, b, bytes, weights.packed, mask.packed);
        self->changed = true;
    }
}

void ClutBlender_blendTextures(ClutBlender *self, s32 a, s32 b, f32 share)
{
    TextureManager *textures = getTexDb();
    const void *first = TexDb_getColors(textures, a);
    ClutBlender_blend(self, first, TexDb_getColors(textures, b), share);
}

void ClutBlender_blendNames(ClutBlender *self, const char *a, const char *b, f32 share)
{
    TextureManager *textures = getTexDb();
    s32 first = TexDb_findText(textures, a);
    ClutBlender_blendTextures(self, first, TexDb_findText(textures, b), share);
}

void ClutBlender_blendTo(ClutBlender *self, const void *b, f32 share)
{
    ClutBlender_blend(self, currentBuffer(self)->clut, b, share);
}

void ClutBlender_blendToTexture(ClutBlender *self, s32 b, f32 share)
{
    ClutBlender_blendTo(self, TexDb_getColors(getTexDb(), b), share);
}

void ClutBlender_blendToName(ClutBlender *self, const char *b, f32 share)
{
    ClutBlender_blendToTexture(self, TexDb_findText(getTexDb(), b), share);
}

const void *ClutBlender_getSourceClut(ClutBlender *self)
{
    return TexDb_getColors(getTexDb(), self->source);
}

void ClutBlender_flip(ClutBlender *self)
{
    if (self->ready && self->changed) {
        s32 count = self->has256Colors ? 256 : 16;
        u32 *clut = currentBuffer(self)->clut;
        SyncDCache(clut, (u8 *)clut + count * 4 - 1);
        self->changed = false;
        self->current ^= 1;
    }
}
}

/* ---- Screen models ---- */

/* The parts of std::vector that this file uses. */
struct ModelIterator {
    Model **current;

    explicit ModelIterator(Model **const &p) : current(p) {}
    Model **const &base() const { return current; }
    Model *&operator*() const { return *current; }
    ModelIterator &operator++() { ++current; return *this; }
};
inline bool operator!=(const ModelIterator &a, const ModelIterator &b) { return a.base() != b.base(); }
inline s32 operator-(const ModelIterator &a, const ModelIterator &b) { return a.base() - b.base(); }
inline ModelIterator operator+(const ModelIterator &a, s32 n) { return ModelIterator(a.base() + n); }

static inline Model **copyModels(Model *const *first, Model *const *last, Model **result)
{
    memmove(result, first, sizeof(Model *) * (last - first));
    return result + (last - first);
}

static inline ModelIterator copy(ModelIterator first, ModelIterator last, ModelIterator result)
{
    return ModelIterator(copyModels(first.base(), last.base(), result.base()));
}

extern "C" void std_vector_SceneryModel_deallocate(Model **, s32);           /* std::allocator::deallocate */

struct ModelVector {
    Model **start;
    Model **finish;
    Model **endOfStorage;

    ModelIterator begin() const { return ModelIterator(start); }
    ModelIterator end() const { return ModelIterator(finish); }
    u32 size() const { return u32(end() - begin()); }
    bool empty() const { return start == finish; }
    void erase(ModelIterator place)
    {
        if (place + 1 != end())
            copy(place + 1, end(), place);
        --finish;
    }
};

/* A camera of the graphics library. */
struct Camera {
    s32 unknown_00;
    s32 matrices;
    u8 unknown_08[12];
};

struct DirectionalLight {
    u128 direction;
    u128 color;
};

struct RenderContext;
struct LightPacket;
struct I3dRender;           /* the render object of the graphics library */
struct LightSettings;

struct ScreenModels {
    ModelVector models;
    Camera camera;              /* 0x0C */
    u128 ambient;               /* 0x20 */
    bool hasDirectional;        /* 0x30 */
    DirectionalLight light;     /* 0x40 */
};

/* A drawn object; its functions stand in remora_object. */
struct Model {
    simd::Octaword name;
    u8 unknown_20[0xA0];
    u128 center;                /* 0xC0 */
    u8 unknown_D0[0x44];
    s32 unknown_114;

    Model();
    ~Model();
};

static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((m2c_ee_v4si)zw, (m2c_ee_v4si)xy);
}

extern "C" {
extern ScreenModels *screenModels;

struct RenderContexts {
    RenderContext *contexts[14];
};
extern RenderContexts *renderContexts;
extern I3dRender *i3dRender;

void I3dLights_clear(LightSettings *) throw();            /* the constructor of light settings */
LightPacket *I3dLights_prepare(I3dRender *, LightSettings *);
void RenderContext_setLights(RenderContext *, LightPacket *);
void RenderContext_setFog(RenderContext *, s32);
void RenderContext_setCamera(RenderContext *, s32 matrices);
s32 RenderContext_beginFirstPacket(RenderContext *);
void RenderContext_endFirstPacket(RenderContext *, s32);
s32 screen_addDepthClear(s32);
s32 screen_isPictureDropped();
void SceneCamera_update(Camera *);                           /* works out the matrices */
s32 Model_hasContext(Model *);                             /* does it have a render context of its own? */
s32 Model_getContext(Model *);                             /* its number */
s32 Model_hasTint(Model *);                             /* does it have a color of its own? */
s32 Model_getOverrides(Model *);
u128 ModelOverrides_mixTint(s32, u128);
void Model_draw(Model *, RenderContext *, s32, f32); /* draws a model */

void Model_destruct(Model *) throw();                    /* the destructor of a model */
void Model_clear(Model *) throw();                    /* takes it out of what is drawn */
void SceneCamera_destruct(Camera *);                           /* the destructor of a camera */
void *operator_new(u32 size);
void ScreenModels_construct(ScreenModels *);

/* For screenModels_create. */
struct I3dManager;
I3dManager *i3rTable();
u128 I3dModel_getSphere(I3dModel *);                         /* the center of a model */
struct AnimationChoice {
    s32 enabled, value;
};
void *_Znwj(u32);                                       /* operator new */
void Model_construct(Model *);                            /* the constructor of a model */
s32 I3rTable_find(I3dManager *, const simd::Octaword *);
u8 Model_createLevels(Model *, const AnimationChoice *);
s32 I3rTable_getData(I3dManager *, s32, s32);
u8 Model_setLevel(Model *, s32, s32, s32);
s32 Model_setMatrix(Model *, const Matrix *);             /* gives it its place */
void std_vector_SceneryModel_insertAux(ModelVector *, Model **, Model **);  /* std::vector::_M_insert_aux */

/* For ScreenModels_construct. */
extern s32 pictureHeight;
void SceneCamera_construct(Camera *);                           /* the constructor of a camera */
void SceneCamera_setSize(Camera *, s32, s32);
void SceneCamera_lookAt(Camera *, m2c_ee_v4si position, m2c_ee_v4si target, m2c_ee_v4si up, f32);
void SceneCamera_setAngle(Camera *, f32);
void SceneCamera_setWide(Camera *, s32);
void screenModels_initialize();
}

/* What the light of a render context is made from. */
struct LightSettings {
    union {
        u128 ambient;
        f32 color[4];
    };
    s32 directionalCount;
    DirectionalLight *directional;
    u8 unknown_18[0x28];
    LightSettings() { I3dLights_clear(this); }
};

/* Give the memory of the list back at the end of a function. */
struct ListMemory {
    ModelVector *list;
    ListMemory(ModelVector *l) : list(l) {}
    ~ListMemory()
    {
        Model **memory = list->start;
        if (list->endOfStorage - memory != 0)
            free(memory);
    }
};

struct ListMemoryByAllocator {
    ModelVector *list;
    ListMemoryByAllocator(ModelVector *l) : list(l) {}
    ~ListMemoryByAllocator()
    {
        Model **memory = list->start;
        std_vector_SceneryModel_deallocate(memory, list->endOfStorage - memory);
    }
};

inline Model::~Model() { Model_destruct(this); }

extern "C" {
void ScreenModels_removeAll(ScreenModels *self)
{
    for (ModelIterator i = self->models.begin(); i != self->models.end(); ++i) {
        Model_clear(*i);
        delete *i;
    }
    ModelIterator first = self->models.begin();
    ModelIterator last = self->models.end();
    copy(last, last, first);
    self->models.finish = self->models.finish - (last - first);
}

void ScreenModels_destruct_base(ScreenModels *self)
{
    ScreenModels_removeAll(self);
    SceneCamera_destruct(&self->camera);
    ListMemory memory(&self->models);
}

void ScreenModels_destruct(ScreenModels *self)
{
    ScreenModels_removeAll(self);
    SceneCamera_destruct(&self->camera);
    ListMemoryByAllocator memory(&self->models);
}

bool ScreenModels_remove(ScreenModels *self, Model *model)
{
    for (ModelIterator i = self->models.begin(); i != self->models.end(); ++i) {
        if (*i == model) {
            Model_clear(*i);
            delete *i;
            self->models.erase(i);
            return true;
        }
    }
    return false;
}

Model *screenModels_create(const simd::Octaword &name, const Matrix &place)
{
    AnimationChoice choice;
    u128 center;
    Model *model;
    Model *p = (Model *)_Znwj(sizeof(Model));
    Model_construct(p);
    model = p;

    I3dManager *manager = i3rTable();
    /* matching device: the manager is set before the name. */
    register I3dManager *owner asm("a0") = manager;
    const simd::Octaword *lookup = &name;
    asm("" : "+r"(lookup) : "r"(owner));
    s32 resource = I3rTable_find(owner, lookup);
    choice.enabled = 1;
    choice.value = 0;
    Model_createLevels(model, &choice);
    model->unknown_114 = 1000;
    Model_setLevel(model, 0, I3rTable_getData(manager, resource, 0), 0);

    p = model;
    u128 held = I3dModel_getSphere(Model_getLevel(p, 0));
    /* matching device: the returned vector lives while the model is loaded again. */
    asm("" : "+r"(held) : "m"(model->unknown_114));
    center = held;
    /* matching device: the first half of the name is loaded after the second argument is set; both are stored through t6. */
    register simd::Octaword *to asm("t6") = &model->name;
    register const Matrix *at asm("a1") = &place;
    u128 first;
    asm("lq %0,%1" : "=r"(first) : "m"(name.lo), "r"(at));
    to->lo = first;
    p->center = center;
    to->hi = name.hi;
    Model_setMatrix(model, at);
    /* matching device: the copy of the vector on the stack stays until here. */
    asm("" : "+m"(center));
    screenModels_initialize();

    ModelVector *list = &screenModels->models;
    Model **end = list->finish;
    if (end != list->endOfStorage) {
        if (end)
            *end = model;
        list->finish = end + 1;
    } else {
        std_vector_SceneryModel_insertAux(list, end, &model);
    }
    return model;
}

bool screenModels_delete(Model *model)
{
    return ScreenModels_remove(screenModels, model);
}

void screenModels_initialize()
{
    if (screenModels == 0) {
        ScreenModels *made = (ScreenModels *)operator_new(sizeof(ScreenModels));
        ScreenModels_construct(made);
        screenModels = made;
    }
}

/* One float of a vector. */
struct VectorElement {
    const u128 *const vector;
    const s32 index;
    VectorElement(const u128 *v, s32 i) : vector(v), index(i) {}
    operator f32() const
    {
        u128 shifted;
        /* The instruction that sets the shift needs three others before it. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(*vector));
        f32 value;
        asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
        return value;
    }
};

struct ElementVector {
    u128 quad;
    VectorElement operator[](s32 i) { return VectorElement(&quad, i); }
};

static inline u128 splat(f32 value)
{
    u128 result;
    asm("ppacw %0,%1,%1\n\tppacw %0,%0,%0" : "=r"(result) : "r"(value));
    return result;
}

/* Draws all screen models: with their own render context and with their own color where they have them, otherwise in context 13
 * and with the light of the screen models. */
void screenModels_draw()
{
    if (!screenModels || screenModels->models.empty() || screen_isPictureDropped())
        return;
    RenderContext *front = renderContexts->contexts[13];
    RenderContext_setFog(front, 0);
    ScreenModels *all = screenModels;
    Camera *camera = &all->camera;
    SceneCamera_update(camera);
    RenderContext_setCamera(front, all->camera.matrices);

    LightSettings settings;
    ScreenModels *self = screenModels;
    u128 ambient = self->ambient;
    u8 hasDirectional = self->hasDirectional;
    settings.ambient = ambient;
    if (hasDirectional) {
        settings.directionalCount = 1;
        settings.directional = &screenModels->light;
    }
    LightPacket *light = I3dLights_prepare(i3dRender, &settings);
    RenderContext_setLights(front, light);

    for (u32 i = 0; i < screenModels->models.size(); i++) {
        Model *model = *(screenModels->models.begin() + i);
        RenderContext *context = front;
        if (Model_hasContext(model)) {
            s32 index = Model_getContext(model);
            context = renderContexts->contexts[index];
            RenderContext_setCamera(context, camera->matrices);
            RenderContext_setLights(context, light);
            RenderContext_setFog(context, 0);
            s32 state = screen_addDepthClear(RenderContext_beginFirstPacket(context));
            RenderContext *same = context;
            /* matching device: the first argument is set before the result moves to the second. */
            asm("" : "=r"(same) : "0"(same));
            RenderContext_endFirstPacket(same, state);
        }
        if (Model_hasTint(model)) {
            ElementVector ownColor;
            ElementVector &c = ownColor;    /* matching device: its address stays in a saved register */
            LightSettings own;
            ownColor.quad = splat(1.0f);
            ownColor.quad = ModelOverrides_mixTint(Model_getOverrides(model), ownColor.quad);
            I3dRender *packets = i3dRender;
            own.color[0] = c[0];
            own.color[1] = c[1];
            own.color[2] = c[2];
            own.color[3] = c[3];
            RenderContext_setLights(front, I3dLights_prepare(packets, &own));
        }
        Model_draw(model, context, 1, 1.0f);
        if (Model_hasTint(model))
            RenderContext_setLights(front, light);
    }
}
void *screenModels_getCamera()
{
    return &screenModels->camera;
}

void screenModels_setAmbient(u128 color)
{
    screenModels_initialize();
    screenModels->ambient = color;
}

void screenModels_setDirectional(u128 direction, u128 color)
{
    screenModels_initialize();
    screenModels->light.color = color;
    screenModels->light.direction = direction;
    screenModels->hasDirectional = true;
}

static inline void resetLight(ScreenModels *self)
{
    self->hasDirectional = false;
    self->ambient = makeVector(1.0f, 1.0f, 1.0f, 1.0f);
    self->light.direction = 0;
    self->light.color = 0;
}

void screenModels_resetLight()
{
    ScreenModels *self = screenModels;
    if (self != 0)
        resetLight(self);
}

void screenModels_deleteAll()
{
    if (screenModels != 0) {
        ScreenModels_removeAll(screenModels);
        resetLight(screenModels);
    }
}

static inline m2c_ee_v4si pack(f32 high, f32 low)
{
    m2c_ee_v4si result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

/* No models, white light from all sides, and a camera at (0, 0, 0) that looks along z with y downwards. */
void ScreenModels_construct(ScreenModels *self)
{
    volatile m2c_ee_v4si unused;       /* matching device: 16 bytes of the stack that nothing uses */
    self->models.start = 0;
    self->models.finish = 0;
    self->models.endOfStorage = 0;
    Camera *camera = &self->camera;
    SceneCamera_construct(camera);
    SceneCamera_setSize(camera, 0x200, pictureHeight);

    /* matching device: each pair is made in the register of its argument. */
    register m2c_ee_v4si zeros asm("a1") = pack(0.0f, 0.0f);
    register m2c_ee_v4si minusOne asm("a3") = pack(-1.0f, 0.0f);
    register m2c_ee_v4si one asm("a2") = pack(0.0f, 1.0f);
    m2c_ee_v4si up = __builtin_mips5900_ppacw(zeros, minusOne);
    m2c_ee_v4si target = __builtin_mips5900_ppacw(one, zeros);
    SceneCamera_lookAt(camera, __builtin_mips5900_ppacw(zeros, zeros), target, up, 0.0f);
    SceneCamera_setAngle(camera, 10.0f);
    SceneCamera_setWide(camera, 0);
    SceneCamera_update(camera);
    self->hasDirectional = false;
    self->ambient = makeVector(1.0f, 1.0f, 1.0f, 1.0f);
    self->light.color = self->light.direction = 0;
}
}
