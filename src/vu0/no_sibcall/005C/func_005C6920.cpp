/* Constructor of a model with optional second and third parts: copies the settings, loads the
 * parts by name, starts their clips and registers them.
 * matching device: -mvu0-use-vf1-vf31 provides the identity matrix basis and
 * -fno-optimize-sibling-calls keeps the shared call of the two registration branches. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };

/* matching device: reduce four equal lanes to a single flag. */
static inline s32 equal(s128 a, s128 b)
{
    s128 halves = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~(u64)halves));
    return result;
}

/* Compares four lanes like equal; the zero test of the inverted mask stays a real comparison. */
static inline s64 equalFirst(s128 a, s128 b)
{
    u64 bits = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 inverted;
    /* matching device: keep the inversion separate. */
    asm("nor %0,$0,%1" : "=r"(inverted) : "r"(bits));
    s64 result = 0;
    if (inverted == 0) {
        result = 1;
        bits = 0; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

static inline Name Copy(const Name &n) { return n; }
typedef m2c_ee_v4si V4;
/* matching device: the vector stores keep the empty name in memory while the tests compare with zero. */
static inline Name Empty() { Name n; *(V4 *)&n.lo = (V4)(s128)0; *(V4 *)&n.hi = (V4)(s128)0; return n; }

/* Layouts are inferred from the copies and the calls. Field names give the offsets. */
struct Params {
    Name n0,n20,n40,n60,n80,nA0;
    bool bC0;
    u8 padC1[7],bC8;
    Name nD0,nF0,n110;
    f32 f130;
    s32 w134,w138;
    u8 pad13C[0x24];
    bool b160;
    u8 pad161[0x7f];
    bool b1E0;
};
struct Model { u8 pad[0xFC]; s32 id; };
struct Transform { s128 pos, dir, scale; Matrix matrix; };
struct Sub { u8 bytes[0x30]; };
struct Self {
    void *vt;
    u8 pad04[0x2C];
    s128 pos;
    u8 pad40[0x20];
    Params p;
    void (**vt250)(void *,s32);
    bool b254;
    s32 w258,w25C;
    f32 f260;
    bool b264;
    Self *owner;
    Model *model;
    Name n270,n290;
    s32 w2B0;
    f32 f2B4;
    bool b2B8,b2B9;
    s32 w2BC;
    f32 f2C0;
    s32 w2C4;
    Transform t,other;
    f32 f3B0,f3B4,f3B8;
    Model *second,*third;
    Sub *sub;
    Matrix a,b;
    bool b450;
    f32 f454;
    bool b458,b459;
    s32 w45C[2];
    f32 f464,f468;
    bool b46C;
    s32 w470[2];
    bool b478;
    s32 w47C;
    bool b480;
    s32 w484;
    f32 f488;
    bool b48C;
    u8 pad48D[3],sub490[0x290];
    s32 w720;
};
static inline bool Modelled(const Self *self, const Name &n) { return equalFirst(self->p.n40.lo, n.lo) && equal(self->p.n40.hi, n.hi); }
static inline bool NoSecond(const Self *self, const Name &) { return equalFirst(self->p.nD0.lo, 0) && equal(self->p.nD0.hi, 0); }
static inline bool NoSub(const Self *self, const Name &) { return equalFirst(self->p.nF0.lo, 0) && equal(self->p.nF0.hi, 0); }
static inline bool Active(const Self *self) { if (self->p.bC8 == 1 && self->p.bC0 == 1) return true; return false; }
/* matching device: setting the flag through a helper keeps its constant out of a shared register. */
static inline void Mark(bool &flag, bool value) { flag = value; }
static inline s32 Again(const Self *self, s32 marked) { if (marked) return 1; return self->p.b1E0 ? 2 : 0; }
static inline s32 Mode(const Self *self) { return self->p.b160 ? 1 : self->p.b1E0 ? 2 : 0; }
/* matching device: names are passed by value or by reference as the calls here need them, and object
 * pointers use the local layouts, so some prototypes differ from the definitions. */
extern "C" {
void func_00441F40(Matrix *);
extern void *D_006B46C0[];
extern void (*D_006B46F8[])(void *,s32);
extern Name D_00716A30,D_00716A50,D_00716A70,D_00716A90,D_00716AB0,D_00716AD0,D_00716AF0;
extern Name D_00745070,D_00745050;
extern char D_00716B10[],D_00716B18[],D_00716B28[],D_00716B38[];
void func_0020AE70(Self *,const char *,u32,Name *,s32);
void func_00379864(Transform *);
void func_0037A6DC(f32 *,f32);
void func_0037D5C0(s32 *);
void func_00375FA4(s32 *);
void func_004432CC(void *);
void func_00379B9C(Transform *,Name,s32);
Name func_0035AB88(const char *) throw();
Matrix *func_0037A1CC(Transform *);
void ***func_00281870();
s32 func_0028197C(void ***,const Name &);
Model *func_0027F8CC(s32,const Name &,Matrix *,s32);
s32 func_00267F8C(Model *,Matrix *);
void func_0023C3D8(s32,const Name &);
void func_0023C898(s32,f32);
f32 func_0023CAE8(s32,s32);
void **func_0023F4A0();
s32 func_0023F6C4(void **,const Name &,Model *);
void **func_002410F8();
void func_00241200(void **,const Name &,Model *);
void *_Znwj(unsigned);
void func_003809E8(Sub *,Name,Name,Name,f32);
}

static inline void LoadNamed(Model *&dest,Transform &t,const Name &key,const Name &name) {
    Matrix *m = func_0037A1CC(&t);
    s32 id = func_0028197C(func_00281870(),Copy(key));
    /* matching device: a separate copy of the matrix pointer is passed before the name. */
    Matrix *place = m;
    asm("" : "+r"(place));
    dest = func_0027F8CC(id,name,place,0);
    func_00267F8C(dest,func_0037A1CC(&t));
}

static inline void Load(Model *&dest,Transform &t,const Name &key,const Name &name) {
    Matrix *m = func_0037A1CC(&t);
    dest = func_0027F8CC(func_0028197C(func_00281870(),Copy(key)),name,m,0);
    func_00267F8C(dest,func_0037A1CC(&t));
}

static inline void Set(f32 &start, const bool &enabled, s32 id) { start = enabled ? func_0023CAE8(id, 0) : 0; }

static inline void Start(Model *model,const Name &n) {
    s32 id = model->id;
    func_0023C3D8(id,n);
    func_0023C898(id,0);
}

extern "C" void func_005C6920(Self *self,Params *p) {
    union { Transform t; Matrix m; } work;
    func_0020AE70(self,D_00716B10,0x730,&p->n20,5);
    self->vt = D_006B46C0;
    self->p = *p;
    f32 zero = 0;
    bool enabled = p->bC0;
    s32 nine = 9;
    self->b254 = enabled;
    self->f260 = zero;
    self->n270 = p->n80;
    self->owner = self;
    self->w25C = nine;
    self->w258 = nine;
    self->vt250 = D_006B46F8;
    self->n290 = p->nA0;
    self->b264 = enabled;
    func_00379864(&self->t);
    func_00379864(&self->other);
    self->sub = 0;
    func_00441F40(&self->a);
    func_00441F40(&self->b);
    self->b450 = false;
    func_0037A6DC(&self->f454,0);
    self->b458 = false;
    self->b459 = true;
    func_0037D5C0(self->w45C);
    func_0037A6DC(&self->f464,0);
    func_0037A6DC(&self->f468,0);
    self->b46C = false;
    func_00375FA4(self->w470);
    self->b478 = false;
    self->w47C = 0;
    self->b480 = 0;
    self->w484 = 100;
    self->f488 = 0;
    self->b48C = false;
    func_004432CC(self->sub490);
    self->w720 = 0;
    if (Active(self)) self->vt250[0](&self->vt250,1);
    self->b480 = self->b254 = self->b264;
    self->third = 0;
    func_00379B9C(&work.t,self->p.n60,1);
    self->t = work.t;
    self->pos = self->t.pos;
    if (Modelled(self,func_0035AB88(D_00716B18))) Mark(self->p.b160, true);
    if (Mode(self) == 1) {
        Load(self->model,self->t,D_00716A30,D_00745070);
        Start(self->model,D_00745070);
        Matrix *m = func_0037A1CC(&self->t);
        self->second = func_0027F8CC(func_0028197C(func_00281870(),Copy(D_00716A50)),func_0035AB88(D_00716B28),m,0);
        func_00267F8C(self->second,func_0037A1CC(&self->t));
        Load(self->third,self->t,D_00716A70,D_00745050);
        Start(self->third,D_00745050);
        if (self->model) func_0023F6C4(func_0023F4A0(),D_00745070,self->model);
        if (self->second) {
            Name n = D_00716A90;
            func_0023F6C4(func_0023F4A0(),n,self->second);
        }
        if (self->third) func_0023F6C4(func_0023F4A0(),D_00745050,self->third);
        if (self->model) func_00241200(func_002410F8(),D_00745070,self->model);
        if (self->second) {
            Name n = D_00716AB0;
            func_00241200(func_002410F8(),n,self->second);
        }
        if (self->third) func_00241200(func_002410F8(),D_00745050,self->third);
    } else {
        LoadNamed(self->model,self->t,D_00716AD0,self->p.n40);
        if (Mode(self) != 2) {
            const Name &second = self->p.nD0;
            if (!NoSecond(self,Empty())) {
                work.m = *func_0037A1CC(&self->t);
                self->second = func_0027F8CC(func_0028197C(func_00281870(),Copy(D_00716AF0)),second,&work.m,0);
                func_00267F8C(self->second,&work.m);
            } else {
                self->second = 0;
            }
        } else {
            self->second = 0;
        }
        s32 id = self->model->id;
        s32 marked = self->p.b160;
        /* matching device: fix the register of the mode. */
        register s32 mode asm("$14");
        mode = 1;
        if (!marked) {
            /* matching device: the flag counts as changed here, so the later test narrows it again. */
            asm("" : "+r"(marked));
            mode = self->p.b1E0 ? 2 : 0;
        }
        if (!mode) {
            func_0023C3D8(id,self->p.bC0 ? self->n270 : self->n290);
            self->f2B4 = 0;
            self->f2B4 = func_0023CAE8(id,0);
        } else if (Again(self, (u8)marked) == 2) {
            func_0023C3D8(id,func_0035AB88(D_00716B38));
            Set(self->f2B4, self->p.bC0, id);
        }
        func_0023C898(id,self->f2B4);
        if (self->model) func_0023F6C4(func_0023F4A0(),self->p.n40,self->model);
        if (self->second) func_0023F6C4(func_0023F4A0(),self->p.nD0,self->second);
        if (self->model) func_00241200(func_002410F8(),self->p.n40,self->model);
        if (self->second) func_00241200(func_002410F8(),self->p.nD0,self->second);
    }
    f32 nil = 0;
    f32 w = 1.0f;
    self->b2B9 = false;
    self->b2B8 = false;
    self->f2C0 = w;
    s128 zw = m2c_ee_ppacw_bits(w,nil);
    s128 xy = m2c_ee_ppacw_bits(nil,nil);
    /* matching device: build the zero half before the two halves are joined. */
    asm("" : "+r"(xy));
    s128 at = zw; at = m2c_ee_ppacw(at,xy);
    *(Vec *)&self->other.pos = (Vec)at;
    self->w2BC = 2;
    self->f3B0 = 0;
    self->w2C4 = self->p.w138;
    self->f3B4 = 999.0f;
    /* matching device: the word at 0x2C4 is stored before the vector. */
    asm("" : "+r"(at) : "m"(self->w2C4));
    self->f3B8 = 0;
    if (!NoSub(self,Empty())) {
        Sub *sub = (Sub *)_Znwj(0x30);
        Name none, from, to;
        V4 lowTo = *(const V4 *)&self->p.n110.lo;
        *(V4 *)&to.lo = lowTo;
        V4 zero = (V4)(s128)0;
        V4 highTo = *(const V4 *)&self->p.n110.hi;
        *(V4 *)&none.lo = zero;
        *(V4 *)&to.hi = highTo;
        V4 lowFrom = *(const V4 *)&self->p.nF0.lo;
        *(V4 *)&none.hi = zero;
        /* matching device: the stores of the empty name stay together. */
        asm("" : "=m"(none.hi) : "m"(none.lo));
        *(V4 *)&from.lo = lowFrom;
        V4 highFrom = *(const V4 *)&self->p.nF0.hi;
        *(V4 *)&from.hi = highFrom;
        func_003809E8(sub,to,from,none,self->p.f130);
        self->sub = sub;
    } else self->sub = 0;
    Matrix scratch;
    func_00441F40(&scratch);
    m2c_ee_v2di none = (m2c_ee_v2di)(s128)0;
    m2c_ee_v2di w3 = __builtin_mips5900_pcpyud(none, (m2c_ee_v2di)m2c_ee_prot3w((s128)unit));
    s128 y = (s128)__builtin_mips5900_pcpyud(w3, none);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    self->b.y = y;
    self->b.x = x;
    self->b.z = z;
    self->b.w = (s128)w3;
    self->a.x = x;
    self->a.y = y;
    self->a.z = z;
    self->a.w = (s128)w3;
}
