/* matching device: -mvu0-use-vf1-vf31 enables the VU translation moves. */
#include "game/entity/HangerEntity.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: vf0 supplies the basis vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Matrix {
    union { v4si r[4]; v4sf f[4]; };
};

extern "C" void Matrix_construct(Matrix *);

typedef simd::Octaword Name;

/* A state with a time. */
struct State {
    void *vt;
    u8 pad04[0x3C];
    f32 f40;
    u8 pad44[0xC];
};

extern "C" {
extern char D_00718800[], D_00718808[];
extern void *HangerEntity_vtable[], *HangerTrigger_vtable[], *Hanger_VWaitingForTouchState_vtable[];
extern Name D_007187E0;
void Entity_construct_base(HangerEntity *, const char *, u32, Name *, s32);
void Timer_set(f32 *, f32);
void MessagePipe_construct(s32 *);
s32 *getMotionTable();
s32 MotionTable_find(s32 *, Name *);
void *_Znwj(unsigned);
void I3dMotionHandle_construct(void *, s32);
u128 getPlayerPosition();
void ***getSceneManager();
s32 SceneManager_find(void ***, const Name &);
void *Scene_createModel(s32, Name *, Matrix *, s32);
s32 Model_setMatrix(void *, Matrix *);
void EntityStateMachineHandle_construct(s32 **, s32);
Name Octaword_fromText(const char *) throw();
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(s32 **, State *);
void **getShapeFiles();
s32 ShapeFiles_applyTo(void **, Name *, void *);
}

static inline void Translate(Matrix &out, Matrix &m, u128 pos)
{
    Matrix_construct(&m);
    /* matching device: reserve a fresh destination. The two moves define all four lanes. */
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)pos, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[1] = (v4si)r1;
    m.r[0] = r0;
    m.r[2] = r2;
    m.f[3] = w;
    out.r[0] = r0;
    out.r[1] = (v4si)r1;
    out.r[2] = r2;
    out.f[3] = w;
}

extern "C" void HangerEntity_construct(HangerEntity *self, HangerEntitySettings *p)
{
    Entity_construct_base(self, D_00718800, sizeof(HangerEntity), &p->name, 5);
    *(void ***)self = HangerEntity_vtable;
    self->settings = *p;
    Timer_set(&self->time, 0.0f);
    self->frames = 0;
    self->touched = false;
    self->distance = 0;
    self->left = vz;
    self->right = vz;
    self->touchOnBar = vz;
    self->touch = vz;
    self->trigger.vtable = (const TriggerPartMethods *)HangerTrigger_vtable;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = 0;
    self->trigger.next = false;
    self->started = false;
    MessagePipe_construct(self->messages);
    self->velocity = vz;
    self->heading = 3.14159274f;

    Matrix scratch, work;
    Matrix_construct(&scratch);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    /* matching device: interleave the two matrix writes in Y, W, Z, X order on the object. */
    *(volatile v4si *)&self->f200[1] = (v4si)r1;
    *(volatile v4si *)&scratch.r[1] = (v4si)r1;
    v4si r2;
    /* matching device: rotate X into Z after storing the scratch Y row. */
    asm("prot3w %0,%1" : "=r"(r2) : "r"(r0), "m"(scratch.r[1]));
    *(volatile v4si *)&self->f200[3] = (v4si)r3;
    *(volatile v4si *)&self->f200[2] = r2;
    *(volatile v4si *)&self->f200[0] = r0;
    *(volatile v4si *)&scratch.r[3] = (v4si)r3;
    *(volatile v4si *)&scratch.r[0] = r0;
    *(volatile v4si *)&scratch.r[2] = r2;
    Timer_set(&self->touchTime, 0);

    Matrix *dst = (Matrix *)self->history;
    for (int i = 2; i != -1; --i)
        Matrix_construct(dst++);
    self->historyFrame = 2;
    self->turn = 0;
    for (int i = 0; i < 3; ++i) {
        Matrix_construct(&work);
        v2di z = (v2di)(__int128_t)0;
        v2di w = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
        v2di y = __builtin_mips5900_pcpyud(w, z);
        v4si x = __builtin_mips5900_prot3w((v4si)y);
        v4si axisZ = __builtin_mips5900_prot3w(x);
        work.r[1] = (v4si)y;
        work.r[3] = (v4si)w;
        work.r[0] = x;
        work.r[2] = axisZ;
        scratch.r[0] = x;
        scratch.r[1] = (v4si)y;
        scratch.r[2] = axisZ;
        scratch.r[3] = (v4si)w;
        ((Matrix *)self->history)[i].r[1] = (v4si)y;
        ((Matrix *)self->history)[i].r[3] = (v4si)w;
        /* matching device: store Z before X on each pass. */
        *(volatile v4si *)&((Matrix *)self->history)[i].r[2] = axisZ;
        *(volatile v4si *)&((Matrix *)self->history)[i].r[0] = x;
    }
    self->playerPosition = vz;
    self->touchTime = 1000.0f;
    self->motionData = (void *)MotionTable_find(getMotionTable(), &self->settings.motion);
    void *handle = _Znwj(4);
    I3dMotionHandle_construct(handle, (s32)self->motionData);
    self->motion = (void **)handle;

    Name *pos = &self->settings.model;
    Translate(work, scratch, getPlayerPosition());
    void ***registry = getSceneManager();
    self->model = Scene_createModel(SceneManager_find(registry, Name(D_007187E0)), pos, &work, 0);
    Translate(work, scratch, getPlayerPosition());
    Model_setMatrix(self->model, &work);

    f32 temp;
    Timer_set(&temp, self->settings.time);
    /* matching device: load the scalar before resetting the vector and counter. */
    f32 value = *(volatile f32 *)&temp;
    *(volatile v4sf *)&self->origin = vz;
    *(volatile f32 *)&self->time = value;
    *(volatile s32 *)&self->speed = 0;

    s32 **list = (s32 **)_Znwj(4);
    EntityStateMachineHandle_construct(list, (s32)self);
    self->states = list;
    State *item = (State *)_Znwj(sizeof(State));
    EntityState_construct_base(item, Octaword_fromText(D_00718808));
    item->vt = Hanger_VWaitingForTouchState_vtable;
    Timer_set(&item->f40, 0);
    EntityStateMachine_change((s32 **)self->states, item);
    if (!self->settings.boxed)
        ShapeFiles_applyTo(getShapeFiles(), pos, self->model);
}
