/*
 * The entity of the controller. These four functions are not in tutorial_controller.cpp because they need the option
 * -fforce-addr, which keeps the addresses of members in registers.
 */
#include "game/menus/tutorial_controller.h"
#include "m2c_ee_packed.h"
#include "mmi.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: a register that is always (0, 0, 0, 1). */
register v4sf origin asm("vf0");

struct Row { u128 bits; };
struct Matrix4 { Row rows[4]; };

/* The same matrix; it is copied with other instructions. */
struct Placement {
    v2di x, y, z;                       /* the axes */
    v4sf place;
    Placement() {}
    Placement(const Placement &m) { x = m.x; y = m.y; z = m.z; place = m.place; }
    Placement &operator=(const Placement &m) { x = m.x; y = m.y; z = m.z; place = m.place; return *this; }
    Placement &operator=(const Matrix4 &m) { *(Matrix4 *)this = m; return *this; }
};

extern "C" {
extern TutoControllerEntity *tutoController_instance;
extern simd::Octaword tutoController_wantedMotion;
extern u128 tutoController_startPlace, tutoController_place, tutoController_basicAngles;

void TutoControllerEntity_startMotion(TutoControllerEntity *self);

void Matrix_construct(Placement *);        /* sets the unit matrix */
void Matrix_multiply(void *product, const void *, const void *);
Matrix4 *Matrix_fromQuaternion(Placement *, u128 quaternion);       /* a turn as a matrix */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
u128 simd_Vector_with(u128, s32 index, f32);                   /* the vector with another x, y, z or w */
f32 simd_getX(u128);                /* x, y and z of a vector */
f32 simd_getY(u128);
f32 simd_getZ(u128);
u128 simd_withW(u128 xyz, f32 w);
u128 simd_multiplyQuaternions(u128, u128);         /* product of two quaternions */
f32 fastSin(f32);
f32 fastCos(f32);

void ValueInterface_reqDst(Track *, u128 target, f32 seconds);
void Animator_setFirstTime(void *motions, f32 time);                /* sets the time of the motion */
f32 Timer_get(f32 *);
}

static inline Matrix4 operator*(const Placement &a, const Matrix4 &b)
{
    Matrix4 product;
    Matrix_construct((Placement *)&product);
    Matrix_multiply(&product, &a, &b);
    return product;
}

/* The unit matrix with this place. */
static inline void setPlace(Placement &m, u128 place)
{
    v4sf row;
    row = __builtin_mips5900_vmove(7, (v4sf)place, row);
    row = __builtin_mips5900_vmove(8, origin, row);
    v2di zero = (v2di)(__int128_t)0;
    v2di one = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)origin));
    v2di y = __builtin_mips5900_pcpyud(one, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    m.place = (v4sf)row;
    m.x = (v2di)x;
    m.y = (v2di)y;
    m.z = (v2di)z;
}

/* The quaternion of a turn around an axis by twice this angle. */
static inline u128 turnAround(u128 axis, f32 half)
{
    f32 sine = fastSin(half);
    v4sf xyz = __builtin_mips5900_vmulf(15, (v4sf)axis, sine, __builtin_mips5900_vpromotef(sine));
    return simd_withW((u128)xyz, fastCos(half));
}

