/* Constructor body of an animated actor: copies its parameters, creates its model, fader and event list, starts the
   first clip and places the actor from the first pose. Names and layouts are inferred. */
#include "game/entity/DraggableEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
typedef m2c_ee_v2di Pair;
typedef m2c_ee_v4si Words;
/* matching device: vf0 supplies the basis vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* A 32-byte name string. */
struct Name {
    char text[32];
    /* matching device: clear the name through vector stores so the following test stays behind them. */
    Name() { ((Words *)this)[0] = (Words)(s128)0; ((Words *)this)[1] = (Words)(s128)0; }
} __attribute__((aligned(16)));

static inline bool Eq128(s128 a, s128 b)
{
    u64 lanes = equalWords(a, b);
    u64 test;
    /* matching device: invert the comparison as its own step, so that it is not folded into the zero test. */
    asm("nor %0,$0,%1" : "=r"(test) : "r"(lanes));
    test = test < 1;
    s32 equal;
    /* matching device: emits nothing; reads the flag as a 32-bit value without a sign extension. */
    asm("" : "=r"(equal) : "0"(test));
    return equal;
}

struct Matrix;
extern "C" Matrix *Matrix_construct(Matrix *);
struct Matrix {
    s128 row[4];
    Matrix() {}
};

/* Layouts are inferred from the parameter copy, the allocation sizes and the callees. */
static inline bool IsEmpty(const s128 &first, const s128 &second, const Name &)
{
    return Eq128(first, 0) && Eq128(second, 0);
}
struct Skeleton;
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };
struct PathState { const void *vt; u8 pad4[0x3C]; f32 timer; u8 pad44[0xC]; };
struct Pose { s128 position; f32 x, y, z, w, scale[4]; };
struct Clip {
    virtual void f00();
    virtual void Release();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual f32 Length();
    virtual void Sample(Pose *, f32, s32);
};
struct Handle {
    Clip *clip;
    ~Handle() { if (clip) clip->Release(); }
};
struct Target {
    s128 position, direction;
    union { Model *model; s128 raw; };
};

extern "C" {
extern const char D_00717E00[], D_00717E10[], D_00717E18[], D_00717E20[];
extern const char DraggableEntity_vtable[], DraggableTrigger_vtable[], VFix_vtable[], Draggable_VWaitingIdle_vtable[];
/* matching device: names, matrices and vectors are declared with the layouts of this file. Some definitions use other
   type names, a plain address or a word for the same argument. */
void Entity_construct_base(DraggableEntity *, const char *, u32, const Name *, s32);
void Timer_set(f32 *, f32);
void *getSceneManager();
Name Octaword_fromText(const char *) throw();
s32 SceneManager_find(void *, const Name &);
Model *Scene_createModel(s32, const Name *, const Matrix *, s32);
/* matching device: the definition takes the names by value; here they go by reference, since by value they would be
   copied a second time. */
void PathMotion_construct(void *, const Name &, const Name &, const Name &, f32);
void RequestFlag_construct(void *, s32);
void EntityTransform_construct(void *);
void Animator_setMotionByName(Skeleton *, const Name *);
void *getMotionTable();
s32 MotionTable_find(void *, const Name *);
void *getShapeFiles();
s32 ShapeFiles_applyTo(void *, const Name *, Model *);
void *getCollisionMeshes();
/* matching device: the definition uses only the first argument. */
void CollisionMeshes_attachTo(void *, const Name *, Model *);
void *_Znwj(unsigned);
void _ZdlPv(void *);
void EntityStateMachineHandle_construct(s32 **, DraggableEntity *);
s32 flags_getInStage(void *);
void I3dMotionHandle_construct(Handle *, s32);
s128 DraggableEntity_placeOnPath(DraggableEntity *, f32);
/* matching device: the definition is a constructor that takes the name by value. */
void EntityState_construct_base(PathState *, const Name &);
void EntityStateMachine_change(s32 **, PathState *);
void I3dMotionHandle_destruct(Handle *);
s128 simd_Vector_make(f32, f32, f32, f32);
Matrix *Matrix_makeTranslation(Matrix *, s128);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void DraggableEntity_construct(DraggableEntity *self, const DraggableEntitySettings *p);
}

/* The rows of an identity matrix. */
static inline void IdentityRows(s128 zero, s128 &x, s128 &y, s128 &z, s128 &w)
{
    w = m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit));
    y = m2c_ee_pcpyud(w, zero);
    x = m2c_ee_prot3w(y);
    z = m2c_ee_prot3w(x);
}

#define SET_ROWS(m) do { (m)[1] = y; (m)[3] = w; (m)[0] = x; (m)[2] = z; } while (0)
#define COPY_ROWS(m) do { (m)[0] = x; (m)[1] = y; (m)[2] = z; (m)[3] = w; } while (0)

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack each pair of float lanes separately. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline f32 ClipLength(DraggableEntity *self)
{
    Handle *handle = (Handle *)::operator new(sizeof(Handle));
    I3dMotionHandle_construct(handle, self->pathId);
    f32 length = handle->clip->Length();
    delete handle;
    return length;
}

