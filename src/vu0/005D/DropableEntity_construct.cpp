/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
#include "game/entity/DropableEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
    /* matching device: clear the name through vector stores so the following test stays behind them. */
    Name() { *(v4si *)&q[0] = (v4si)(s128)0; *(v4si *)&q[1] = (v4si)(s128)0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Matrix;
extern "C" void Matrix_construct(Matrix *);
struct Matrix {
    s128 r[4];
    Matrix() { Matrix_construct(this); }
};
/* The copied blocks hold floats, so their copy may move across the quadword name loads. */
struct Sub { f32 data[28]; } __attribute__((aligned(16)));
struct FMatrix { f32 r[4][4]; } __attribute__((aligned(16)));
struct Extra { FMatrix m; Sub sub; };
struct Model { u8 pad[0xFC]; s32 fFC; };
struct Item;

extern "C" {
extern char D_00717FD0[], D_00717FE0[];
extern Name D_00717FB0;
extern void *DropableEntity_vtable[], *DropableTrigger_vtable[], *Dropable_VWaitingIdle_vtable[];
void Entity_construct_base(void *, const char *, u32, void *, s32);
void EntityTransform_constructFromName(Sub *, Name, s32) throw();
void EntityTransform_construct(Sub *);
void EntitySwitches_construct(Item **, int);
void MessagePipe_construct(void *);
const Matrix *EntityTransform_makeMatrix(Sub *);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void ***getSceneManager();
s32 SceneManager_find(void ***, const Name &);
Model *Scene_createModel(s32, Name *, const Matrix *, s32);
void Animator_setMotionByName(s32, Name *);
void **getShapeFiles();
s32 ShapeFiles_applyTo(void **, Name *, Model *);
void **getCollisionMeshes();
void CollisionMeshes_attachTo(s32 *, Name *, Model *);
Name Octaword_fromText(const char *);
void EntityStateMachineHandle_construct(s32 **, s32);
void EntityState_construct_base(void **, const Name &);
void EntityStateMachine_change(s32 **, void **);
void DropableEntity_construct(DropableEntity *, DropableEntitySettings *, Extra *);
}

/* matching device: the empty name is only built; both halves are compared with zero through vector loads. */
static inline bool hasNoAnimation(const DropableEntitySettings *p, const Name &)
{
    return emptyName((s128)(const v4si &)p->animation.lo) && emptyName((s128)(const v4si &)p->animation.hi);
}

static inline Matrix Identity()
{
    Matrix m;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vz));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.r[1] = y;
    m.r[3] = w;
    m.r[0] = x;
    m.r[2] = z;
    return m;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

void DropableEntity_construct(DropableEntity *self, DropableEntitySettings *p, Extra *extra)
{
    Entity_construct_base(self, D_00717FD0, 0x430, &p->name, 5);
    *(void **)self = DropableEntity_vtable;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = 0;
    self->trigger.next = false;
    self->trigger.vtable = (const TriggerPartMethods *)DropableTrigger_vtable;
    self->settings = *p;
    *(Extra *)self->base = *extra;
    {
        /* matching device: reserve the two quadwords below the name argument. */
        v4si scratch[2];
        EntityTransform_constructFromName((Sub *)&self->transform, *(Name *)&p->place, 1);
    }
    EntityTransform_construct((Sub *)&self->f2E0);
    EntityTransform_construct((Sub *)&self->local);
    self->touched = false;
    self->hit = false;
    self->plays = false;
    *(Matrix *)self->drag = Identity();
    self->f418 = false;
    EntitySwitches_construct((Item **)&self->visibility, (int)self);
    MessagePipe_construct(self->messages);
    Matrix m = *(const Matrix *)self->base * *EntityTransform_makeMatrix((Sub *)&self->carried);
    Name *model = (Name *)&p->model;
    void ***mgr = getSceneManager();
    s32 h = SceneManager_find(mgr, Name(D_00717FB0));
    self->model = Scene_createModel(h, model, &m, 0);
    Name *animation = (Name *)&p->animation;
    if (!hasNoAnimation(p, Name())) {
        Animator_setMotionByName(((Model *)self->model)->fFC, animation);
    }
    ShapeFiles_applyTo(getShapeFiles(), model, (Model *)self->model);
    CollisionMeshes_attachTo((s32 *)getCollisionMeshes(), model, (Model *)self->model);
    s32 **owner = new s32 *;
    EntityStateMachineHandle_construct(owner, (s32)self);
    self->states = (EntityStateMachine *)owner;
    void **a = (void **)::operator new(0x40);
    EntityState_construct_base(a, Octaword_fromText(D_00717FE0));
    *a = Dropable_VWaitingIdle_vtable;
    EntityStateMachine_change((s32 **)self->states, a);
}