/* The quaternion of the angles around x, y and z. */
static inline u128 turnOf(u128 angles)
{
    u128 x = turnAround(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX(angles) * 0.5f);
    u128 y = turnAround(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(angles) * 0.5f);
    u128 z = turnAround(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ(angles) * 0.5f);
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

static inline Matrix4 matrixOf(u128 quaternion)
{
    Placement m;
    Matrix_construct(&m);
    return Matrix4(*Matrix_fromQuaternion(&m, quaternion));
}

/* ---- Constructor ----------------------------------------------------------------------------------------------------- */

typedef simd::Octaword Name;

/* matching device: the angles are read right after the matrix is reset, before the place is filled in. */
static inline Placement placeOf(u128 place, const u128 &nextAngles, u128 &angles)
{
    Placement m;
    Matrix_construct(&m);
    angles = nextAngles;
    setPlace(m, place);
    return Placement(m);
}

struct StringAllocator { char pad; } __attribute__((aligned(16)));
struct String { char *letters; } __attribute__((aligned(16)));

/* An empty name, or a copy. */
struct NewName {
    u128 lo, hi;
    NewName() { lo = 0; hi = 0; }
    NewName(const NewName &other) : lo(other.lo), hi(other.hi) {}
};

extern "C" {
extern const void *TutoControllerEntity_vtable[];
extern NewName D_006EF810;              /* "ui_3dpad" */
void Entity_construct_base(TutoControllerEntity *, const char *kind, s32 size, Name *name, s32);
void Timer_set(void *, f32);
/* matching device: a struct as an argument is passed by its address; these declarations save the copy that C++ would make. */
void setMotion(const NewName &) asm("tutoController_setMotion");
void turnTo(const NewName &) asm("tutoController_turnTo");
void string_constructWithCString(String *, const char *text, StringAllocator *);      /* constructor */
void string_destruct(String *);           /* destructor */
void allocator_destruct_Char(StringAllocator *);
void ControllerPoses_createHeader(ControllerPoses *, StringAllocator *unused);
void ControllerPoses_initHeader(ControllerPoses *);
u128 *ControllerPoses_at(ControllerPoses *, String *name);
ControllerModel *screenModels_create(const NewName &, Placement *);           /* makes a model */
void ValueInterface_construct(Track *, u128 value);                    /* constructor */
void TrackList_add(TrackList *, Track **);
void TutoControllerEntity_construct(TutoControllerEntity *self, Name *name, u8 *isClosed);
}

static inline s32 isZero(u128 value)
{
    s32 result;
    /* matching device: compare against the zero register and reduce the mask to 0 or 1. */
    asm("pceqw %0,%1,$0\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(value));
    return result;
}

static inline bool isEmpty(const Name &name) { return isZero(name.lo) && isZero(name.hi); }

/* The controller begins 25 units away from its place, along y, and needs 0.3 seconds to get there. */
void TutoControllerEntity_construct(TutoControllerEntity *self, Name *name, u8 *isClosed)
{
    f32 zero = 0.0f;
    f32 one = 1.0f;
    f32 tilt = -0.8168110251f;          /* 0.26 pi; the other angle of the poses is 0.28 pi */
    f32 half = 0.5f;
    v4sf unused[1]; /* matching device: the original reserves this slot. */
    StringAllocator a0;
    Entity_construct_base(self, "TutoControllerEntity", sizeof(TutoControllerEntity), name, 1);
    *(u128 *)&self->controllerName = name->lo;
    *(const void ***)self = TutoControllerEntity_vtable;
    self->controllerName.hi = name->hi;
    Placement *matrix = (Placement *)self->matrix;
    Matrix_construct(matrix);
    self->isClosed = isClosed;
    self->tracks.first = 0;
    self->motion.lo = 0;
    self->motion.hi = 0;
    self->tracks.last = 0;
    self->tracks.limit = 0;
    self->isLeaving = 0;
    Timer_set(&self->time, zero);
    self->canBeTurned = false;
    self->angles = origin;
    ControllerPoses_createHeader(&self->poses, &a0);
    TrackList *tracks = &self->tracks;
    self->poses.count = 0;
    ControllerPoses_initHeader(&self->poses);
    Track **place = &self->place;
    Track **turn = &self->turn;
    setMotion(NewName());
    turnTo(NewName());

    String s1;
    StringAllocator a1;
    String s2;
    StringAllocator a2;
    String s3;
    StringAllocator a3;
    string_constructWithCString(&s1, "rot_r1", &a1);
    u128 *right = ControllerPoses_at(&self->poses, &s1);
    *right = simd_Vector_make(tilt, -0.8796460032f, zero, one);
    string_destruct(&s1);
    string_constructWithCString(&s2, "rot_l1", &a2);
    u128 *left = ControllerPoses_at(&self->poses, &s2);
    *left = simd_Vector_make(tilt, 0.8796460032f, zero, one);
    string_destruct(&s2);
    allocator_destruct_Char(&a2);
    string_constructWithCString(&s3, "rot_reset", &a3);
    *(v4sf *)ControllerPoses_at(&self->poses, &s3) = origin;
    string_destruct(&s3);
    allocator_destruct_Char(&a3);

    u128 angles;
    *(Placement *)self->matrix =
        placeOf(tutoController_startPlace, tutoController_basicAngles, angles) * matrixOf(turnOf(angles));
    ControllerModel *model = screenModels_create(NewName(D_006EF810), matrix);
    self->model = model;
    model->isVisible = false;           /* until the first update */
    tutoController_instance = self;

    Track *track = (Track *)operator new(sizeof(Track));
    ValueInterface_construct(track, tutoController_startPlace);
    self->place = track;
    ValueInterface_reqDst(track, tutoController_place, 0.3f);
    TrackList_add(tracks, place);
    track = (Track *)operator new(sizeof(Track));
    ValueInterface_construct(track, (u128)origin);
    self->turn = track;
    TrackList_add(tracks, turn);
    if (!isEmpty(tutoController_wantedMotion))
        TutoControllerEntity_startMotion(self);
}

/* ---- Each frame ------------------------------------------------------------------------------------------------------ */

static inline Placement placeOf(u128 place)
{
    Placement m;
    Matrix_construct(&m);
    setPlace(m, place);
    return Placement(m);
}

static inline Matrix4 operator*(const Matrix4 &a, const Matrix4 &b)
{
    Matrix4 product;
    Matrix_construct((Placement *)&product);
    Matrix_multiply(&product, &a, &b);
    return product;
}

struct NoFunction {};
struct TrackPlace { Track **place; };

extern "C" {
NoFunction TrackList_preDraw(TrackPlace first, TrackPlace last, NoFunction);
s32 Model_setMatrix(ControllerModel *, const Placement *);    /* gives the model its matrix */
}

/* The model is turned by half a turn, then by hand, then to the pose, and moved to its place. */
extern "C" void TutoControllerEntity_preDraw(TutoControllerEntity *self)
{
    Placement *matrix = (Placement *)self->matrix;
    TrackPlace last = {self->tracks.last};
    TrackPlace first = {self->tracks.first};
    TrackList_preDraw(first, last, NoFunction());
    *(Placement *)self->matrix = placeOf((u128)self->place->value) * matrixOf(turnOf((u128)self->turn->value)) *
                                 matrixOf(turnOf((u128)self->angles)) * matrixOf(turnOf(tutoController_basicAngles));
    Model_setMatrix(self->model, matrix);
}

/* The two controllers, of which the second is used here (PadState and PAD_... in game/menus/parts.h, which cannot be included
 * together with game/entity.h). */
struct Pad {
    u8 first[0x18];
    u32 held;                           /* 0x18: the buttons of the second one */
};
enum { PAD_UP = 0x4, PAD_DOWN = 0x8, PAD_LEFT = 0x10, PAD_RIGHT = 0x20 };

extern "C" {
extern Pad pads_states;
s32 TrackList_update(Track **first, Track **last, s32);
void Timer_advance(f32 *, f32 frames);
f32 Animator_getLength(void *motions, s32 index);                /* length of a motion */
void Timer_wrap(f32 *time, f32 length);                  /* begins again at the end */
s32 ValueInterface_hasArrived(Track *);                                 /* is it at its target? */
void Entity_kill(Entity *);
}

struct Angles;

/* One number of a vector. */
struct Angle {
    Angles *const vector;
    const s32 i;
    Angle(Angles *vector_, s32 i_) : vector(vector_), i(i_) {}
    void operator=(f32 value) const;
    operator f32() const;
};

struct Angles {
    u128 bits;
    Angle operator[](s32 i) { return Angle(this, i); }
};

inline Angle::operator f32() const
{
    u128 shifted;
    /* matching device: preserve the three gaps before shifting the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(i * 4), "r"(vector->bits));
    f32 value;
    /* matching device: transfer the selected low word. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

inline void Angle::operator=(f32 value) const { vector->bits = simd_Vector_with(vector->bits, i, value); }

static inline bool hasNoLetters(const Name &name) { return EQ128_ZERO(name.lo) && EQ128_ZERO(name.hi); }
static inline s32 differs(const Name &a, const Name &b)
{
    bool same = EQ128(a.lo, b.lo) && EQ128(a.hi, b.hi);
    return !same;
}

/* matching device: where one number of a vector is. The function keeps four of them on the stack that nothing reads. */
struct AnglePlace { Angles *vector; int i; };

static inline f32 readY(const Angles &angles)
{
    u128 shifted;
    /* matching device: read the fixed Y lane without another component reference. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(4), "r"(angles.bits));
    f32 value;
    /* matching device: transfer the selected low word. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

static inline f32 readYAndPlace(Angles &angles, Angles *&place)
{
    /* matching device: keep the positive Y byte offset in t5. */
    register s32 offset asm("t5") = 4;
    Angles *address = &angles;

    /* matching device: shift the vector into t7 before extracting the low word. */
    register u128 shifted asm("t7");
    /* matching device: keep the shift after the input load. */
    asm volatile("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(offset), "r"(angles.bits));
    f32 value;
    /* matching device: transfer the selected low word and keep the pointer live. */
    asm("sll %0,%2,0" : "=r"(value), "+r"(address) : "r"(shifted));
    place = address;
    return value;
}

#define ANGLES (*(Angles *)&self->angles)

extern "C" void TutoControllerEntity_update(TutoControllerEntity *self)
{
    self->model->isVisible = true;
    Track **last = self->tracks.last;
    TrackList_update(self->tracks.first, last, 0);

    if (differs(self->motion, tutoController_wantedMotion))
        TutoControllerEntity_startMotion(self);
    if (!hasNoLetters(self->motion)) {
        void *motions = self->model->motions;
        if (motions) {
            Timer_advance(&self->time, 1.0f);
            Timer_wrap(&self->time, Animator_getLength(motions, 0));
            Animator_setFirstTime(motions, Timer_get(&self->time));
        }
    }

    switch (self->isLeaving) {
    case 0:
        if (*self->isClosed) {
            self->isLeaving = 1;
            ValueInterface_reqDst(self->place, tutoController_startPlace, 0.4f);
        }
        break;
    case 1:
        if (ValueInterface_hasArrived(self->place)) {
            Entity_kill(self);
            return;
        }
        break;
    }

    if (self->canBeTurned) {
        Pad *pad = &pads_states;
        /* matching device: form the pad base before taking the button address. */
        asm("" : "+r"(pad));
        u32 *held = &pad->held;
        const f32 step = 0.06283184886f;    /* a hundredth of a turn in each frame */
        /* matching device: retain separate read and write references for both Y updates. */
        AnglePlace readRight, writeRight, readLeft, writeLeft;
        /* matching device: share the Y index between the two branches. */
        register s32 y asm("t4") = 1;

        if (*held & PAD_RIGHT) {
            f32 value = readY(ANGLES);
            readRight.vector = &ANGLES;
            readRight.i = y;
            writeRight.vector = &ANGLES;
            writeRight.i = y;
            ANGLES.bits = simd_Vector_with(ANGLES.bits, 1, value - step);
        } else if (*held & PAD_LEFT) {
            Angles *place;
            f32 value = readYAndPlace(ANGLES, place);
            readLeft.vector = place;
            /* matching device: keep the pointer store ahead of the index. */
            ((volatile AnglePlace &)writeLeft).vector = place;
            ((volatile AnglePlace &)readLeft).i = y;
            writeLeft.i = y;
            ANGLES.bits = simd_Vector_with(ANGLES.bits, 1, value + step);
        }
        s32 isUp;
        /* matching device: retain the zero predicate for the opposite direction. */
        asm("sltu %0,$0,%1" : "=r"(isUp) : "r"(*held & PAD_UP));
        if (isUp)
            ANGLES[0] = (f32)ANGLES[0] - step;
        else if (*held & PAD_DOWN)
            ANGLES[0] = (f32)ANGLES[0] + step;
    }
}

extern "C" void Animator_setMotionByName(void *motions, const simd::Octaword *name);       /* starts a motion */

static inline s32 isZeroInSteps(u128 value)
{
    v4si equal = __builtin_mips5900_pceqw((v4si)value, (v4si)(u128)0);
    u64 bits = m2c_ee_ppach(0, (s128)equal);
    s64 inverted;
    s32 result;
    /* matching device: the last two instructions of emptyName (name_compare.h) as two statements, so that others can stand
     * between them. */
    asm("nor %0,$0,%1" : "=r"(inverted) : "r"(bits));
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inverted));
    return result;
}

static inline bool isEmptyInSteps(const simd::Octaword &name) { return isZeroInSteps(name.lo) && isZeroInSteps(name.hi); }

/* Starts the wanted motion at its beginning. An empty name leaves the model as it is. */
extern "C" void TutoControllerEntity_startMotion(TutoControllerEntity *self)
{
    void *motions = self->model->motions;
    if (motions) {
        self->time = 0.0f;
        self->motion = tutoController_wantedMotion;
        if (!isEmptyInSteps(self->motion)) {
            Animator_setMotionByName(motions, &self->motion);
            Animator_setFirstTime(motions, Timer_get(&self->time));
        }
    }
}
