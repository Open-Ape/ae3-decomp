#ifndef VEHICLE_CTOR
/* The base and complete constructors of the vehicle share a body.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant W axis. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
/* matching device: a name copied as two float vectors, which later accesses do not cross. */
struct VecName { Vec lo, hi; };
struct RawMatrix { v4si x, y, z, w; };
struct Matrix;
extern "C" void Matrix_construct(Matrix *);
struct Matrix {
    s128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct VehicleEntity;
struct Params { u8 pad0[0x20]; bool raised; };
struct Actor { u8 pad0[0x20]; Vec pos; s128 rotation; };
struct Model { u8 pad0[0xFC]; s32 parts; };
struct Camera {
    void *vt;
    u8 pad4[0x88];
    void *listener;
    u8 pad90[4];
    VehicleEntity *owner;
    bool active;
    u8 pad99[0x27];
};
struct Pair { s16 a, b; };
struct Effect { Name name; bool active; s32 handle; u8 pad28[8]; };

/* Layout inferred from the constructor calls and stores. */
struct VehicleEntity {
    void *vt;
    u8 pad4[0x79C];
    u8 sound[0x20];
    s128 rotation;
    Vec pos;
    u8 pad7E0[0xE4];
    f32 speed;
    u8 pad8C8[8];
    s128 spheres[5];
    s128 axis;
    RawMatrix first, second;
    bool flags[6];
    u8 pad9B6[2];
    f32 field9B8;
    u8 pad9BC[4];
    s128 planes[6];
    Model *model;
    bool active;
    s32 state;
    f32 fieldA2C, fieldA30, fieldA34, fieldA38;
    u8 fieldA3C[0x34];
    bool fieldA70;
    s128 originA80, originA90;
    RawMatrix pose;
    void *listenerVt;
    VehicleEntity *listenerOwner;
    u8 padAE8[8];
    Vec corners[4];
    u8 padB30[0x50];
    Camera *camera;
    s32 fieldB84, fieldB88, fieldB8C;
    u8 padB90[4];
    s32 leftJet, rightJet;
    bool fieldB9C;
    Name nameBA0, nameBC0;
    s16 indexBE0[4];
    Name nameBF0;
    s16 indexC10[4];
    Name nameC20;
    s16 indexC40[4];
    Name nameC50;
    Pair pairsC70[4];
    Name nameC80;
    Pair pairsCA0[4];
    bool fieldCB0;
    s128 pointCC0;
    Name nameCD0;
    s16 firstIndex, lastIndex;
    Effect brake, moveLow, moveHigh;
    u8 padD90[0x10];
};

extern "C" {
extern Name D_0071E690, D_0071E6B0, D_0071E6D0, D_0071E6F0, D_0071E710;
extern Name D_0071E730, D_0071E750, D_0071E770;
extern char D_0071E790[], D_0071E7A8[], D_0071E7B8[], D_0071E7D0[];
extern char D_0071E7E8[], D_0071E800[], D_0071E818[], D_0071E828[];
extern char D_0071E830[], D_0071E840[], D_0071E850[];
extern char VehicleEntity_car_vtable[], CarCameraTarget_vtable[], CarCamera_vtable[];
extern s32 stagePlaceholders;
void VehicleEntity_construct_base(VehicleEntity *, Params *, u32, const Name &, s32);
void RigidBody_construct(void *);
void LayoutSet_construct(void *);
void CarLapTimer_construct(void *);
void SkidMark_construct(s32 *, s32);
void Octaword_fromText(Name *, const char *);
void RigidBody_setBoxMass(void *, f32, f32, f32, f32);
void *getSceneManager(void);
/* matching device: the result is passed on as a pointer here; the definition returns s32. */
void *SceneManager_getFirst(void *);
Model *Scene_createModel(void *, const Name &, const RawMatrix &, s32);
/* matching device: the name is passed by reference here; the definition takes integers. */
void Animator_setMotionByName(s32, const Name &);
void *getCollisionMeshes(void);
/* matching device: the name and model are passed here; the definition takes one argument. */
void CollisionMeshes_attachTo(void *, const Name &, Model *);
void *getShapeFiles(void);
/* matching device: the result is unused and the arguments are pointers here; the definition uses integers and returns s32. */
void ShapeFiles_applyTo(void *, const Name &, Model *);
void VehicleSound_setSound(void *, const Name &, bool);
void *VehicleEntitySettings_getSpawnName(Params *);
/* matching device: the object id or name is passed as a second argument here; the definition takes one. */
Actor *PlaceholderTable_find(s32, const void *);
/* matching device: the vector is passed as floats here; the definition takes an integer quadword. */
void VehicleWarpIn_start(void *, Vec);
/* matching device: the rotation is passed as an integer quadword here; the definition takes floats and returns the matrix. */
void Matrix_fromQuaternion(Matrix *, s128);
/* matching device: the result is unused and declared void here; the definition returns s32. */
void Model_setMatrix(Model *, Matrix *);
void *Model_getMarks(Model *);
s32 LocatorSet_findText(void *, const char *);
f32 vehicle_speedFromKmh(f32);
void Camera_construct_base(Camera *, const Name &);
/* matching device: the camera is passed as a pointer here; the definition takes an integer. */
void cameras_add(Camera *);
/* matching device: the result is unused and declared void here; the definition returns the matrix. */
void Placeholder_getMatrix(RawMatrix *, Actor *);
s128 simd_Vector_make(f32, f32, f32, f32);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline Vec transform(const RawMatrix &m, s128 p)
{
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.x, (Vec)p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, (Vec)p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, (Vec)p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (Vec)m.w, (Vec)p, 8, o);
    return o;
}

/* matching device: preserve the order of independent stores. */
#define ORDER() asm volatile("")

/* matching device: hide a value from constant propagation. */
#define OPAQUE(value) asm("" : "+r"(value))

/* matching device: copy a value into a separate variable. */
#define COPY(to, from) asm("" : "=r"(to) : "0"(from))

/* matching device: these two row steps write separate registers. ROTATE is prot3w and UPPER is pcpyud. */
#define ROTATE(to, from) asm("prot3w %0,%1" : "=r"(to) : "r"(from))
#define UPPER(to, hi, lo) asm("pcpyud %0,%1,%2" : "=r"(to) : "r"(hi), "r"(lo))

/* matching device: each pack takes the even words of its low input followed by the
   even words of its high input, and stays in source order.
   Each result has a fixed register. */
#define PACK_IN(name, reg, hi, lo) \
    register s128 name asm(reg); \
    asm volatile("ppacw %0,%1,%2" : "=r"(name) : "r"(hi), "r"(lo))

/* matching device: compile the two constructor entries separately; the second one
   calls the shared vector constructor instead of building the vector in place. */
#define VEHICLE_CTOR VehicleEntity_car_construct_base
#include "vehicle_ctor_0039.cpp"
#undef VEHICLE_CTOR
#define VEHICLE_CTOR VehicleEntity_car_construct
#define CALL_ORIGIN
#include "vehicle_ctor_0039.cpp"
#undef VEHICLE_CTOR
#undef CALL_ORIGIN
#else
extern "C" void VEHICLE_CTOR(VehicleEntity *self, Params *params)
{
    {
        Name key = D_0071E690;
        VehicleEntity_construct_base(self, params, sizeof(VehicleEntity), key, 1);
    }
    self->vt = VehicleEntity_car_vtable;
    RigidBody_construct(&self->rotation);
    /* matching device: preserve the empty construction loops over the vectors. */
    {
        s128 *p = self->spheres;
        s32 i = 4;
        do {
            p++;
        } while (--i != -1);
    }
    Matrix_construct((Matrix *)&self->first);
    /* matching device: keep the finished counter, -1, in a saved register for the index stores. */
    s32 none = 5;
    Matrix_construct((Matrix *)&self->second);
    /* matching device: start the loop after this call. */
    asm volatile("" : "+r"(none));
    {
        /* matching device: count in a separate register. */
        register s32 i asm("$14") = none;  /* matching device: register pin */
        do {} while (--i != -1);
        OPAQUE(i);
        none = i;
    }
    ORDER();
    LayoutSet_construct(self->fieldA3C);
    Vec *contacts;
    {
        RawMatrix t;
        Matrix_construct((Matrix *)&t);
#ifndef CALL_ORIGIN
        /* matching device: build the identity rows one step at a time, between the other stores. */
        register v4si basis asm("$13");  /* matching device: register pin */
        COPY(basis, unit);
        register v2di clear asm("$12") = (v2di)(__int128_t)0;  /* matching device: register pin */
        OPAQUE(clear);
        f32 none = 0.0f;
        ORDER();
        self->fieldA70 = false;
        ORDER();
        v4si w;
        ROTATE(w, basis);
        self->listenerOwner = self;
        ORDER();
        UPPER(w, clear, w);
        v4si y;
        UPPER(y, w, clear);
        self->pose.w = w;
        ORDER();
        register f32 one asm("$13") = 1.0f;  /* matching device: register pin */
        OPAQUE(one);
        self->pose.y = y;
        s128 originHigh;
        /* matching device: pack the upper pair before the lower one. */
        asm("ppacw %0,%1,%2" : "=r"(originHigh) : "r"(one), "r"(none));
        register v4si x asm("$13");  /* matching device: register pin */
        ROTATE(x, y);
        ORDER();
        s128 origin = m2c_ee_ppacw(originHigh, m2c_ee_ppacw_bits(none, none));
        self->pose.x = x;
        v4si z;
        ROTATE(z, x);
        self->originA80 = origin;
        ORDER();
        self->pose.z = z;
        ORDER();
        void *listenerVt = CarCameraTarget_vtable;
        OPAQUE(listenerVt);
        ORDER();
        /* matching device: set up the next argument before the temporary matrix is stored. */
        contacts = self->corners;
        ORDER();
        t.w = w;
        t.x = x;
        ORDER();
        t.y = y;
        t.z = z;
        self->listenerVt = listenerVt;
        self->originA90 = origin;
#else
        /* matching device: build the identity rows one step at a time, between the vector arguments. */
        register v4si basis asm("$12");  /* matching device: register pin */
        COPY(basis, unit);
        v2di clear = (v2di)(__int128_t)0;
        OPAQUE(clear);
        ORDER();
        register f32 x0 asm("$f12") = 0.0f;  /* matching device: register pin */
        register f32 w0 asm("$f15") = 1.0f;  /* matching device: register pin */
        /* matching device: load the constant before the first row step. */
        asm("" : "+f"(w0) : "r"(basis));
        v4si w;
        ROTATE(w, basis);
        UPPER(w, clear, w);
        v4si y;
        UPPER(y, w, clear);
        self->pose.y = y;
        /* matching device: finish the constant after this store. */
        asm("" : "+f"(w0) : "m"(self->pose.y));
        t.y = y;
        register f32 y0 asm("$f13") = x0;  /* matching device: register pin */
        f32 z0 = x0;
        ORDER();
        v4si x;
        ROTATE(x, y);
        self->pose.w = w;
        ORDER();
        v4si z;
        ROTATE(z, x);
        self->pose.x = x;
        self->pose.z = z;
        ORDER();
        t.w = w;
        t.z = z;
        t.x = x;
        s128 origin = simd_Vector_make(x0, y0, z0, w0);
        self->originA90 = origin;
        self->originA80 = origin;
        self->listenerVt = CarCameraTarget_vtable;
        contacts = self->corners;
        self->fieldA70 = false;
        self->listenerOwner = self;
#endif
    }
    RawMatrix pose, turned;
    Model *fresh;
    CarLapTimer_construct(contacts);
    SkidMark_construct(&self->fieldB84, 0x50);
    SkidMark_construct(&self->fieldB88, 0x50);
    Octaword_fromText(&self->nameBA0, D_0071E790);
    Octaword_fromText(&self->nameBC0, D_0071E7A8);
    self->indexBE0[0] = none;
    self->indexBE0[1] = none;
    self->indexBE0[2] = none;
    self->indexBE0[3] = none;
    Octaword_fromText(&self->nameBF0, D_0071E7B8);
    self->indexC10[0] = none;
    self->indexC10[1] = none;
    self->indexC10[2] = none;
    self->indexC10[3] = none;
    Octaword_fromText(&self->nameC20, D_0071E7D0);
    self->indexC40[0] = none;
    self->indexC40[1] = none;
    self->indexC40[2] = none;
    self->indexC40[3] = none;
    Octaword_fromText(&self->nameC50, D_0071E7E8);
    {
        Pair *p = self->pairsC70;
        s32 i = 3;
        do {
            p->a = -1;
            p->b = -1;
            p++;
        } while (--i != -1);
    }
    none = 3;
    Octaword_fromText(&self->nameC80, D_0071E800);
    OPAQUE(none);
    {
        Pair *p = self->pairsCA0;
        /* matching device: count in a separate register. */
        register s32 i asm("$13") = none;  /* matching device: register pin */
        do {
            p->a = -1;
            p->b = -1;
            p++;
        } while (--i != -1);
        OPAQUE(i);
        none = i;
    }
    {
        /* matching device: set up the text before the name address. */
        register const char *text asm("$5") = D_0071E818;  /* matching device: register pin */
        ORDER();
        Octaword_fromText(&self->nameCD0, text);
        ORDER();
    }
    f32 one = 1.0f;
    ORDER();
    self->firstIndex = none;
    self->lastIndex = none;
    /* matching device: leave $14 as the free address register for the next constant; these three are not used. */
    register s32 held12 asm("$12");  /* matching device: register pin */
    register s32 held13 asm("$13");  /* matching device: register pin */
    register s32 held15 asm("$15");  /* matching device: register pin */
    asm("" : "=r"(held12), "=r"(held13), "=r"(held15));
    f32 twenty = 20.0f;
    /* matching device: keep this value in a float register. */
    asm("" : "+f"(twenty) : "r"(held12), "r"(held13), "r"(held15));
    ORDER();
    f32 zero, ten;
    Effect *low, *high;
    /* matching device: the pairs (0, 0) and (0, 1) stay in saved registers across the calls. */
    register s128 zeros asm("$21");  /* matching device: register pin */
    register s128 zeroOne asm("$22");  /* matching device: register pin */
    {
        Name key;
        s128 lo = D_0071E6B0.lo;
        s128 clear = 0;
        /* matching device: clear the quadword after the first load, with the address pair still split. */
        asm("" : "+r"(clear) : "r"(lo), "m"(D_0071E6B0.lo));
        ORDER();
        const Name *brakeName = &D_0071E6B0;
        /* matching device: set up the extents in the argument registers. */
        register f32 extentY asm("$f13") = twenty;  /* matching device: register pin */
        ORDER();
        register f32 extentX asm("$f12") = one;  /* matching device: register pin */
        register f32 extentW asm("$f15") = 40.0f;  /* matching device: register pin */
        ten = 10.0f;
        /* matching device: keep the shared value in an integer register. */
        OPAQUE(ten);
        ORDER();
        register s128 *body asm("$4") = &self->rotation;  /* matching device: register pin */
        register f32 extentZ asm("$f14") = ten;  /* matching device: register pin */
        ORDER();
        zero = 0.0f;
        s128 hi = brakeName->hi;
        asm("ppacw %0,%1,%1" : "=r"(zeros) : "r"(zero));
        ORDER();
        self->moveLow.name.lo = clear;
        ORDER();
        register Effect *highStart asm("$14") = &self->moveHigh;  /* matching device: register pin */
        self->brake.name.lo = lo;
        ORDER();
        self->brake.name.hi = hi;
        asm("ppacw %0,%1,%2" : "=r"(zeroOne) : "r"(one), "r"(zero));
        ORDER();
        key.lo = lo;
        self->moveLow.name.hi = clear;
        ORDER();
        register Effect *lowStart asm("$13") = &self->moveLow;  /* matching device: register pin */
        key.hi = hi;
        self->moveHigh.name.lo = clear;
        ORDER();
        self->moveHigh.name.hi = clear;
        self->brake.active = false;
        ORDER();
        /* matching device: keep both addresses for the later calls only from here on. */
        COPY(low, lowStart);
        COPY(high, highStart);
        ORDER();
        self->brake.handle = 0;
        self->moveLow.active = false;
        self->moveLow.handle = 0;
        self->moveHigh.active = false;
        self->moveHigh.handle = 0;
        RigidBody_setBoxMass(body, extentX, extentY, extentZ, extentW);
    }
    f32 z = zero;
    register f32 twentyBits asm("$15") = twenty;  /* matching device: register pin */
    f32 k5 = 5.0f;
    PACK_IN(p5_20, "$4", k5, twentyBits);
    f32 n20 = -20.0f;
    f32 n10 = -10.0f;
    PACK_IN(p5_n20, "$10", k5, n20);
    f32 n13 = -13.0f;
    PACK_IN(pn13_0, "$9", n13, z);
    f32 nz = -0.0f;
    PACK_IN(p5_0, "$5", k5, z);
    PACK_IN(pnz_0, "$2", nz, z);
    f32 n1 = -1.0f;
    f32 n26 = -26.0f;
    PACK_IN(p0_n10, "$11", z, n10);
    PACK_IN(pn26_n1, "$7", n26, n1);
    PACK_IN(pn26_1, "$8", n26, one);
    PACK_IN(s3, "$18", p5_n20, p0_n10);
    PACK_IN(pn10_0, "$17", n10, z);
    f32 k8 = 8.0f;
    self->spheres[3] = s3;
    PACK_IN(p8_0, "$12", k8, z);
    PACK_IN(p0_n1, "$13", z, n1);
    PACK_IN(p0_10, "$3", z, ten);
    PACK_IN(s1, "$11", p5_20, p0_n10);
    PACK_IN(q1, "$13", pn13_0, p0_n1);
    self->spheres[1] = s1;
    PACK_IN(p0_1, "$6", z, one);
    PACK_IN(pn1_0, "$19", n1, z);
    /* matching device: the bits of -4.99f, completed between the packs below. */
    s32 n499 = 0xC09F0000;
    OPAQUE(n499);
    ORDER();
    self->planes[1] = q1;
    PACK_IN(q0, "$9", pn13_0, p0_1);
    PACK_IN(s0, "$4", p5_20, p0_10);
    self->planes[0] = q0;
    n499 |= 0xAE14;
    self->spheres[0] = s0;
    PACK_IN(p1_n499, "$15", one, n499);
    f32 k3 = 3.0f;
    /* matching device: set up the next argument between the packs. */
    register RawMatrix *next asm("$4") = &turned;  /* matching device: register pin */
    PACK_IN(p3_0, "$14", k3, z);
    PACK_IN(s2, "$10", p5_n20, p0_10);
    PACK_IN(q2, "$8", pn26_1, zeros);
    self->spheres[2] = s2;
    PACK_IN(s4, "$5", p5_0, p3_0);
    self->planes[2] = q2;
    PACK_IN(q3, "$7", pn26_n1, zeros);
    self->spheres[4] = s4;
    PACK_IN(ax, "$6", p0_1, zeros);
    self->planes[3] = q3;
    PACK_IN(pt, "$15", p1_n499, p8_0);
    self->axis = ax;
    PACK_IN(q5, "$2", pnz_0, pn1_0);
    self->pointCC0 = pt;
    PACK_IN(q4, "$17", pn10_0, zeroOne);
    self->planes[5] = q5;
    self->planes[4] = q4;
    Matrix_construct((Matrix *)next);
    {
        /* matching device: keep $14 free while the basis is copied, then build the rows step by step. */
        register s32 held asm("$14");  /* matching device: register pin */
        asm("" : "=r"(held));
        v4si basis;
        asm("" : "=r"(basis) : "0"(unit), "r"(held));
        v2di clear = (v2di)(__int128_t)0;
        v4si w;
        ROTATE(w, basis);
        UPPER(w, clear, w);
        v4si y;
        UPPER(y, w, clear);
        ORDER();
        pose.w = w;
        v4si x;
        ROTATE(x, y);
        pose.y = y;
        v4si z;
        ROTATE(z, x);
        ORDER();
        pose.x = x;
        pose.z = z;
        ORDER();
        turned.z = z;
        turned.x = x;
        turned.y = y;
        turned.w = w;
    }
    {
        Name key;
        void *models = SceneManager_getFirst(getSceneManager());
        Octaword_fromText(&key, D_0071E828);
        /* matching device: set up the last two arguments first. */
        register s32 flags asm("$7") = 0;  /* matching device: register pin */
        register const RawMatrix *start asm("$6") = &pose;  /* matching device: register pin */
        ORDER();
        fresh = Scene_createModel(models, key, *start, flags);
        /* matching device: start the address of the next name before the store. */
        asm("" : "+r"(fresh) : "m"(D_0071E6D0));
        self->model = fresh;
        ORDER();
    }
    {
        VecName key;
        /* matching device: form both addresses before the name is copied. */
        const Name *source = &D_0071E6D0;
        register const Name *carStart asm("$5") = (const Name *)&key;  /* matching device: register pin */
        ORDER();
        register s128 first asm("$15") = D_0071E6D0.lo;  /* matching device: register pin */
        s128 second = source->hi;
        key.lo = (Vec)first;
        ORDER();
        key.hi = (Vec)second;
        Animator_setMotionByName(fresh->parts, *carStart);
    }
    {
        Name key = D_0071E6F0;
        CollisionMeshes_attachTo(getCollisionMeshes(), key, self->model);
    }
    {
        Name key = D_0071E710;
        ShapeFiles_applyTo(getShapeFiles(), key, self->model);
    }
    self->fieldA34 = one;
    self->field9B8 = 0.5f;
    {
        VecName key;
        key = *(VecName *)&D_0071E730;
        self->flags[0] = false;
        self->flags[1] = false;
        self->flags[2] = false;
        self->active = false;
        self->flags[3] = false;
        self->flags[4] = false;
        self->fieldB8C = 0;
        self->flags[5] = false;
        self->fieldB9C = false;
        self->fieldA2C = 0.0f;
        self->fieldA30 = 0.0f;
        self->fieldA38 = 0.0f;
        VehicleSound_setSound(low, *(Name *)&key, true);
    }
    {
        Name key = D_0071E750;
        VehicleSound_setSound(high, key, true);
    }
    self->fieldCB0 = false;
    Actor *actor = PlaceholderTable_find(stagePlaceholders, VehicleEntitySettings_getSpawnName(params));
    Vec lift = (Vec)m2c_ee_ppacw(zeros, m2c_ee_ppacw_bits(ten, 0.0f));
    Vec pos = add(actor->pos, lift);
    self->rotation = actor->rotation;
    *(s128 *)&self->pos = (s128)pos;
    if (params->raised) {
        self->state = 0;
        pos = add(pos, lift);
        self->pos = pos;
        VehicleWarpIn_start(self->sound, pos);
    } else {
        self->state = 1;
    }
    {
        Matrix_construct((Matrix *)&turned);
        Matrix_fromQuaternion((Matrix *)&turned, actor->rotation);
        s128 pos = (s128)actor->pos;
        /* matching device: replace the W lane while preserving XYZ. */
        s128 pair = m2c_ee_ppacw_bits(1.0f, pos);
        *(s128 *)&turned.w = m2c_ee_pcpyld(m2c_ee_prot3w(pair), pos);
        Model_setMatrix(self->model, (Matrix *)&turned);
    }
    void *skeleton = Model_getMarks(self->model);
    self->leftJet = LocatorSet_findText(skeleton, D_0071E830);
    self->rightJet = LocatorSet_findText(skeleton, D_0071E840);
    self->speed = vehicle_speedFromKmh(200.1f);
    {
        Camera *camera = new Camera;
        Name key = D_0071E770;
        Camera_construct_base(camera, key);
        camera->vt = CarCamera_vtable;
        camera->owner = self;
        camera->active = false;
        self->camera = camera;
        cameras_add(camera);
        self->camera->listener = &self->listenerVt;
    }
    Actor *line;
    {
        Name key;
        Octaword_fromText(&key, D_0071E850);
        line = PlaceholderTable_find(stagePlaceholders, &key);
    }
    if (line) {
        Placeholder_getMatrix(&pose, line);
        self->corners[0] = transform(pose, m2c_ee_vec4_bits(-1.0f, 1.0f, 0.0f, 1.0f));
        self->corners[1] = transform(pose, m2c_ee_vec4_bits(1.0f, 1.0f, 0.0f, 1.0f));
        self->corners[2] = transform(pose, m2c_ee_vec4_bits(-1.0f, -1.0f, 0.0f, 1.0f));
        self->corners[3] = transform(pose, m2c_ee_vec4_bits(1.0f, -1.0f, 0.0f, 1.0f));
    } else {
        self->corners[0] = (Vec)m2c_ee_vec4_bits(64.0f, 50.0f, -150.0f, 0.0f);
        self->corners[1] = (Vec)m2c_ee_vec4_bits(64.0f, 50.0f, 150.0f, 0.0f);
        self->corners[2] = (Vec)m2c_ee_vec4_bits(64.0f, 0.0f, 150.0f, 0.0f);
        self->corners[3] = (Vec)m2c_ee_vec4_bits(64.0f, 0.0f, -150.0f, 0.0f);
    }
}
#endif
