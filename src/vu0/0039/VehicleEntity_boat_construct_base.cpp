/* matching device: -mvu0-use-vf1-vf31 enables the VU basis vector. */
/* The base and complete constructors share a body. Class names and layouts
   follow the vtable addresses and the offsets used to initialize members. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant W axis. */
register v4sf vz asm("vf0");

static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    /* matching device: keep the W pack and rotate adjacent. */
    __asm__("ppacw %0,%1,%2\n\tprot3w %0,%0" : "=r"(tmp) : "r"(w), "r"(v));
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

struct Name {
    v4si q[2];
    enum Init { Uninitialized };
    Name(Init) {}
    Name() { q[0] = (v4si)(__int128_t)0; q[1] = (v4si)(__int128_t)0; }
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

struct B_0039FEC8 {
    u128 pos, dir, m[4], n[4], a[3], b[3];
    int id;
    f32 speed, range;
    B_0039FEC8() throw();
};

struct LaneRef {
    u128 *v;
    s32 i;
    s32 Get() const
    {
        register u128 q asm("$14") = *v; /* matching device: register pin */
        register s32 sa asm("$15") = i * 4; /* matching device: register pin */
        register u128 t asm("$15"); /* matching device: register pin */
        register s32 r asm("$14"); /* matching device: register pin */
        /* matching device: wait for the load and shift the selected lane to the low word. */
        __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,$0,%1" : "=r"(t) : "r"(q), "r"(sa));
        /* matching device: sign-extend the low word. */
        __asm__("sll %0,%1,0" : "=r"(r) : "r"(t));
        return r;
    }
};

struct Model { u8 pad[0xFC]; s32 fFC; };
struct Params { u8 pad[0x20]; bool b20; };
struct Obj { u8 pad[0x20]; u128 v20; u128 v30; };

inline void *operator new(unsigned int, void *p) { return p; }

extern "C" {
extern const char D_0071E3F0[];
extern const char D_0071E408[];
extern const char D_0071E420[];
extern const char D_0071E438[];
extern const char D_0071E448[];
extern const char D_0071E458[];
extern const char D_0071E468[];
extern const char D_0071E470[];
extern const char D_0071E480[];
extern const char D_0071E490[];
extern const char D_0071E4A0[];
extern Name D_0071E350;
extern Name D_0071E370;
extern Name D_0071E390;
extern Name D_0071E3B0;
extern Name D_0071E3D0;
extern s32 D_00649D60;
void func_003A0038(void *, f32, f32, f32, f32) throw();
s32 func_003942A0(void *, void *) throw();
void ***func_00281870(void) throw();
s32 func_00281994(void ***) throw();
Model *func_0027F8CC(s32, const Name &, Mat *, s32) throw();
void **func_002410F8(void) throw();
s32 func_00241200(void **, Name *, Model *) throw();
void **func_0023F4A0(void) throw();
s32 func_0023F6C4(void **, Name *, Model *) throw();
s32 func_0023C168(s32, Name *) throw();
s32 func_003A59C0(Params *) throw();
Obj *func_0027240C(s32, s32) throw();
Matrix *func_00359E74(Matrix *, u128) throw();
s32 func_00267F8C(Model *, Matrix *) throw();
f32 func_003A5F8C(f32) throw();
f32 func_003A5E1C(void *) throw();
void *func_00268AA4(Model *) throw();
s32 func_0025645C(void *, const char *) throw();
}

struct Sub38 {
    u8 pad[8];
    Sub38(void *owner) throw() { func_003942A0(this, owner); }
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

class VehicleEntity_boat : public VehicleEntity {
public:
    VehicleEntity_boat(Params *p);
    virtual ~VehicleEntity_boat();
    B_0039FEC8 m7C0;
    Model *model;
    u8 pad8D4[0xC];
    Matrix m8E0;
    Vec4 v920[6];
    Vec4 v980[4];
    bool b9C0;
    f32 f9C4;
    f32 f9C8;
    Matrix m9D0;
    Matrix mA10;
    Matrix mA50;
    bool bA90;
    bool bA91;
    s32 hA94;
    s32 hA98;
    s32 hA9C;
    s32 hAA0;
    s32 hAA4;
    s32 hAA8;
    bool bAAC;
    bool bAAD;
    s16 sAAE;
    s16 sAB0;
    Name nAC0;
    Name nAE0;
    Name nB00;
    s16 sB20;
    s16 sB22;
    s16 sB24;
    s16 sB26;
    f32 fB28;
    s32 wB2C;
    f32 fB30;
    s32 wB34;
    Sub38 mB38;
    Name nB40;
    Name nB60;
    Vec4 vB80;
    Name nB90;
    s16 sBB0;
    s16 sBB2;
};

/* matching device: keep reused scalar bits and packed pairs in their original
   registers while building the two vector arrays. Each pack takes the even
   words of its low input followed by the even words of its high input. */
#define SCALAR(name, reg, value) register f32 name asm(reg) = value
#define PACK(name, reg, hi, lo) \
    register v4si name asm(reg); \
    asm volatile("ppacw %0,%1,%2" : "=r"(name) : "r"(hi), "r"(lo))

/* matching device: preserve the order of independent matrix stores. */
#define ORDER() asm volatile("")

VehicleEntity_boat::VehicleEntity_boat(Params *p)
    : VehicleEntity(p, 0xBC0, D_0071E350, 2),
      sAAE(-1), sAB0(-1),
      nAC0(D_0071E3F0), nAE0(D_0071E408), nB00(D_0071E420),
      sB20(-1), sB22(-1), sB24(-1), sB26(-1),
      mB38(this),
      nB40(D_0071E438), nB60(D_0071E448), nB90(D_0071E458),
      sBB0(-1), sBB2(-1)
{
    Mat t;
    /* matching device: reuse the same aligned slot for both matrix constructions. */
    Mat mraw;
    Matrix *pm = reinterpret_cast<Matrix *>(&mraw);
    v2di z = (v2di)(__int128_t)0;
    func_003A0038(&m7C0, 1.0f, 20.0f, 10.0f, 20.0f);
    SCALAR(k1, "$15", -2.0f);
    SCALAR(k2, "$14", -6.0f);
    PACK(h3, "$8", k1, 0.0f);
    SCALAR(k4, "$15", 8.0f);
    PACK(h5, "$13", 0.0f, k4);
    SCALAR(k6, "$15", -8.0f);
    PACK(h7, "$7", 0.0f, k6);
    PACK(h8, "$9", k2, 0.0f);
    SCALAR(k9, "$15", -1.0f);
    PACK(h10, "$12", k2, k9);
    PACK(h11, "$11", k9, 0.0f);
    PACK(h12, "$15", 0.0f, k9);
    PACK(h13, "$15", h8, h12);
    v920[1].v = h13;
    PACK(h14, "$11", h3, h11);
    PACK(h15, "$10", k2, 1.0f);
    PACK(h16, "$15", h7, h5);
    v920[5].v = h14;
    PACK(h17, "$5", 1.0f, 0.0f);
    SCALAR(k18, "$14", 5.0f);
    ORDER();
    v980[2].v = h16;
    PACK(h19, "$14", k18, 0.0f);
    PACK(h20, "$14", h17, h19);
    vB80.v = h20;
    PACK(h21, "$15", h5, h5);
    PACK(h22, "$6", 0.0f, 0.0f);
    PACK(h23, "$4", 0.0f, 1.0f);
    PACK(h24, "$9", h8, h23);
    v980[0].v = h21;
    PACK(h25, "$8", h3, h17);
    v920[0].v = h24;
    PACK(h26, "$10", h15, h22);
    v920[4].v = h25;
    PACK(h27, "$12", h10, h22);
    v920[2].v = h26;
    PACK(h28, "$14", h7, h7);
    v920[3].v = h27;
    PACK(h29, "$13", h5, h7);
    v980[3].v = h28;
    v980[1].v = h29;
    ORDER();
    {
        new (pm) Matrix;
        Matrix &m = *pm;
        v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
        v2di r1 = __builtin_mips5900_pcpyud(r3, z);
        t.r[3].v = (v4si)r3;
        register v4si r0 asm("$13") = __builtin_mips5900_prot3w((v4si)r1); /* matching device: register pin */
        t.r[1].v = (v4si)r1;
        v4si r2 = __builtin_mips5900_prot3w(r0);
        ORDER();
        t.r[0].v = r0;
        ORDER();
        t.r[2].v = r2;
        ORDER();
        m.r[0].v = r0;
        ORDER();
        m.r[2].v = r2;
        ORDER();
        m.r[1].v = (v4si)r1;
        ORDER();
        m.r[3].v = (v4si)r3;
        s32 h = func_00281994(func_00281870());
        Mat *tp = &t;
        Model *fresh = func_0027F8CC(h, Name(D_0071E468), tp, 0);
        /* matching device: constrain instruction scheduling. */ __asm__("" : "+r"(fresh) : "m"(D_0071E370));
        model = fresh;
    }
    {
        Name key = D_0071E370;
        void **ctx = func_002410F8();
        Model *obj = model;
        /* matching device: pass the key in a1 after fetching the model. */
        register Name *name asm("a1") = &key;
        asm("" : "+r"(name));
        func_00241200(ctx, name, obj);
    }
    {
        Name n = D_0071E390;
        func_0023F6C4(func_0023F4A0(), &n, model);
    }
    Name n(Name::Uninitialized);
    /* matching device: set up the key argument between the two Z stores. */
    register Name *pn asm("$5");
    const Name *g = &D_0071E3B0;
    Model *md = model;
    {
        /* matching device: keep the rotated basis in t7 across the scalar clear. */
        register v4si w asm("$15") = __builtin_mips5900_prot3w((v4si)vz);
        ORDER();
        fB30 = 0.0f;
        /* matching device: start the row packs after the clear. */
        asm("" : "+r"(w) : "m"(fB30));
        v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)w);

