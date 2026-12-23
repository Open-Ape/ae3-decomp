/* matching device: -mvu0-use-vf1-vf31 makes the vector register file available. */
#include "common.h"
#include "m2c_ee_packed.h"
typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
    Name() { ((v4si *)q)[0] = (v4si)(s128)0; ((v4si *)q)[1] = (v4si)(s128)0; }
};

static inline bool Eq128(s128 a, s128 b)
{
    u64 bits = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: the all-lanes test keeps its result in a register before the branch. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

/* matching device: VF0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Vec4 { u128 q; Vec4() {} };
struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Params {
    Name n00,n20,n40,n60,n80,nA0;
    f32 fC0, fC4;
    bool bC8;
    Name nD0;
    u8 padF0[0x50];
};
struct Model { u8 pad[0xFC]; s32 fFC; };
struct Pair { v4sf *a, *b; f32 len; };
struct Point {
    u8 pad[0x20];
    Pair x,y;
    u8 gap[0xE4-0x38];
    bool fixed;
    u8 end[11];
};
struct Place { Vec4 position, normal; };
struct Quad { u8 data[0x60]; };
struct Track { char pad[3]; bool active; char data[0x7C]; };
struct Marker {
    Vec4 p,axis;
    Model *model;
    Marker(Model *m, u128 o, u128 a) { p.q = o; axis.q = a; model = m; }
};
struct Self {
    void *vt;
    u8 pad[0x54];
    void **f58;
    void *vt5C;
    bool b60;
    s32 w64,w68,w6C;
    bool b70;
    Params params;
    Model *model;
    Marker marker;
    s32 id;
    f32 f204,f208;
    Matrix a,b;
    f32 f290;
    void **item;
    f32 f298;
    Quad *quad;
    Point *points[4];
    f32 f2B0,f2B4,f2B8;
    v4sf v2C0;
    f32 f2D0;
    bool b2D4;
    s32 fields[8];
    f32 f2F8,f2FC,f300;
    s32 w304,w308;
    f32 f30C;
    bool b310;
    f32 f314,f318,f31C,f320;
    bool b324;
    f32 f328;
    bool b32C;
    v4sf v330,v340;
    bool b350;
    Matrix m360;
    s32 w3A0;
    u8 pad3A4[12];
    Track track;
    bool emptyD0() const {
        return Eq128(params.nD0.q[0], 0) && Eq128(params.nD0.q[1], 0);
    }
    s32 not60(const Name &k) const {
        u64 bits = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(params.n60.q[0], (s128)((const v4si *)&k)[0]));
        s32 first, both;
        /* matching device: same lane test as Eq128; the unused second output
           keeps the clear of `both` after the test. */
        asm("sltiu %0,%2,1" : "=r"(first), "=r"(both) : "r"(~bits));
        both = 0;
        if (first) both = Eq128(params.n60.q[1], (s128)((const v4si *)&k)[1]);
        return both ^ 1;
    }
};
extern "C" {
extern char D_00717078[], D_00717080[];
extern void *D_006B47C0[], *D_006B47F8[];
void func_0020AE70(void *,const char *,u32,void *,s32);
void func_00372418(void ***);
void ***func_00281870();
s32 func_0028197C(void ***,const Name &);
Name func_0035AB88(const char *);
Model *func_0027F8CC(s32,Name *,const Matrix &,s32);
void func_0037A6DC(f32 *,f32);
void func_00441F40(Matrix *);
void func_00377FA4(Track *);
void func_00377EF0(char *,int);
void func_00377E50(Track *,Name *,int);
void func_0023C3D8(s32,Name *);
s32 *func_0025F0CC();
s32 func_0025F14C(s32 *,Name *);
void func_003809E8(void **,Name,Name,Name,f32);
void func_00380024(void **,f32);
void **func_0023F4A0();
s32 func_0023F6C4(void **,Name *,Model *);
void **func_002410F8();
/* matching device: this caller also passes the name and the model. */
void func_00241200(s32 *,Name *,Model *);
void func_005CB68C(Point *,Place *);
void func_003724E4(Pair *);
void func_005CB808(Quad *,Point *,Point *,Point *,Point *);
void func_005CAF8C(Self *,Params *);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Matrix Identity()
{
    Matrix m;
    v2di z = (v2di)(__int128_t)0;
    u128 r3 = (u128)__builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((v2di)r3, z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.r[3].q = (u128)r3;
    m.r[1].q = (u128)r1;
    m.r[0].q = (u128)r0;
    m.r[2].q = (u128)r2;
    return Matrix(m);
}

static inline void link(Point *p,Point *x,Point *y)
{
    p->x.b = (v4sf *)x;
    p->y.b = (v4sf *)y;
    func_003724E4(&p->x);
    func_003724E4(&p->y);
}

void func_005CAF8C(Self *self,Params *p)
{
    v4si offset;
    func_0020AE70(self,D_00717078,0x430,&p->n20,5);
    self->vt = D_006B47C0;
    func_00372418(&self->f58);
    self->vt5C = D_006B47F8;
    self->b60 = false;
    self->w68 = 9;
    self->w64 = 9;
    self->w6C = 0;
    self->b70 = false;
    self->params = *p;
    self->model = func_0027F8CC(func_0028197C(func_00281870(),func_0035AB88(D_00717080)),&p->n40,Identity(),0);
    f32 one = 1.0f;
    self->marker.model = self->model;
    u128 origin = pack(0.0f,0.0f,0.0f,one);
    self->marker.p.q = origin;
    self->marker.axis.q = pack(0.0f,0.0f,one,0.0f);
    func_0037A6DC(&self->f204,0.0f);
    func_0037A6DC(&self->f208,1000.0f);
    func_00441F40(&self->a);
    func_00441F40(&self->b);
    func_0037A6DC(&self->f290,0.0f);
    self->item = 0;
    func_0037A6DC(&self->f298,0.0f);
    self->quad = 0;
    func_0037A6DC(&self->f2B0,0.0f);
    func_0037A6DC(&self->f2B4,0.0f);
    self->v2C0 = vz;
    self->f2D0 = 0.0f;
    self->b2D4 = false;
    self->fields[0] = 0;
    self->fields[1] = 0;
    self->fields[2] = 0;
    self->fields[3] = 0;
    self->fields[4] = 0;
    self->fields[5] = 0;
    self->fields[6] = 0;
    self->fields[7] = 0;
    self->f2F8 = 0.0f;
    self->f2FC = 0.0f;
    self->f300 = 0.0f;
    self->w304 = 0;
    func_0037A6DC(&self->f30C,0.0f);
    self->b310 = false;
    func_0037A6DC(&self->f314,0.0f);
    self->f318 = 0.0f;
    self->f31C = 0.0f;
    self->b324 = false;
    self->f328 = 0.0f;
    self->b32C = false;
    self->b350 = false;
    func_00441F40(&self->m360);
    self->w3A0 = 0;
    func_00377FA4(&self->track);
    func_00377EF0((char *)&self->track,(s32)self);
    Name *trackName = &self->params.nD0;
    if (!self->emptyD0()) {
        self->track.active = true;
        func_00377E50(&self->track,trackName,1);
    }
    self->points[0] = self->points[1] = self->points[2] = self->points[3] = 0;
    self->m360 = Identity();
    self->v330 = self->v340 = vz;
    self->f2B8 = 0.0f;
    /* matching device: an unused local keeps the retail stack slot of `angle`. */
    s32 spare[4];
    f32 angle;
    func_0037A6DC(&angle,self->params.fC0);
    self->f2B0 = angle;
    Name *name = &self->params.n60;
    if (self->not60(Name())) func_0023C3D8(self->model->fFC,name);
    /* The original reads offset before it is set here: only the loop below sets it. */
    self->marker = Marker(self->model,origin,(u128)offset);
    self->id = func_0025F14C(func_0025F0CC(),&p->n80);
    if (self->id != -1) {
        void **item = (void **)::operator new(0x30);
        func_003809E8(item,p->nA0,p->n80,Name(),p->fC0);
        self->item = item;
        func_00380024(item,self->params.fC4);
    }
    func_0023F6C4(func_0023F4A0(),&p->n40,self->model);
    func_00241200((s32 *)func_002410F8(),&p->n40,self->model);
    self->a = Identity();
    self->b = self->a;
    if (self->params.bC8) {
        s128 center = pack(-493.0f,-35.0f,1469.0f,one);
        f32 width = 10.0f;
        f32 depth = 10.0f;
        for (int i=0;i<4;++i) {
            if (i == 0) offset = (v4si)pack(-10.0f,0.0f,depth,0.0f);
            else if (i == 1) offset = (v4si)pack(width,0.0f,depth,0.0f);
            else if (i == 2) offset = (v4si)pack(-10.0f,0.0f,-10.0f,0.0f);
            else if (i == 3) offset = (v4si)pack(width,0.0f,-10.0f,0.0f);
            v4sf v = __builtin_mips5900_vadd(15,(v4sf)center,(v4sf)offset,v);
            Place pos;
            pos.position.q = (u128)v;
            s128 q = pos.position.q;
            pos.position.q = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(0x3F800000,q)),q);
            Point *node = new Point;
            func_005CB68C(node,&pos);
            self->points[i] = node;
        }
        link(self->points[0],self->points[1],self->points[2]);
        link(self->points[1],self->points[0],self->points[3]);
        link(self->points[2],self->points[0],self->points[3]);
        link(self->points[3],self->points[1],self->points[2]);
        Quad *quad = new Quad;
        func_005CB808(quad,self->points[0],self->points[1],self->points[2],self->points[3]);
        self->quad = quad;
        self->points[0]->fixed = self->points[1]->fixed = true;
    }
}
