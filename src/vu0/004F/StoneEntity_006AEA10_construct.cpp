/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "game/entity/StoneEntity_006AEA10.h"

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
    v4si xy, zw;
    /* matching device: pack the low two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the high two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw(zw, xy));
}

struct Vec4 { u128 q; };
struct Matrix;
extern "C" void func_00441F40(void *);
struct Matrix {
    Vec4 r[4];
    Matrix() { func_00441F40(this); }
};

extern "C" {
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, u128);
u128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(v4sf);
f32 func_0044C3A8(v4sf);
f32 func_0044C3B8(v4sf);
v4sf func_0044C3C8(v4sf, f32);
v4sf func_0044C3DC(v4sf, v4sf);
f32 fastSin(f32);
f32 fastCos(f32);
}
static inline v4sf AxisQuat(u128 axis, f32 half)
{
    f32 s = fastSin(half);
    v4sf v = __builtin_mips5900_vmulf(15, (v4sf)axis, s, __builtin_mips5900_vpromotef(s));
    return (v4sf)func_0044C3C8((v4sf)v, fastCos(half));
}
static inline u128 Euler(v4sf a)
{
    v4sf qx = AxisQuat(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C((v4sf)a) * 0.5f);
    v4sf qy = AxisQuat(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8((v4sf)a) * 0.5f);
    v4sf qz = AxisQuat(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8((v4sf)a) * 0.5f);
    return (u128)func_0044C3DC(func_0044C3DC((v4sf)qz, (v4sf)qy), (v4sf)qx);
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

struct Name { s32 a[8] __attribute__((aligned(16))); };

static inline f32 lane(v4si v)
{
    f32 x;
    /* matching device: extract the low word of the packed vector. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 lane(v4sf v)
{
    f32 x;
    /* matching device: extract the low word of the packed vector. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline v4si high(v4si v)
{
    return (v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)v);
}

static inline v4si interleave(v4si v, f32 y)
{
    v4si pair;
    /* matching device: insert the scalar as the second word. */
    __asm__("pextlw %0,%1,%2" : "=r"(pair) : "r"(y), "r"(v));
    return pair;
}

static inline v4si join(v4si hi, v4si lo)
{
    return (v4si)__builtin_mips5900_pcpyld((v2di)hi, (v2di)lo);
}

