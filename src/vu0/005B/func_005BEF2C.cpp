// func_005BEF2C: constructor of the 0xA80-byte actor object: copies the parameters, sets up the lists, names and
// matrices, creates the owned state machines, and loads the model and its handle.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Name {
    union { s128 q[2]; s64 d[4]; };
    Name() { q[0] = 0; q[1] = 0; }
    Name(s128 a, s128 b) { q[0] = a; q[1] = b; }
};

static inline bool Eq128(s128 a, s128 b)
{
    typedef short v8hi __attribute__((vector_size(16)));
    v4si same = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)same);
    s128 full = (s128)packed;
    u64 low = ~(u64)full;
    s32 r;
    /* matching device: 64-bit test for zero without the truncation the compiler adds. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(low));
    return r;
}

/* matching device: the same comparison as one scheduling unit; used for n80 only. */
static inline bool Eq128b(s128 a, s128 b)
{
    typedef short v8hi __attribute__((vector_size(16)));
    v4si same = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)same);
    s128 full = (s128)packed;
    u64 low = (u64)full;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(low));
    return r;
}

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Vec4 { s128 q; };
struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    Vec4 r[4];
    Matrix() { func_00441F40(this); }
};

struct Params {
    Name n00,n20,n40,n60,n80;
    u8 padA0[0x100];
    Name n1A0;
    u8 pad1C0[0x60];
    Name n220;
    u8 pad240[8];
    bool b248,b249,b24A;
    s32 w24C;
    u8 pad250[0xA0];
    Name n2F0;
    u8 pad310[0x50];
};
struct Sub {
    Vec4 a,b,c;
    Matrix m;
};
struct Model { u8 pad[0xFC]; s32 id; };
struct Ref { u8 pad[0x20]; Vec4 a,b,c; };
struct Object {
    void *vt;
    u8 pad[0x3C];
    s32 code;
    f32 f44,f48;
    bool flag;
};
struct Handle { s32 id; void *data; };
struct Item;
struct Self;
struct Listener { void *vt; Self *self; };
struct Manager { void *(**vt)(Manager *, s128); };
extern "C" void func_005BF998(void *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
extern "C" void func_005BF9AC(void *,u32);
struct Iter { s32 w[4]; };
/* matching device: the user-written copy constructor gives default allocator arguments their own stack slot. */
template <class T> struct Allocator { Allocator() {} Allocator(const Allocator &) {} };
struct Deque { s32 map,size; Iter start,finish;
    void init(const Allocator<s32> & = Allocator<s32>()) {
        map = 0; size = 0; func_005BF998(&start); func_005BF998(&finish); func_005BF9AC(this,0); } };
struct Vector { s32 start,finish,limit;
    void init(const Allocator<f32> & = Allocator<f32>()) { start = 0; finish = 0; limit = 0; } };
struct Self {
    void *vt;
    u8 pad4[0x2C];
    Vec4 pos;
    u8 pad40[0x20];
    Name current;
    f32 f80;
    void *vt84;
    bool b88;
    s32 w8C,w90,w94;
    bool b98;
    char track[0x80] __attribute__((aligned(16)));
    Params params;
    bool b480,b481,b482;
    Vec4 a490,a4A0,a4B0;
    s32 **owner;
    Sub sub4D0;
    Model *model;
    Sub sub550;
    s32 **owner2;
    bool b5C4;
    Matrix m5D0;
    f32 f610;
    Matrix m620;
    u8 pad660[0x20];
    bool b680;
    s32 sub684[2];
    s32 w68C;
    f32 f690;
    bool b694;
    f32 f698;
    s32 pad69C[0]; Vector list;
    bool b6A8;
    s32 pad6AC;
    Handle *handle;
    s32 w6B4;
    Matrix m6C0;
    s32 w700,w704;
    Deque queue;
    char sub730[0x290];
    f32 f9C0;
    v4sf v9D0;
    s8 **event;
    Listener *listener;
    s32 pad9E8;
    Item *item;
    Matrix m9F0;
    void *vtA30;
    s128 qA40;
    s32 wA50,wA54;
    f32 fA58,fA5C;
    s32 wA60,wA64;
    u8 padA68[8];
    bool bA70;
    s32 wA74;
    bool bA78,bA79;
    f32 fA7C;
    bool eq80(const Name &k) const {
        return Eq128b(params.n80.q[0],k.q[0]) && Eq128b(params.n80.q[1],k.q[1]);
    }
    bool eq1A0(const Name &k) const {
        return Eq128(params.n1A0.q[0],k.q[0]) && Eq128(params.n1A0.q[1],k.q[1]);
    }
    bool eq220(const Name &k) const {
        return Eq128(params.n220.q[0],k.q[0]) && Eq128(params.n220.q[1],k.q[1]);
    }
    Name name60() const { return params.n60; }
    bool has2F0() const {
        bool empty = Eq128(params.n2F0.q[0],(s128)0) && Eq128(params.n2F0.q[1],(s128)0);
        return !empty;
    }
};
extern "C" {
extern char D_00715F50[], D_00715F60[], D_00715F70[], D_00715F80[], D_00715F88[], D_00715F90[], D_00715FA0[], D_00715FB0[], D_00715FC0[];
extern void *D_006B4400[], *D_006B44F0[], *D_006A3298[], *D_006B4448[], *D_006B44B8[], *D_006B4480[], *D_006B4438[];
extern s128 D_00715F20;
extern Name D_00715F30;
extern void *D_00649D60;
extern s128 D_00698E48;
void func_0020AE70(void *,const char *,u32,void *,s32);
void func_00377FA4(char *);
void func_00379864(Sub *);
void func_00441F40(Matrix *);
void func_0037A6DC(f32 *,f32);
void func_0037D5C0(void *);
Name func_0035AB88(const char *);
void * func_00208F2C(const Name &);
void func_004432CC(void *);
void func_00381CCC(Item **,int);
void func_00371EC0(Params *);
int func_0037D348();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void func_0037C8B4(void *,Params *);
void func_00377EF0(char *,int);
void func_00378AEC(s32 **,s32);
void func_00378100(Object *,const Name &);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void func_00378C50(s32 *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void func_00378820(s32 **,Object *);
/* matching device: the call also passes a name by value; the definition ignores it. */
s32 func_0027240C(void *,Name);
Sub func_00379B9C(Name,s32);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
const Matrix *func_0037A1CC(Sub *);
void ***func_00281870();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 func_0028197C(void ***,const Name &);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
Model *func_0027F8CC(s32,Name *,Matrix *,s32);
void **func_0023F4A0();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 func_0023F6C4(void **,Name *,Model *);
void **func_002410F8();
/* matching device: the call passes two more arguments than the definition reads. */
void func_00241200(s32 *,Name *,Model *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
void func_0023C3D8(s32,Name *);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 *func_002716BC();
s32 func_00271764();
/* matching device: caller-side types; the definition uses its own names for the same registers. */
s32 func_003713F8(void *,const Name *);
void func_002799B8(void *,void *);
/* matching device: the name is passed by value, which is a hidden pointer in the definition. */
void func_0038424C(s8 **,Name,s32);
void func_00383E00(void **,s32);
void func_0037C384(s32);
/* matching device: returns bool, so the byte stores do not alias other fields. */
bool func_0037BBAC(const char *);
f32 func_0037B960(const char *,f32);
/* matching device: caller-side types; the definition uses its own names for the same registers. */
f32 func_0036F4D4(s128 *);
void func_005BEF2C(Self *,Params *);
}

static inline void initList(Self *const self, const Allocator<f32> & = Allocator<f32>())
{
    self->list.start = 0;
    self->list.finish = 0;
    self->list.limit = 0;
}
static inline void initQueue(Self *const self, const Allocator<s32> & = Allocator<s32>())
{
    Deque *const queue = &self->queue;
    self->queue.map = 0;
    self->queue.size = 0;
    func_005BF998(&self->queue.start);
    func_005BF998(&self->queue.finish);
    func_005BF9AC(queue,0);
}
/* matching device: each row is stored as soon as it is computed, with the vector types that keep the row order. */
static inline Matrix DefaultMatrix()
{
    Matrix m;
    s128 z = (s128)0;
    v2di r3 = (v2di)__builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    m.r[3].q = (s128)r3;
    s128 r1 = (s128)__builtin_mips5900_pcpyud((v2di)r3, (v2di)z);
    m.r[1].q = (s128)r1;
    v4si r0 = (v4si)__builtin_mips5900_prot3w((v4si)r1);
    m.r[0].q = (s128)r0;
    v4si r2 = (v4si)__builtin_mips5900_prot3w((v4si)r0);
    m.r[2].q = (s128)r2;
    return m;
}
/* matching device: the same row order as above; the copy on return gives the caller its own temporary. */
static inline Matrix Identity()
{
    Matrix m;
    s128 z = (s128)0;
    v2di r3 = (v2di)__builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    m.r[3].q = (s128)r3;
    s128 r1 = (s128)__builtin_mips5900_pcpyud((v2di)r3, (v2di)z);
    m.r[1].q = (s128)r1;
    v4si r0 = (v4si)__builtin_mips5900_prot3w((v4si)r1);
    m.r[0].q = (s128)r0;
    v4si r2 = (v4si)__builtin_mips5900_prot3w((v4si)r0);
    m.r[2].q = (s128)r2;
    return Matrix(m);
}
/* matching device: rows are stored in the order they are computed, with the position row first. */
static inline Matrix Translate(Vec4 p)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)p.q, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    s128 z = 0;
    v2di r3 = __builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    m.r[3].q = (s128)w;
    s128 r1 = (s128)__builtin_mips5900_pcpyud(r3, (v2di)z);
    m.r[1].q = (s128)r1;
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    m.r[0].q = (s128)r0;
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[2].q = (s128)r2;
    return Matrix(m);
}
static inline s32 **makeOwner(Self *self)
{
    s32 **p = new s32 *;
    func_00378AEC(p,(s32)self);
    return p;
}

void func_005BEF2C(Self *const self,Params *p)
{
    func_0020AE70(self,D_00715F50,0xA80,&p->n20,5);
    self->vt = D_006B4400;
    self->vt84 = D_006B44F0;
    bool enabled = p->b24A;
    self->b88 = enabled;
    self->w90 = 9;
    self->w8C = 9;
    self->w94 = 0;
    self->b98 = enabled;
    func_00377FA4(self->track);
    self->params = *p;
    func_00379864(&self->sub4D0);
    func_00379864(&self->sub550);
    self->owner2 = 0;
    self->b5C4 = false;
    func_00441F40(&self->m5D0);
    func_0037A6DC(&self->f610,0.0f);
    func_00441F40(&self->m620);
    self->b680 = false;
    func_0037D5C0(self->sub684);
    self->w68C = p->w24C;
    func_0037A6DC(&self->f690,0.0f);
    self->b694 = true;
    self->f698 = 100.0f;
    initList(self);
    self->b6A8 = false;
    self->m6C0 = DefaultMatrix();
    self->w700 = (s32)func_00208F2C(func_0035AB88(D_00715F60));
    self->w704 = 0;
    initQueue(self);
    func_004432CC(self->sub730);
    func_0037A6DC(&self->f9C0,0.0f);
    self->v9D0 = vz;
    self->event = 0;
    self->listener = 0;
    func_00381CCC(&self->item,(s32)self);
    self->m9F0 = DefaultMatrix();
    self->vtA30 = D_006A3298;
    self->qA40 = 0;
    self->wA50 = 0;
    self->wA54 = 1;
    self->fA58 = 1.0f;
    self->fA5C = 1.0f;
    self->wA60 = 0;
    self->wA64 = 0;
    self->bA70 = false;
    self->wA74 = 0;
    self->bA78 = false;
    self->bA79 = false;
    func_00371EC0(&self->params);
    Manager *mgr = (Manager *)func_0037D348();
    func_0037C8B4(mgr->vt[2](mgr,D_00715F20),&self->params);
    self->f80 = 0.0f;
    self->current = Name();
    func_00377EF0(self->track,(s32)self);
    self->b482 = false;
    self->m5D0 = Identity();
    self->b480 = false;
    self->b481 = false;
    self->owner = makeOwner(self);
    {
        Object *obj = new Object;
        func_00378100(obj,func_0035AB88(D_00715F70));
        obj->vt = D_006B4448;
        func_00378C50(&obj->code);
        func_0037A6DC(&obj->f44,0.0f);
        func_0037A6DC(&obj->f48,0.0f);
        obj->flag = false;
        func_00378820(self->owner,obj);
    }
    Ref *ref = (Ref *)func_0027240C(D_00649D60,self->params.n60);
    s128 a = ref->a.q;
    /* matching device: hold the following loads back one step. */
    asm("" : "=r"(ref) : "0"(ref));
    s128 b = ref->b.q;
    self->a490.q = a;
    /* matching device: read the name argument only after the first axis is stored. */
    asm("" : "+m"(self->params.n60.q[0]), "+m"(self->params.n60.q[1]));
    s128 c = ref->c.q;
    self->a4A0.q = b;
    self->a4B0.q = c;
    self->pos.q = a;
    {
        Sub tmp = func_00379B9C(self->params.n60,1);
        self->sub4D0.a = tmp.a;
        self->sub4D0.b = tmp.b;
        self->sub4D0.c = tmp.c;
        self->sub4D0.m.r[0] = tmp.m.r[0];
        self->sub4D0.m.r[1] = tmp.m.r[1];
        self->sub4D0.m.r[2] = tmp.m.r[2];
        self->sub4D0.m.r[3] = tmp.m.r[3];
    }
    Matrix m = *func_0037A1CC(&self->sub4D0);
    self->model = func_0027F8CC(func_0028197C(func_00281870(),func_0035AB88(D_00715F80)),&p->n40,&m,0);
    func_0023F6C4(func_0023F4A0(),&p->n40,self->model);
    func_00241200((s32 *)func_002410F8(),&p->n40,self->model);
    if (!self->eq80(Name())) {
        Name n = self->params.n80;
        func_0023C3D8(self->model->id,&n);
        self->current = n;
    }
    self->owner2 = makeOwner(self);
    if (self->eq1A0(Name()) || self->eq1A0(func_0035AB88(D_00715F88))) {
        Object *obj = (Object *)::operator new(0x40);
        func_00378100(obj,func_0035AB88(D_00715F88));
        obj->vt = D_006B44B8;
        func_00378820(self->owner2,obj);
    } else if (self->eq1A0(func_0035AB88(D_00715FC0))) {
        Object *obj = new Object;
        func_00378100(obj,func_0035AB88(D_00715FC0));
        obj->vt = D_006B4480;
        obj->code = 2;
        f32 angle = func_0036F4D4(&D_00698E48);
        obj->f44 = (angle+angle)*3.141592741f;
        func_00378820(self->owner2,obj);
    }
    if (self->params.b249 && (u8)func_003713F8(func_002716BC(),&self->params.n20)) self->b5C4 = true;
    if (self->params.b248 && (u8)func_003713F8((void *)func_00271764(),&self->params.n20)) self->b5C4 = true;
    if (!self->eq220(Name())) {
        Sub tmp = func_00379B9C(self->params.n220,1);
        self->m620.r[0] = tmp.m.r[0];
        self->m620.r[1] = tmp.m.r[1];
        self->m620.r[2] = tmp.m.r[2];
        self->m620.r[3] = tmp.m.r[3];
    } else {
        self->m620 = Translate(self->sub4D0.a);
    }
    Handle *h = new Handle;
    h->id = -1;
    h->data = 0;
    self->handle = h;
    {
        /* matching device: read the key through a pointer so both halves share one base address. */
        const s128 *src = D_00715F30.q;
        Name key(src[0],src[1]);
        func_002799B8(self->handle,(void *)func_0028197C(func_00281870(),key));
    }
    self->w6B4 = 2;
    f32 value;
    func_0037A6DC(&value,10.0f);
    self->f9C0 = value;
    if (self->has2F0()) {
        s8 **event = new s8 *;
        func_0038424C(event,self->params.n2F0,0);
        self->event = event;
        Listener *l = new Listener;
        l->vt = D_006B4438;
        l->self = self;
        self->listener = l;
        func_00383E00((void **)self->event,(s32)l);
    }
    func_0037C384((s32)self);
    self->bA78 = func_0037BBAC(D_00715F90);
    self->bA79 = func_0037BBAC(D_00715FA0);
    self->fA7C = func_0037B960(D_00715FB0,500.0f);
}
