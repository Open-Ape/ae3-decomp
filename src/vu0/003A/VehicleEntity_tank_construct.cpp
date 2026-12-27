/* The base and complete constructors of an actor share a body. Class names follow the vtable address and member names
   the offsets. The collision volume is given as eight side spheres and six bounding planes.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant W axis. */
register v4sf vz asm("vf0");

static inline v4si Pack(v4si zw, v4si xy)
{
    return __builtin_mips5900_ppacw(zw, xy);
}

/* matching device: form the text address in the argument register, before the object address. */
static inline const char *Text(const char *s, s32 &previous)
{
    register const char *t asm("$5") = s;
    asm("" : "+m"(previous) : "r"(t));
    return t;
}

struct Name {
    u128 q[2];
    Name() { q[0] = 0; q[1] = 0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
    Name(const char *) throw();
};

struct Vec4 {
    union { v4si v; v2di d; v4sf f; u128 q; };
    Vec4() {}
};

struct Row { v4si v; };
struct Mat {
    Row r[4];
};

struct Matrix {
    Vec4 r[4];
    Matrix() throw();
};

struct RigidBody {
    u128 pos, dir, m[4], n[4], a[3], b[3];
    int id;
    f32 speed, range;
    RigidBody() throw();
};

struct Model;
struct Params { u8 pad[0x20]; bool b20; };
struct Obj { u8 pad[0x20]; v4sf v20; u128 v30; };
struct Info { u8 pad[0x74]; s32 i74; };

extern "C" {
extern const char D_0071F9B0[];
extern const char D_0071F9C8[];
extern const char D_0071F9E0[];
extern const char D_0071F9F8[];
extern const char D_0071FA08[];
extern Name D_0071F8D0;
extern Name D_0071F8F0;
extern Name D_0071F910;
extern Name D_0071F930;
extern Name D_0071F950;
extern Name D_0071F970;
extern Name D_0071F990;
extern s32 stagePlaceholders;
extern void *TankSubjectiveCamera_vtable[];
void RigidBody_setBoxMass(void *, f32, f32, f32, f32) throw();
void ***getSceneManager(void) throw();
s32 SceneManager_getFirst(void ***) throw();
Model *Scene_createModel(s32, const Name &, Mat *, s32) throw();
void **getCollisionMeshes(void) throw();
/* matching device: the name and model are passed here and a result is returned; the definition takes one argument. */
s32 CollisionMeshes_attachTo(void **, Name *, Model *) throw();
void **getShapeFiles(void) throw();
s32 ShapeFiles_applyTo(void **, Name *, Model *) throw();
s32 VehicleEntitySettings_getSpawnName(Params *) throw();
/* matching device: the object id is passed as a second argument here; the definition takes one. */
Obj *PlaceholderTable_find(s32, s32) throw();
/* matching device: the vector is passed as floats here; the definition takes an integer quadword. */
void VehicleWarpIn_start(void *, v4sf) throw();
/* matching device: the rotation is passed as an integer quadword here; the definition takes floats and returns the matrix. */
void Matrix_fromQuaternion(Matrix *, u128) throw();
/* matching device: the result is unused and declared void here; the definition returns s32. */
void Model_setMatrix(Model *, Matrix *) throw();
f32 vehicle_speedFromKmh(f32) throw();
void Camera_construct_base(void *, Name *) throw();
void cameras_add(void *) throw();
Info *VehicleEntity_getConfig(void *) throw();
void *Model_getMarks(Model *) throw();
s32 LocatorSet_find(void *, Name *) throw();
}

void *operator new(unsigned int);
inline void *operator new(unsigned int, void *p) { return p; }

struct Sub {
    u32 vt;
    u8 pad[0x9C];
    Sub(Name n) throw() { Camera_construct_base(this, &n); vt = (u32)TankSubjectiveCamera_vtable; }
};

class VehicleEntity {
public:
    VehicleEntity(void *p, s32 size, Name name, s32 kind);
    virtual void f();
    u8 pad04[0x5C];
    f32 f60;
    f32 f64;
    u8 pad68[0x7A0 - 0x68];
    u8 m7A0[0x20];
};

class VehicleEntity_tank : public VehicleEntity {
public:
    VehicleEntity_tank(Params *p);
    virtual ~VehicleEntity_tank();
    RigidBody m7C0;
    Vec4 v8D0[8];
    Matrix m950;
    Matrix m990;
    Vec4 v9D0[6];
    Model *model;
    bool bA34;
    s32 wA38;
    u8 padA3C[0x24];
    void *objA60;
    u8 padA64[4];
    f32 fA68;
    f32 fA6C;
    f32 fA70;
    s32 wA74; s32 wA78; s32 wA7C;
    s32 hA80, hA84, hA88;
    s16 sA8C, sA8E, sA90, sA92, sA94, sA96;
    bool bA98, bA99;
    s16 sA9A, sA9C, sA9E, sAA0;
    u8 padAA2[0xE];
    Name nAB0;
    Name nAD0;
    Name nAF0;
    s32 wB10;
    f32 fB14;
    f32 fB18;
    Vec4 vB20;
    Name nB30;
    s16 sB50, sB52;
};

/* matching device: each pack takes the even words of its low input followed by the even words of its high input. The
   packs stay in source order, and PACK_IN also names the register of the result. */
#define PACK(name, hi, lo) \
    v4si name; \
    asm volatile("ppacw %0,%1,%2" : "=r"(name) : "r"(hi), "r"(lo))
#define PACK_IN(name, reg, hi, lo) \
    register v4si name asm(reg); \
    asm volatile("ppacw %0,%1,%2" : "=r"(name) : "r"(hi), "r"(lo))

/* matching device: preserve the order of independent matrix stores. */
#define ORDER() asm volatile("")

VehicleEntity_tank::VehicleEntity_tank(Params *p)
    : VehicleEntity(p, 0xB60, D_0071F8D0, 0),
      wA74(0), wA78(0), wA7C(0),
      sA8C(-1), sA8E(-1), sA90(-1), sA92(-1), sA94(-1), sA96(-1),
      sA9A(-1), sA9C(-1), sA9E(-1), sAA0(-1),
      nAB0(D_0071F9B0), nAD0(D_0071F9C8), nAF0(D_0071F9E0), wB10(0),
      nB30(Text(D_0071F9F8, wB10)),
      sB50(-1), sB52(-1)
{
    Mat t;
    Mat mraw;
    Matrix *pm = (Matrix *)&mraw;
    /* matching device: the two pairs that are shared across the calls. */
    v4si h10, h00;
    asm("ppacw %0,%1,%2" : "=r"(h10) : "r"(0.0f), "r"(1.0f));
    f32 one = 1.0f;
    /* matching device: set up the extents in the argument registers; the zero pair waits for them. */
    f32 extent = 20.0f;
    register f32 x asm("$f13") = extent;
    register f32 y asm("$f14") = x;
    register f32 z asm("$f15") = x;
    asm("ppacw %0,%1,%2" : "=r"(h00) : "r"(0.0f), "r"(0.0f), "f"(one), "f"(y));
    RigidBody_setBoxMass(&m7C0, one, x, y, z);
    f32 k1 = 4.0f;
    ORDER();
    f32 k2 = -6.0f;
    PACK(h3, 0.0f, k2);
    PACK(h4, k1, k2);
    f32 k5 = 10.0f;
    register f32 k6 asm("$14") = 6.0f;
    PACK(h0a, k5, 0.0f);
    PACK(h7, k1, k6);
    PACK(h8, 0.0f, k6);
    f32 k9 = -7.0f;
    f32 k10 = -1.0f;
    PACK(h11, k9, 0.0f);
    f32 k12 = -8.0f;
    PACK(h13, k12, 1.0f);
    PACK(h14, k12, k10);
    PACK(h15, k10, 0.0f);
    PACK(h16, 0.0f, k10);
    f32 k17 = -3.0f;
    PACK(h18, k17, 0.0f);
    PACK(h19, k1, 0.0f);
    f32 k20 = -2.0f;
    PACK(h21, k20, 0.0f);
    PACK_IN(h22, "$15", h19, h3);
    v8D0[5].v = h22;
    PACK(h23, h19, h8);
    PACK(h24, 1.0f, 0.0f);
    PACK(h25, h7, h00);
    v8D0[4].v = h23;
    PACK_IN(h26, "$14", h18, h24);
    v8D0[6].v = h25;
    v9D0[4].v = h26;
    PACK_IN(h27, "$12", h11, h16);
    PACK(h28, h7, h8);
    v9D0[1].v = h27;
    PACK_IN(h29, "$11", h4, h8);
    v8D0[0].v = h28;
    PACK_IN(h30, "$14", h4, h00);
    v8D0[2].v = h29;
    PACK_IN(h31, "$4", h24, h0a);
    v8D0[7].v = h30;
    PACK_IN(h32, "$8", h11, h10);
    vB20.v = h31;
    PACK_IN(h33, "$10", h7, h3);
    v9D0[0].v = h32;
    PACK_IN(h34, "$9", h4, h3);
    v8D0[1].v = h33;
    PACK_IN(h35, "$6", h13, h00);
    v8D0[3].v = h34;
    PACK_IN(h36, "$5", h14, h00);
    v9D0[2].v = h35;
    PACK_IN(h37, "$13", h21, h15);
    v9D0[3].v = h36;
    v9D0[5].v = h37;
    ORDER();
    {
        new (pm) Matrix;
        Mat &m = mraw;
        /* matching device: keep the zero and the first row in their registers. */
        register v2di z asm("$15") = (v2di)(__int128_t)0;
        v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
        v2di r1 = __builtin_mips5900_pcpyud(r3, z);
        t.r[3].v = (v4si)r3;
        register v4si r0 asm("$13") = __builtin_mips5900_prot3w((v4si)r1);
        t.r[1].v = (v4si)r1;
        v4si r2 = __builtin_mips5900_prot3w(r0);
        ORDER();
        t.r[0].v = r0;
        ORDER();
        t.r[2].v = r2;
        ORDER();
        m.r[0].v = r0;
        m.r[2].v = r2;
        m.r[1].v = (v4si)r1;
        m.r[3].v = (v4si)r3;
        s32 h = SceneManager_getFirst(getSceneManager());
        Mat *tp = &t;
        model = Scene_createModel(h, Name(D_0071FA08), tp, 0);
    }
    {
        Name n = D_0071F8F0;
        CollisionMeshes_attachTo(getCollisionMeshes(), &n, model);
    }
    {
        Name n = D_0071F910;
        ShapeFiles_applyTo(getShapeFiles(), &n, model);
    }
    fA68 = 0.0f;
    fA6C = 0.0f;
    fA70 = 0.0f;
    fB14 = 0.0f;
    fB18 = 0.0f;
    bA34 = false;
    bA98 = false;
    bA99 = false;
    Obj *o = PlaceholderTable_find(stagePlaceholders, VehicleEntitySettings_getSpawnName(p));
    v4sf off = (v4sf)Pack(h00, h0a);
    v4sf d = __builtin_mips5900_vadd(15, o->v20, off, off);
    m7C0.dir = (u128)d;
    if (p->b20) {
        d = __builtin_mips5900_vadd(15, d, off, d);
        wA38 = 0;
        m7C0.dir = (u128)d;
        VehicleWarpIn_start(m7A0, d);
    } else {
        wA38 = 1;
    }
    m7C0.pos = o->v30;
    {
        new (pm) Matrix;
        Matrix_fromQuaternion(pm, o->v30);
        v4si v = (v4si)o->v20, tmp;
        /* matching device: pack the unit W lane. */
        asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(1.0f), "r"(v));
        tmp = __builtin_mips5900_prot3w(tmp);
        /* matching device: read the model after the rotate. */
        asm("" : "=m"(model) : "r"(tmp), "m"(model));
        mraw.r[3].v = (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
        Matrix *q = pm;
        /* matching device: pass the matrix after its last row is stored. */
        asm("" : "+r"(q) : "m"(mraw.r[3]));
        Model_setMatrix(model, q);
    }
    m7C0.speed = vehicle_speedFromKmh(20.0f);
    {
        Sub *s = new Sub(D_0071F930);
        objA60 = s;
        cameras_add(s);
    }
    Info *info = VehicleEntity_getConfig(this);
    void *anim = Model_getMarks(model);
    Name n = D_0071F950;
    hA80 = LocatorSet_find(anim, &n);
    n = D_0071F970;
    hA84 = LocatorSet_find(anim, &n);
    n = D_0071F990;
    hA88 = LocatorSet_find(anim, &n);
    f60 = f64 = (f32)info->i74;
}