static inline v4si setY(v4si v, f32 y) { return join(high(v), interleave(v, y)); }
static inline v4sf up()
{
    /* matching device: the masked write starts from an unset register. */
    v4sf y;
    y = __builtin_mips5900_vsub(13, vz, vz, y);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, y);
}
static inline v4sf unit(const v4sf &r)
{
    v4sf v = r;
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}
static inline v4sf unit2(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}
static inline Matrix Identity()
{
    Matrix r;
    u128 zero = (u128)0;
    u128 w = (u128)__builtin_mips5900_pcpyud((v2di)zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    r.r[3].q = (u128)w;
    u128 y = (u128)__builtin_mips5900_pcpyud((v2di)w, (v2di)zero);
    r.r[1].q = (u128)y;
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    r.r[0].q = (u128)x;
    u128 z = (u128)__builtin_mips5900_prot3w((v4si)x);
    r.r[2].q = (u128)z;
    return Matrix(r);
}

static inline Matrix Translate(u128 t)
{
    Matrix r;
    /* matching device: the masked writes start from an unset register. */
    v4sf v;
    v = __builtin_mips5900_vmove(7, F(t), v);
    v = __builtin_mips5900_vmove(8, vz, v);
    u128 zero = (u128)0;
    u128 w = (u128)__builtin_mips5900_pcpyud((v2di)zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    r.r[3].q = Q(v);
    u128 y = (u128)__builtin_mips5900_pcpyud((v2di)w, (v2di)zero);
    r.r[1].q = (u128)y;
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    r.r[0].q = (u128)x;
    u128 z = (u128)__builtin_mips5900_prot3w((v4si)x);
    r.r[2].q = (u128)z;
    return Matrix(r);
}

struct Handle { s16 id, serial; };
extern "C" {
void Entity_construct_base(StoneEntity_006AEA10 *, const char *, s32, void *, s32);
void EntityHandle_constructOrEmpty(void *, void *);
void *func_001D7BC8();
/* matching device: pointers are used here; the definition uses words. */
void *func_00246F88(const char *, void *);
/* matching device: the key is a reference here; the definition takes it by value. */
StoneEntity_006AEA10Params *func_001D7B84(void *, const Name &);
Name Octaword_fromText(const char *);
void func_00370718(void *, const char *);
s32 func_00370810(void *, const Name &);
void func_00239574();
int atexit(void (*)());
f32 func_0036F548(void *, f32, f32);
u128 func_00359D08();
Matrix *func_004585E0(Matrix *, u128);
void *func_00281870();
void *func_0028197C(void *, const Name &);
void *func_0027F8CC(void *, const Name &, Matrix *, s32);
/* matching device: the record is passed by value here; the definition takes its address. The returned handle is unused. */
void func_00238C80(Handle *, u128, Name, u128, f32);
/* matching device: the record is passed by value here; the definition takes its address. */
s32 func_00238D48(u128, Name);
extern char D_006E9CB0[], StoneEntity_006AEA10_vtable[], D_006E9CB8[], D_0072D3F8[];
extern char D_006E9CC8[], D_00698E48[], D_006E9C50[];
extern s8 D_0072D400;
extern s64 D_006A2F28;
}
static inline s64 nextSerial() { return D_006A2F28++; }
static inline bool has(s32 bits, s32 mask) { return (bits & mask) != 0; }
static inline Matrix Scale(f32 k)
{
    Matrix m;
    return *func_004585E0(&m,(u128)func_0044BD3C(k,k,k,0));
}
static inline v4sf mul(v4sf a, f32 k)
{
    return __builtin_mips5900_vmulf(15,a,k,__builtin_mips5900_vpromotef(k));
}
static inline f32 length(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15,v,v,v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(lane(d));
}
/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
extern "C" void StoneEntity_006AEA10_construct(StoneEntity_006AEA10 *self, void *owner, const char *name, u128 start,
                                               u128 end, void *extra)
{
    Entity_construct_base(self,D_006E9CB0,0x190,owner,7);
    *(void **)self = StoneEntity_006AEA10_vtable;
    func_00441F40((Matrix *)self->rotation);
    func_00441F40((Matrix *)self->turn);
    self->link.shot = 0;
    self->link.params = 0;
    self->link.event = 0;
    self->link.target = 0;
    self->link.listener = 0;
    EntityHandle_constructOrEmpty(&self->source,extra);
    self->serial = nextSerial();
    ((Handle *)self->trail)->serial = ((Handle *)self->trail)->id = -1;
    v4si d = (v4si)__builtin_mips5900_vsub(15,F(end),F(start),F(end));
    (u128 &)self->location = start;
    (u128 &)self->previous = start;
    self->active = 1;
    self->bounces = 0;
    void *table = func_00246F88(D_006E9CB8,func_001D7BC8());
    self->params = func_001D7B84(table,Octaword_fromText(name));
    self->ownParams = 0;
    if (!D_0072D400) {
        func_00370718(D_0072D3F8,D_006E9CC8);
        D_0072D400 = 1;
        atexit(func_00239574);
    }
    s32 bits = func_00370810(D_0072D3F8,(const Name &)self->params->type);
    u8 once = bits & 1;
    self->alongVelocity = 0;
    if (once)
        self->alongVelocity = 1;
    bool direct = has(bits, 2);
    v4sf flat = (v4sf)setY(d,0);
    self->direction = unit(flat);
    if (!direct) {
        f32 y = lane(__builtin_mips5900_prot3w(d));
        f32 g = self->params->gravity;
        f32 v = self->params->speed;
        v4sf go = mul(self->direction,v);
        f32 t = length(flat) / v;
        f32 half = 0.5f;
        self->velocity = (v4sf)setY((v4si)go,(y / t + g * t * half) <? (v * half));
    } else {
        f32 y = lane(__builtin_mips5900_prot3w(d));
        f32 v = self->params->speed;
        f32 g = self->params->gravity;
        f32 t = v / g + __builtin_sqrtf(((v * v) / (g * g) - (y + y) / g) >? 0.0f);
        v4sf delta = __builtin_mips5900_vsub(15,F(end),self->location,self->location);
        self->velocity = (v4sf)setY((v4si)mul(delta,1.0f/t),v);
    }
    self->acceleration = mul(up(),-self->params->gravity);
    self->direction = unit2(self->velocity);
    if (bits & 4) {
        self->acceleration = F(MakeVec4(0,0,0,0));
        v4sf way = unit(__builtin_mips5900_vsub(15,F(end),F(start),F(end)));
        f32 pace = self->params->speed;
        self->direction = way;
        self->velocity = mul(way,pace);
    }
    f32 spin = func_0036F548(D_00698E48,0.05f,0.2f);
    *(Matrix *)self->rotation = Identity();
    *(Matrix *)self->turn = Rotation(Euler((v4sf)mul(F(func_00359D08()),spin)));
    self->timeLeft = self->params->lifetime;
    self->position = self->location;
    Matrix m = Translate((u128)self->position) * *(Matrix *)self->rotation * Scale(self->params->scale);
    Name key = Octaword_fromText(self->params->model);
    void *mgr = func_00281870();
    self->model = func_0027F8CC(func_0028197C(mgr,Octaword_fromText(D_006E9C50)),key,&m,0);
    Handle h;
    func_00238C80(&h,(u128 &)self->location,(const Name &)self->params->startEffect,Q(self->direction),self->params->scale);
    func_00238D48((u128)self->location,(const Name &)self->params->startSound);
    func_00238C80(&h,(u128)self->location,(const Name &)self->params->trailEffect,MakeVec4(0,1,0,0),self->params->scale);
    *(Handle *)self->trail = h;
    self->effectDone = 0;
    (u8 &)self->hitWall = 0;
}
