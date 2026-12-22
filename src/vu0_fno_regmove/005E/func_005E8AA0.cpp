/* matching device: -fno-regmove keeps the chosen clip in a variable of its own until it is played. */
#include "common.h"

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

struct Placement {
    u128 position;
    u8 pad10[0x60];
};

struct Trigger {
    const char *vt;
    u8 pad4[0x2C];
    u128 position;        /* 0x030 */
    u8 pad40[0x18];
    const char *sensorVt; /* 0x058 */
    bool sensorOn;        /* 0x05C */
    s32 sensorFirst;      /* 0x060 */
    s32 sensorSecond;     /* 0x064 */
    f32 sensorTime;       /* 0x068 */
    bool sensorRunning;   /* 0x06C */
    Model *firstModel;    /* 0x070 */
    Name onClip;          /* 0x080 */
    Name offClip;         /* 0x0A0 */
    Matrix matrix;        /* 0x0C0 */
    u8 pad100[4];
    f32 clipLength;       /* 0x104 */
    bool clipEnded;       /* 0x108 */
    s32 state;            /* 0x10C: 2 while on, 1 while off */
    Model *secondModel;   /* 0x110 */
    bool visible;         /* 0x114 */
    s32 field118;         /* 0x118 */
    Placement placement;  /* 0x120 */
    Name name;            /* 0x190 */
    Name onEvent;         /* 0x1B0 */
    Name offEvent;        /* 0x1D0 */
    s32 field1F0;         /* 0x1F0 */
    u8 list[8];           /* 0x1F4 */
    bool field1FC;        /* 0x1FC */
    f32 timer;            /* 0x200 */
    bool cube;            /* 0x204 */
    u128 cubeSize;        /* 0x210 */
    u128 cubeOffset;      /* 0x220 */
};

extern "C" {
extern const char D_006B5830[]; /* the object's virtual table */
extern const char D_006B5868[]; /* the sensor's virtual table */
extern const Name D_00719600;   /* "default": model set of the first model */
extern const Name D_00719620;   /* "default": model set of the second model */
void func_0020AE70(Trigger *, const char *, s32, const Name *, s32);
void func_00441F40(Matrix *);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, u128);
void func_00379864(Placement *);
void func_0037D5C0(void *);
void ***func_00281870();
s32 func_0028197C(void ***, const Name *);
Model *func_0027F8CC(s32, const Name *, const Matrix *, s32);
s32 func_00267F8C(Model *, const Matrix *);
void func_0023C3D8(Animation *, const Name *);
f32 func_0023CAE8(Animation *, s32);
void func_0023C898(Animation *, f32);
void **func_0023F4A0();
s32 func_0023F6C4(void **, const Name *, Model *);
void **func_002410F8();
/* matching device: the name and the model are passed too; the definition does not name those arguments. */
void func_00241200(void **, const Name *, Model *);
void func_0037C384(Trigger *);
/* matching device: the flag is declared bool here; the definition returns it as u8. */
bool func_0037BBAC(const char *);
f32 func_0037B960(const char *, f32);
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
    func_00441F40(&m);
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
    func_00441F40(&m);
    return *func_00359E74(&m, rotation);
}

static inline void Multiply(Matrix *out, const Matrix &a, const Matrix &b)
{
    func_00441F40(out);
    func_00441F70(out, &a, &b);
}

/* The constructor of "MatTrigger", a switch with two models that plays one clip while it is on and one while off. */
extern "C" void func_005E8AA0(Trigger *self, const Name *name, const Name *firstModel, const Name *secondModel,
                              u128 position, u128 rotation, const Name *onClip, const Name *offClip, bool on,
                              bool visible, Name onEvent, Name offEvent, bool field1FC)
{
    /* matching device: the value of the "on" state is set before the first call and used after it. */
    s32 onState = 2;
    f32 zero = 0.0f;

    func_0020AE70(self, "MatTrigger", sizeof(Trigger), name, 5);
    s32 state = 1;
    if (on)
        state = onState;
    self->sensorFirst = self->sensorSecond = 9;
    self->sensorOn = on;
    self->onClip = *onClip;
    self->sensorTime = zero;
    self->sensorRunning = on;
    self->offClip = *offClip;
    self->vt = D_006B5830;
    self->sensorVt = D_006B5868;
    Multiply(&self->matrix, Translate(position), Rotate(rotation));
    self->visible = visible;
    self->field118 = 0;
    func_00379864(&self->placement);
    self->field1F0 = 0;
    func_0037D5C0(self->list);
    self->field1FC = field1FC;
    self->onEvent = onEvent;
    self->offEvent = offEvent;
    Name local = *name;
    self->position = position;
    self->placement.position = position;
    self->name = local;
    self->timer = zero;
    self->cube = false;
    self->cubeSize = (u128)vz;
    self->cubeOffset = (u128)vz;

    void ***sets = func_00281870();
    local = D_00719600;
    self->firstModel = func_0027F8CC(func_0028197C(sets, &local), firstModel, &self->matrix, 0);
    func_00267F8C(self->firstModel, &self->matrix);
    sets = func_00281870();
    local = D_00719620;
    self->secondModel = func_0027F8CC(func_0028197C(sets, &local), secondModel, &self->matrix, 0);
    func_00267F8C(self->secondModel, &self->matrix);

    Animation *animation = self->firstModel->animation;
    const Name *clip = on ? onClip : offClip;
    func_0023C3D8(animation, clip);
    self->clipLength = func_0023CAE8(animation, 0);
    func_0023C898(animation, self->clipLength);
    self->state = state;
    self->clipEnded = false;
    func_0023F6C4(func_0023F4A0(), firstModel, self->firstModel);
    func_0023F6C4(func_0023F4A0(), secondModel, self->secondModel);
    func_00241200(func_002410F8(), firstModel, self->firstModel);
    func_00241200(func_002410F8(), secondModel, self->secondModel);
    func_0037C384(self);
    self->cube = func_0037BBAC("sensor_cube");
    if (self->cube) {
        f32 x = func_0037B960("sensor_cube_x", 10.0f);
        f32 y = func_0037B960("sensor_cube_y", 10.0f);
        f32 z = func_0037B960("sensor_cube_z", 10.0f);
        self->cubeSize = MakeVec4(x, y, z, zero);
    }
}
