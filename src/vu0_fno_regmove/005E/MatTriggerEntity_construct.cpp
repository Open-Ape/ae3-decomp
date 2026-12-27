/* matching device: -fno-regmove keeps the chosen clip in a variable of its own until it is played. */
#include "game/entity/MatTriggerEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Name {
    u64 word[4];
} __attribute__((aligned(16)));

struct Matrix {
    u128 x, y, z, w;
};

struct Animation;

struct Model {
    u8 pad0[0xFC];
    Animation *animation; /* 0x0FC */
};

extern "C" {
extern const char MatTriggerEntity_vtable[]; /* the object's virtual table */
extern const char MatTriggerPart_vtable[]; /* the sensor's virtual table */
extern const Name D_00719600;   /* "default": model set of the first model */
extern const Name D_00719620;   /* "default": model set of the second model */
void Entity_construct_base(MatTriggerEntity *, const char *, s32, const Name *, s32);
void Matrix_construct(Matrix *);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, u128);
void EntityTransform_construct(MatTriggerEntityTransform *);
void MessagePipe_construct(void *);
void ***getSceneManager();
s32 SceneManager_find(void ***, const Name *);
Model *Scene_createModel(s32, const Name *, const Matrix *, s32);
s32 Model_setMatrix(Model *, const Matrix *);
void Animator_setMotionByName(Animation *, const Name *);
f32 Animator_getLength(Animation *, s32);
void Animator_setFirstTime(Animation *, f32);
void **getShapeFiles();
s32 ShapeFiles_applyTo(void **, const Name *, Model *);
void **getCollisionMeshes();
/* matching device: the name and the model are passed too; the definition does not name those arguments. */
void CollisionMeshes_attachTo(void **, const Name *, Model *);
void luaParam_setNamespaceFromEntity(MatTriggerEntity *);
/* matching device: the flag is declared bool here; the definition returns it as u8. */
bool luaParam_getFlag(const char *);
f32 luaParam_getNumber(const char *, f32);
}

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the low two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the high two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline Matrix Translate(u128 position)
{
    Matrix m;
    Matrix_construct(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)position, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di zero = (v2di)(__int128_t)0;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di y = __builtin_mips5900_pcpyud(last, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    m.w = (u128)w;
    m.x = (u128)x;
    m.y = (u128)y;
    m.z = (u128)z;
    /* matching device: return a copy, so that the rows are stored twice. */
    return Matrix(m);
}

static inline Matrix Rotate(u128 rotation)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, rotation);
}

static inline void Multiply(Matrix *out, const Matrix &a, const Matrix &b)
{
    Matrix_construct(out);
    Matrix_multiply(out, &a, &b);
}

/* The constructor of "MatTrigger", a switch with two models that plays one clip while it is on and one while off. */
extern "C" void MatTriggerEntity_construct(MatTriggerEntity *self, const Name *name, const Name *firstModel, const Name *secondModel,
                              u128 position, u128 rotation, const Name *onClip, const Name *offClip, bool on,
                              bool once, Name parent, Name parentPoint, bool vehicleOnly)
{
    /* matching device: the value of the "on" state is set before the first call and used after it. */
    s32 onState = 2;
    f32 zero = 0.0f;

    Entity_construct_base(self, "MatTrigger", sizeof(MatTriggerEntity), name, 5);
    s32 state = 1;
    if (on)
        state = onState;
    self->trigger.f08 = self->trigger.f0C = 9;
    self->trigger.on = on;
    (Name &)self->animationOn = *onClip;
    self->trigger.value = zero;
    self->trigger.next = on;
    (Name &)self->animationOff = *offClip;
    *(const void **)self = MatTriggerEntity_vtable;
    self->trigger.vtable = (const TriggerPartMethods *)MatTriggerPart_vtable;
    Multiply((Matrix *)self->matrix, Translate(position), Rotate(rotation));
    self->once = once;
    self->updates = 0;
    EntityTransform_construct(&self->transform);
    self->touches = 0;
    MessagePipe_construct(self->messages);
    self->vehicleOnly = vehicleOnly;
    (Name &)self->parent = parent;
    (Name &)self->parentPoint = parentPoint;
    Name local = *name;
    self->position = position;
    self->transform.position = position;
    (Name &)self->ownName = local;
    self->time = zero;
    self->box = false;
    self->boxSize = vz;
    self->movement = vz;

    void ***sets = getSceneManager();
    local = D_00719600;
    self->model = Scene_createModel(SceneManager_find(sets, &local), firstModel, (Matrix *)self->matrix, 0);
    Model_setMatrix((Model *)self->model, (Matrix *)self->matrix);
    sets = getSceneManager();
    local = D_00719620;
    self->secondModel = Scene_createModel(SceneManager_find(sets, &local), secondModel, (Matrix *)self->matrix, 0);
    Model_setMatrix((Model *)self->secondModel, (Matrix *)self->matrix);

    Animation *animation = ((Model *)self->model)->animation;
    const Name *clip = on ? onClip : offClip;
    Animator_setMotionByName(animation, clip);
    self->animationTime = Animator_getLength(animation, 0);
    Animator_setFirstTime(animation, self->animationTime);
    self->side = state;
    self->touched = false;
    ShapeFiles_applyTo(getShapeFiles(), firstModel, (Model *)self->model);
    ShapeFiles_applyTo(getShapeFiles(), secondModel, (Model *)self->secondModel);
    CollisionMeshes_attachTo(getCollisionMeshes(), firstModel, (Model *)self->model);
    CollisionMeshes_attachTo(getCollisionMeshes(), secondModel, (Model *)self->secondModel);
    luaParam_setNamespaceFromEntity(self);
    self->box = luaParam_getFlag("sensor_cube");
    if (self->box) {
        f32 x = luaParam_getNumber("sensor_cube_x", 10.0f);
        f32 y = luaParam_getNumber("sensor_cube_y", 10.0f);
        f32 z = luaParam_getNumber("sensor_cube_z", 10.0f);
        self->boxSize = MakeVec4(x, y, z, zero);
    }
}