void DraggableEntity_construct(DraggableEntity *self, const DraggableEntitySettings *p)
{
    /* The original stores this vector without setting it first. */
    Vec direction;
    Entity_construct_base(self, D_00717E00, sizeof(DraggableEntity), (const Name *)&p->name, 5);
    *(const void **)self = DraggableEntity_vtable;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = 0;
    self->trigger.next = false;
    self->trigger.vtable = (const TriggerPartMethods *)DraggableTrigger_vtable;
    self->settings = *p;
    Matrix a, b;
    Matrix *scratch = &b;
    Pair zero = (Pair)(s128)0;
    {
        Matrix_construct(scratch);
        /* matching device: both matrices are filled row by row, in the order of the original stores. */
        const Pair w = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
        const Pair y = __builtin_mips5900_pcpyud(w, zero);
        (Pair &)b.row[3] = w;
        const Words x = __builtin_mips5900_prot3w((Words)y);
        (Pair &)b.row[1] = y;
        (Words &)a.row[0] = x;
        (Words &)b.row[0] = x;
        const Words z = __builtin_mips5900_prot3w(x);
        (Pair &)a.row[3] = w;
        (Words &)b.row[2] = z;
        (Pair &)a.row[1] = y;
        (Words &)a.row[2] = z;
    }
    void *registry = getSceneManager();
    self->marker.model = self->model =
        Scene_createModel(SceneManager_find(registry, Octaword_fromText(D_00717E10)), (const Name *)&p->model, &a, 0);
    s128 origin = Pack(0.0f, 0.0f, 0.0f, 1.0f);
    self->marker.axis = Pack(0.0f, 0.0f, 1.0f, 0.0f);
    self->marker.position = origin;
    Timer_set(&self->time, 0.0f);
    Timer_set(&self->f198, 1000.0f);
    Matrix_construct((Matrix *)self->world);
    /* matching device: 64 unused stack bytes, then the scale name. Its address is taken before the calls below, which
       moves one address computation in the first matrix block. */
    u8 spare[96] __attribute__((aligned(16)));
    Name *scale = (Name *)(spare + 64);
    Matrix_construct((Matrix *)self->drag);
    Timer_set(&self->dragTime, 0.0f);
    {
        Name empty;
        *scale = *(const Name *)&p->tripBehavior;
        Name start = *(const Name *)&p->path;
        PathMotion_construct(self->path, *scale, start, empty, p->startTime);
    }
    RequestFlag_construct(&self->f260, 0);
    EntityTransform_construct(&self->transform);
    Timer_set(&self->f300, 0.0f);
    Timer_set(&self->f304, 0.0f);
    Timer_set(&self->f308, 0.0f);
    self->f30C = false;
    self->f310 = 0;
    Timer_set(&self->groundDistance, 0.0f);
    {
        Matrix_construct(scratch);
        const Name *animation = (const Name *)&self->settings.animation;
        s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
        s128 y = m2c_ee_pcpyud(w, 0);
        s128 x = m2c_ee_prot3w(y);
        s128 z = m2c_ee_prot3w(x);
        b.row[1] = y;
        self->touched = false;
        self->fixed = false;
        self->frames = 0;
        b.row[3] = w;
        b.row[0] = x;
        b.row[2] = z;
        *(Matrix *)self->change = b;
        self->startGroundDistance = 0.0f;
        self->origin = origin;
        if (!IsEmpty((const s128 &)self->settings.animation.lo, (const s128 &)self->settings.animation.hi, Name()))
            Animator_setMotionByName(((Model *)self->model)->skeleton, animation);
    }
    {
        Target target;
        target.position = origin;
        target.direction = (s128)direction;
        target.model = (Model *)self->model;
        *(Target *)&self->marker = target;
    }
    self->pathId = MotionTable_find(getMotionTable(), (const Name *)&p->path);
    ShapeFiles_applyTo(getShapeFiles(), (const Name *)&p->model, (Model *)self->model);
    CollisionMeshes_attachTo(getCollisionMeshes(), (const Name *)&p->model, (Model *)self->model);
    {
        Matrix_construct(&a);
        s128 x, y, z, w;
        IdentityRows(0, x, y, z, w);
        SET_ROWS(a.row);
        COPY_ROWS(b.row);
        COPY_ROWS(((Matrix *)self->world)->row);
        COPY_ROWS(((Matrix *)self->drag)->row);
    }
    s32 **list = (s32 **)_Znwj(4);
    EntityStateMachineHandle_construct(list, self);
    self->states = (EntityStateMachine *)list;
    PathState *event;
    if (flags_getInStage(&self->name)) {
        self->fixed = true;
        f32 length;
        f32 *out = &length;
        Timer_set(out, 0.0f);
        *out = ClipLength(self);
        DraggableEntity_placeOnPath(self, length);
        event = (PathState *)_Znwj(sizeof(PathState));
        EntityState_construct_base(event, Octaword_fromText(D_00717E18));
        event->vt = VFix_vtable;
        Timer_set(&event->timer, 0.0f);
    } else {
        event = (PathState *)_Znwj(sizeof(PathState));
        EntityState_construct_base(event, Octaword_fromText(D_00717E20));
        event->vt = Draggable_VWaitingIdle_vtable;
        Timer_set(&event->timer, 0.0f);
    }
    EntityStateMachine_change((s32 **)self->states, event);
    s128 still = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
    self->playerPosition = still;
    f32 start;
    Timer_set(&start, 0.0f);
    f32 time = start;
    Handle *handle = (Handle *)_Znwj(sizeof(Handle));
    I3dMotionHandle_construct(handle, self->pathId);
    Pose pose;
    handle->clip->Sample(&pose, time, 0x111);
    I3dMotionHandle_destruct(handle);
    _ZdlPv(handle);
    /* matching device: the unused copy of the position is really stored. */
    volatile s128 saved;
    s128 position = pose.position;
    saved = position;
    s128 rotation = simd_Vector_make(pose.x, pose.y, pose.z, pose.w);
    Matrix c, d;
    Matrix_construct(&c);
    a = *Matrix_makeTranslation(&c, position);
    Matrix_construct(&d);
    c = *Matrix_fromQuaternion(&d, rotation);
    Matrix_construct(scratch);
    Matrix_multiply(scratch, &a, &c);
    self->position = self->origin = position;
    *(Matrix *)self->world = b;
    self->f310 = self->pathId;
    self->f320.quad = still;
}