        v2di r1 = __builtin_mips5900_pcpyud(r3, z);
        mA50.r[3].v = (v4si)r3;
        v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
        mA50.r[1].v = (v4si)r1;
        v4si r2 = __builtin_mips5900_prot3w(r0);
        ORDER();
        mA10.r[1].v = (v4si)r1;
        ORDER();
        mA50.r[2].v = r2;
        ORDER();
        pn = &n;
        /* matching device: keep the key address live in a1 for the lookup. */
        asm("" : "+r"(pn));
        mA10.r[2].v = r2;
        ORDER();
        mA50.r[0].v = r0;
        ORDER();
        mA10.r[3].v = (v4si)r3;
        ORDER();
        mA10.r[0].v = r0;
    }
    v4si lo = g->q[0], hi = g->q[1];
    n.q[0] = lo;
    n.q[1] = hi;
    b9C0 = false;
    ORDER();
    s32 fc = md->fFC;
    f9C4 = 0.0f;
    f9C8 = 0.0f;
    fB28 = 0.0f;
    bA90 = false;
    bA91 = false;
    wB34 = 0;
    s32 a = func_0023C168(fc, pn);
    n = D_0071E3D0;
    hA98 = a;
    hA94 = func_0023C168(model->fFC, &n);
    Obj *o = func_0027240C(D_00649D60, func_003A59C0(p));
    if (o) {
        u128 *d = &m7C0.dir;
        register u128 a20 asm("$14") = o->v20; /* matching device: register pin */
        register u128 a30 asm("$15") = o->v30; /* matching device: register pin */
        *d = a20;
        m7C0.pos = a30;
        new (pm) Matrix;
        func_00359E74(pm, o->v30);
        pm->r[3].v = SetW((v4si)o->v20, 1.0f);
        func_00267F8C(model, pm);
        LaneRef r;
        r.v = d;
        r.i = 1;
        wB2C = r.Get();
    }
    void *anim = func_00268AA4(model);
    hA9C = func_0025645C(anim, D_0071E470);
    hAA4 = func_0025645C(anim, D_0071E480);
    hAA0 = func_0025645C(anim, D_0071E490);
    hAA8 = func_0025645C(anim, D_0071E4A0);
    bAAC = false;
    bAAD = false;
    m7C0.speed = func_003A5F8C(func_003A5E1C(this) * 20.0f);
}
