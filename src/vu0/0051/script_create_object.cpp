/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
// script_create_object: script command that places a named model in the scene. An optional table gives position, scale,
// angles and a second name. One special model also gets five fixed scrolling offsets and a joint turned by an angle
// that depends on the current stage. Names are inferred from their use.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: the VU constant has xyz zero and w one. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the scalar pairs without float conversion. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: keep the high pair in an integer quadword. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, (v4si)xy));
}

struct Vec4 { u128 q; };
struct Matrix;
extern "C" void func_00441F40(void *);
struct Matrix {
    Vec4 r[4];
    Matrix() { func_00441F40(this); }
};

extern "C" {
/* matching device: the definition uses other argument or result types; the register use is the same. */
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
Matrix *func_00359E74(Matrix *, u128);
s128 func_0044BD3C(f32, f32, f32, f32);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
f32 func_0044C39C(u128);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
f32 func_0044C3A8(u128);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
f32 func_0044C3B8(u128);
s128 func_0044C3C8(s128, f32);
v4sf func_0044C3DC(v4sf, v4sf);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = fastSin(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return func_0044C3C8(Q(v), fastCos(half));
}

static inline u128 Euler(u128 a)
{
    u128 qx = AxisQuat(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(a) * 0.5f);
    u128 qy = AxisQuat(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(a) * 0.5f);
    u128 qz = AxisQuat(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(a) * 0.5f);
    return Q(func_0044C3DC(func_0044C3DC(F(qz), F(qy)), F(qx)));
}

static inline Matrix Rotation(u128 q)
{
    Matrix tmp;
    return *func_00359E74(&tmp, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &n) : a(n.a), b(n.b) {}
};

/* Layout inferred from the Lua conversions, matrix operations and joint lookups. */
struct Scene;
struct Lua;
struct Model { Name name; u8 pad[0xDC]; void *bones; };
extern "C" {
const char *lua_tostring(Lua *, s32);
void lua_pushnil(Lua *);
s32 lua_gettop(Lua *);
s32 lua_next(Lua *, s32);
void lua_settop(Lua *, s32);
int strcmp(const char *, const char *);
Name Octaword_fromText(const char *);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
u128 func_0025F738(const char *);
void *func_00281870(void);
/* matching device: the definition uses other argument or result types; the register use is the same. */
Scene *func_00281994(void *);
/* matching device: the definition uses other argument or result types; the register use is the same. */
Model *func_0027F8CC(Scene *, const Name &, Matrix *, s32);
void func_002814A0(Scene *, const Name &, const Name &, const Name &, s32, u128, u128);
Name *func_00266EB8(void);
Matrix *func_0023CDB4(void *);
s32 func_0023C194(void *, const Name &, s32);
void func_0023CF80(void *);
extern char D_006EC1F0[], D_006ECBE0[], D_006ECBE8[], D_006ECBF0[];
extern char D_006ECB68[], D_006ECB78[], D_006ECB98[], D_006ECBB8[];
extern char D_006ECBC0[], D_006ECBC8[], D_006ECBD0[];
}

static inline bool equal(u128 x, u128 y)
{
    v4si compare = __builtin_mips5900_pceqw((v4si)x, (v4si)y);
    s32 result;
    /* matching device: test all four packed lane comparisons. The v0 clobber keeps the result out of v0. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(compare) : "v0");
    return result;
}
static inline bool operator==(const Name &x, const Name &y)
{
    return equal(x.a, y.a) && equal(x.b, y.b);
}

/* matching device: reading the pointer through an accessor gives the retail load order. */
static inline void *getBones(Model *model) { return model->bones; }
static inline Matrix yaw(f32 angle)
{
    Matrix tmp;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = MakeVec4(c, 0, -s, 0);
    u128 y = func_0044BD3C(0, 1, 0, 0);
    u128 z = func_0044BD3C(s, 0, c, 0);
    tmp.r[3].q = func_0044BD3C(0, 0, 0, 1);
    tmp.r[0].q = x;
    tmp.r[1].q = y;
    tmp.r[2].q = z;
    return Matrix(tmp);
}

static inline u128 setW(u128 v, f32 w)
{
    v4si pair;
    /* matching device: insert the homogeneous coordinate into the upper half. */
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(pair), (v2di)v);
}

extern "C" s32 script_create_object(Lua *state)
{
    Scene *scene = func_00281994(func_00281870());
    Name key = Octaword_fromText(lua_tostring(state, 1));
    Name name = key;
    u128 scale = MakeVec4(1,1,1,0);
    u128 angles = 0, pos = 0;
    s32 top = lua_gettop(state);
    if (top >= 2) {
        lua_pushnil(state);
        while (lua_next(state, top)) {
            const char *k = lua_tostring(state, -2);
            if (!strcmp(k,D_006EC1F0))
                pos = func_0025F738(lua_tostring(state,-1));
            else if (!strcmp(k,D_006ECBE0))
                scale = func_0025F738(lua_tostring(state,-1));
            else if (!strcmp(k,D_006ECBE8))
                angles = func_0025F738(lua_tostring(state,-1));
            else if (!strcmp(k,D_006ECBF0))
                name = Octaword_fromText(lua_tostring(state,-1));
            lua_settop(state,-2);
        }
    }
    Matrix m = Rotation(Euler(angles));
    v4sf x = F(m.r[0].q), y = F(m.r[1].q), z = F(m.r[2].q);
    m.r[0].q = Q(__builtin_mips5900_vmulbc(7, x, F(scale), 1, x));
    m.r[1].q = Q(__builtin_mips5900_vmulbc(7, y, F(scale), 2, y));
    m.r[2].q = Q(__builtin_mips5900_vmulbc(7, z, F(scale), 4, z));
    m.r[3].q = setW(pos, 1.0f);
    Model *model = func_0027F8CC(scene, key, &m, 0);
    model->name = name;
    if (key == Octaword_fromText(D_006ECB68)) {
        f32 angle = 0;
        Name first = Octaword_fromText(D_006ECB78);
        Name second = Octaword_fromText(D_006ECB98);
        func_002814A0(scene, key, key, first, 0, 0, MakeVec4(0.0006f,-0.00035f,0,0));
        func_002814A0(scene, key, key, first, 1, 0, MakeVec4(-0.0004f,-0.00035f,0,0));
        func_002814A0(scene, key, key, second, 0, 0, MakeVec4(-0.001f,-0.00015f,0,0));
        func_002814A0(scene, key, key, second, 1, 0, MakeVec4(0.00082f,0.0001f,0,0));
        func_002814A0(scene, key, key, second, 2, 0, MakeVec4(-0.00082f,0.0001f,0,0));
        Name *stage = func_00266EB8();
        if (*stage == Octaword_fromText(D_006ECBB8))
            angle = 0.6981315016746521f;
        else if (*stage == Octaword_fromText(D_006ECBC8))
            angle = 1.5707958936691284f;
        else if (*stage == Octaword_fromText(D_006ECBD0))
            angle = 5.759584426879883f;
        void *body = getBones(model);
        Matrix *bones = func_0023CDB4(body);
        s32 index = func_0023C194(getBones(model), Octaword_fromText(D_006ECBC0), 0);
        Matrix &joint = *(Matrix *)(index * sizeof(Matrix) + (u32)bones);
        joint = joint * yaw(angle);
        func_0023CF80(model->bones);
    }
    return 0;
}
