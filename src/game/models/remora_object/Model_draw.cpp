/*
 * Moves Model::time on, and then, if the model is shown: leaves it out when the camera does not see it, takes the
 * level of detail for its distance (none: nothing is drawn), and queues it with its overrides. What hangs on it is
 * only drawn together with the finest level.
 *
 * The function is in a file of its own because it does not match in remora_object.cpp yet. The classes: include/game/models/remora_object.h.
 */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

struct Vec4;

/* A lane reference: the source writes v[i] and reads it as a float. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    Vec v;
    Vec4() {}
    Vec4(Vec a) : v(a) {}
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->v));
    f32 f;
    /* matching device: transfer the selected low word. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: extract the low word without converting its float bits. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

struct Matrix {
    Vec4 x, y, z, w;
    Matrix() throw();
    Matrix(const Matrix &m) { x = m[0]; y = m[1]; z = m[2]; w = m[3]; }
    const Vec4 &operator[](s32 i) const { return (&x)[i]; }
};

/* Transform by all four rows, or take w as 1 for a point. */
static inline Vec transform(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m[0].v, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, m[1].v, v, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, m[2].v, v, 4, a);
    return __builtin_mips5900_vmaddbc(15, a, m[3].v, v, 8, a);
}

static inline Vec transformPoint(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m[0].v, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, m[1].v, v, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, m[2].v, v, 4, a);
    return __builtin_mips5900_vmaddbc(15, a, m[3].v, unit, 8, a);
}

static inline f32 length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(low(d));
}

struct Animator { u8 unknown_00[0xC]; s32 motionCount; };
struct Level { s32 unknown_00; void *data; u8 unknown_8[0x28]; f32 nearest, farthest; u8 unknown_38[0x48]; };
struct ModelOverrides;
struct RemoraObject;
struct RenderContext;
struct RenderView { u8 unknown_00[0xE0]; Matrix view; };
/* The times that go to the graphics library with a model; the bits of mask say which ones are given. */
struct RenderTimes {
    s32 mask;
    f32 time[5];
};
struct Model {
    u8 unknown_0[0x28];
    s32 format;
    u8 unknown_2C[4];
    u8 shown, unknown_31, culls, unknown_33;
    u8 unknown_34[8];
    Level *levels;
    s32 levelCount;
    u8 unknown_44[0xC];
    Matrix matrix;
    u8 unknown_90[0x30];
    Vec sphere;
    u8 unknown_D0[0x20];
    f32 time, rate;
    s32 playMode;
    Animator *animator;
    u8 unknown_100[0xC];
    void *attached;
    ModelOverrides *overrides;
};

extern "C" {
extern f32 game_pictureTime;
extern void *i3dRender;
extern bool playDemo_hidesModels;
f32 Animator_play(Animator *);
s32 Animator_getMotionId(Animator *, s32);
f32 Animator_getLength(Animator *, s32);
void *Animator_getLodMtxArray(Animator *, s32);
s32 RemoraObject_draw(void *, RenderContext *, bool);
void *Model_getOverrides(Model *);
s32 ModelOverrides_changesData(void *);
void ModelOverrides_apply(void *, void *, s32);
void ModelOverrides_restore(void *, void *);
void ModelOverrides_turnBillboards(void *, Animator *, RenderContext *);
s32 Model_hasBillboards(Model *);
Matrix Model_getDrawMatrix(Model *, bool);
void Matrix_splitScale(Matrix *, Vec4 *, const Matrix *);
u32 I3dRender_getFreeMemory(void *);
s32 i3d_drawModel(RenderContext *, void *, void *, Matrix *, RenderTimes *);
RenderView *RenderContext_getCamera(RenderContext *);
s32 I3dPreparedCamera_testSphere(RenderView *, Vec *, f32 *, f32);
bool Model_draw(Model *self, RenderContext *context, bool usesDrawScale, f32 detailScale);
}

bool Model_draw(Model *self, RenderContext *context, bool usesDrawScale, f32 detailScale)
{
    Animator_play(self->animator);
    if (Animator_getMotionId(self->animator, 0) >= 0)
        Animator_getLength(self->animator, 0);
    switch (self->playMode) {
    case 0:
        break;
    case 1:
        self->time += game_pictureTime * self->rate;
        break;
    }
#ifdef VERSION_SCPS_15096
    if (!self->shown)
#else
    if (!self->shown || playDemo_hidesModels)
#endif
        return false;

    s32 level = 0;
    if (!self->format) {
        level = -1;
        Vec center = transformPoint(self->matrix, self->sphere);
        RenderView *camera = RenderContext_getCamera(context);
        if (self->culls || self->animator->motionCount <= 0) {
            f32 largest = 0.0f;
            Matrix rotation;
            Vec4 size;
            Vec4 *scale = &size;
            Matrix_splitScale(&rotation, scale, &self->matrix);
            if (largest < (*scale)[0])
                largest = (*scale)[0];
            if (largest < (*scale)[1])
                largest = (*scale)[1];
            if (largest < (*scale)[2])
                largest = (*scale)[2];
            Vec4 bounds;
            bounds.v = self->sphere;
            f32 radius = bounds[3] * largest;
            if (!I3dPreparedCamera_testSphere(RenderContext_getCamera(context), &center, 0, radius))
                return true;
        }
        Matrix view(camera->view);
        f32 distance = length(transform(view, center)) / detailScale;
        for (s32 i = 0; i < self->levelCount; i++) {
            Level *entry = &self->levels[i];
            if (entry->nearest <= distance && distance <= entry->farthest) {
                level = i;
                break;
            }
        }
        if (level < 0)
            return true;
        void *changed = 0;
        if (self->overrides) {
            if (ModelOverrides_changesData(Model_getOverrides(self))) {
                Level *entry = self->levels + level;
                changed = entry->data;
                ModelOverrides_apply(Model_getOverrides(self), changed, level);
            }
            if (Model_hasBillboards(self))
                ModelOverrides_turnBillboards(Model_getOverrides(self), self->animator, context);
        }
        if (I3dRender_getFreeMemory(i3dRender) <= 0x3FFFF)
            return true;
        RenderTimes times;
        times.mask = 0x1F;
        f32 time = self->time;
        times.time[0] = time;
        times.time[2] = time;
        times.time[1] = time;
        times.time[4] = time;
        times.time[3] = time;
        Matrix matrix = Model_getDrawMatrix(self, usesDrawScale);
        Level *entry = self->levels + level;
        void *drawn = entry->data;
        i3d_drawModel(context, drawn, Animator_getLodMtxArray(self->animator, level), &matrix, &times);
        if (changed)
            ModelOverrides_restore(Model_getOverrides(self), changed);
    }
    if (level == 0 && self->attached)
        RemoraObject_draw(self->attached, context, usesDrawScale);
    return true;
}
