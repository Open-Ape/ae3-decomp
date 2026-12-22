/* matching device: -mvu0-use-vf1-vf31 and -fforce-addr for matrix operations and field addresses. */
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

#include "m2c_ee_packed.h"

static inline s32 Eq128(s128 a, s128 b)
{
    u64 different = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: test all four packed lanes with one unsigned comparison. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

static inline s32 Same128(s128 a, s128 b)
{
    s32 result;
    /* matching device: invert and test the packed comparison mask as one unit. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"((u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b))));
    return result;
}

struct Name {
    s128 q[2];
    bool eq(const Name &n) const { return Eq128(q[0],n.q[0]) && Eq128(q[1],n.q[1]); }
    bool differs(const Name &n) const { return !same(n); }
    /* matching device: the later empty-name tests use the paired form of the comparison. */
    bool same(const Name &n) const { return Same128(q[0],n.q[0]) && Same128(q[1],n.q[1]); }
    bool ne(const Name &n) const { return !eq(n); }
    bool is(const Name &n) const { return Eq128(q[0],n.q[0]) && Eq128(q[1],n.q[1]); }
};

typedef float Vec __attribute__((vector_size(16)));
/* matching device: retain the explicit EE register assignment. */
register Vec vz asm("vf0");
union Matrix { s128 q[4]; float f[16]; };

struct Model { u8 pad[0x30]; u8 flag; u8 pad31[0xCB]; int id; };
struct Data { s128 pos, dir; Model *model; };
struct Handler { void (**vt)(Handler *, Data *); };
struct Params {
    u8 p0[0x20];
    Name base, key, anim;
    Handler *handler;
    u8 p84[12];
    Name n90, nB0;
    float d0;
    u8 pd4[12];
    Name nE0, n100;
    u8 p120[0x20];
    float f140;
    u8 p144[12];
    Name kind;
    u8 extra[0x60];
    Name n1D0;
    u8 p1F0[0x30];
    Name n220;
};
struct Self {
    void *vt;
    u8 pad4[0x54];
    void *vt58;
    bool enabled;
    s32 w60, w64;
    f32 f68;
    bool mirror;
    Params params;
    Model *model;
    Data data;
    int index;
    float t0, t1;
    Matrix a,b;
    u8 player[0x30];
    float elapsed;
    struct BaseAction *action;
    Matrix mat;
    void *task;
    int x,y;
    u8 aux[8];
    bool active;
    Matrix next;
    int w460[4];
    bool b470;
    s128 normal;
    void *link;
    u8 gap494[12];
    void *vt4A0;
    Self *owner;
    Name empty;
    Name name;
    bool b4F0;
    u8 gap[15];
    int w500;
    u8 gap504[12];
    u8 handle[128];
    int w590,w594;
    u8 a598[16], a5A8[16];
    int w5B8;
    bool b5BC;
    Matrix last;
    float value;
    u8 noLink() { return Eq128(params.n220.q[0], 0) && Eq128(params.n220.q[1], 0); }
};
extern "C" {
extern char D_006B5D40[], D_006B5D78[], D_006B5D90[], D_006B5DA0[], D_006B5E00[];
extern char D_0071A750[], D_0071A760[], D_0071A768[], D_0071A770[], D_0071A788[], D_0071A798[];
extern Name D_0071A710, D_0071A730;
void func_0020AE70(Self *, const char *, int, Name *, int);
void func_00441F40(Matrix *);
void ***func_00281870();
/* matching device: the name is passed by reference. */
s32 func_0028197C(void ***, const Name &) throw();
void func_0035AB88(Name *,const char *) throw();
/* matching device: the owner is passed as a word and the references as pointers. */
Model *func_0027F8CC(s32,Name *,Matrix *,s32);
void func_0037A6DC(float *,float);
/* matching device: the three names are passed by address so that their stack slots can be reused. */
void func_003809E8(void *,Name *,Name *,Name *,float) throw();
void func_0037D5C0(void *);
void func_0037C0D8(const char *);
/* matching device: the returned name is written through an explicit result pointer. */
void func_0037BDC8(Name *,const char *,const char *) throw();
void func_00377FA4(void *);
void func_005F2340(void *);
void func_005F2354(void *,int);
void func_00377EF0(void *,Self *);
void func_0025EA14(void *,int);
/* matching device: the result is read as an integer vector. */
v4si func_0044BD3C(f32,f32,f32,f32);
s32 func_00267F8C(Model *, Matrix *);
/* matching device: the second word is a name pointer. */
void func_0023C3D8(s32,Name *);
void *func_0025F0CC();
/* matching device: the second word is a name pointer. */
s32 func_0025F14C(void *,Name *);
void *_Znwj(unsigned);
void func_0025F5DC(void *,int);
void **func_0023F4A0();
/* matching device: the words are a name and a model pointer. */
s32 func_0023F6C4(void **, Name *, Model *);
void **func_002410F8();
/* matching device: the name and model are also set up in the registers that the definition ignores. */
void func_00241200(s32 *, Name *, Model *);
/* matching device: the name copy is passed by address. */
void func_0037FF94(void *,const Name *) throw();
/* matching device: the name copy is passed by address. */
void func_0037FFDC(void *,const Name *) throw();
void func_00380024(void *,f32);
/* matching device: the owner word is an object pointer. */
void func_005F262C(void *,Self *,void *);
void func_003851B8(void *,const Name &);
/* matching device: the word is the object pointer. */
void func_0037C384(Self *);
f32 func_0037B960(const char *, float);
}
/* A vector with an empty constructor: a default-made one keeps whatever the stack held. */
struct Vector4 { s128 v; Vector4() {} };
#define REPEAT4(x) x x x x
struct BaseAction { void *vt; Self *owner; };
struct Action { void *vt; Self *owner; f32 timer, duration; };

static inline const Name &clear(Name &n)
{
    n.q[0] = 0;
    n.q[1] = 0;
    return n;
}

/* matching device: write the two halves through the matrix union, so the later field stores stay behind them. */
static inline const Name &clearShared(Name &n)
{
    ((Matrix &)n).q[0] = 0;
    ((Matrix &)n).q[1] = 0;
    return n;
}

static inline void identity(Matrix &work, Matrix &out)
{
    func_00441F40(&work);
    s128 t = m2c_ee_prot3w((s128)vz);
    s128 w = m2c_ee_pcpyud(0, t);
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    work.q[1] = y;
    work.q[3] = w;
    work.q[0] = x;
    work.q[2] = z;
    out.q[1] = y;
    out.q[3] = w;
    out.q[0] = x;
    out.q[2] = z;
}

/* matching device: write plain quadwords, so the stack slots are known not to overlap the rows. */
static inline void identityRows(Matrix &work, Matrix &out)
{
    func_00441F40(&work);
    s128 t = m2c_ee_prot3w((s128)vz);
    s128 w = m2c_ee_pcpyud(0, t);
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    *(s128 *)&work.q[3] = w;
    *(s128 *)&work.q[1] = y;
    *(s128 *)&work.q[0] = x;
    *(s128 *)&work.q[2] = z;
    *(s128 *)&out.q[3] = w;
    *(s128 *)&out.q[1] = y;
    *(s128 *)&out.q[0] = x;
    *(s128 *)&out.q[2] = z;
}

extern "C" void func_005F1A40(Self *self, Params *incoming_p)
{
    Params *p = incoming_p;
    func_0020AE70(self,D_0071A750,sizeof(Self),&p->base,5);
    self->vt=D_006B5D40;
    self->vt58=D_006B5D78;
    self->enabled=false;
    self->w64=9;
    self->w60=9;
    self->f68=0;
    self->mirror=false;
    self->params=*p;
    Matrix matrix, work;
    Name type;
    /* matching device: an unused local keeps the hole in the stack frame. */
    Matrix unused;
    Name left, right, end;
    identity(work,matrix);
    {
        /* matching device: 320 dead assignments. The compiler forgets known addresses after every
           1000 instructions, and this puts that point just before the last identity matrix. */
        int step;
        REPEAT4(REPEAT4(REPEAT4(REPEAT4(step = 1;) step = 1;)))
    }
    void ***registry=func_00281870();
    func_0035AB88(&type,D_0071A760);
    s32 h=func_0028197C(registry,type);
    self->model=func_0027F8CC(h,&p->key,&matrix,0);
    s128 pos=m2c_ee_vec4_bits(0,0,0,1);
    self->data.pos=pos;
    s128 dir=m2c_ee_vec4_bits(0,0,1,0);
    self->data.dir=dir;
    self->data.model=self->model;
    func_0037A6DC(&self->t0,0.f);
    func_0037A6DC(&self->t1,1000.f);
    Matrix *first=&self->a;
    Matrix *second=&self->b;
    func_00441F40(first);
    func_00441F40(second);
    /* matching device: the player address is made before the names are copied. */
    u8 *player=self->player;
    left=p->n90;
    right=p->nB0;
    end=p->n1D0;
    func_003809E8(player,&left,&right,&end,p->d0);
    func_0037A6DC(&self->elapsed,0.f);
    self->action=0;
    identity(work,self->mat);
    self->x=0;
    self->y=0;
    func_0037D5C0(self->aux);
    self->active=true;
    identityRows(work,self->next);
    self->b470=true;
    self->w460[0]=0;
    self->w460[1]=0;
    self->w460[2]=0;
    self->w460[3]=0;
    self->normal=(s128)vz;
    self->link=0;
    self->vt4A0=D_006B5D90;
    self->owner=self;
    self->empty=clearShared(end);
    self->b4F0=false;
    func_0037C0D8((const char *)&p->base);
    func_0037BDC8(&right,D_0071A770,D_0071A768);
    self->name=right;
    self->w500=0;
    func_00377FA4(self->handle);
    self->w590=0;
    self->w594=0;
    func_005F2340(self->a598);
    func_005F2340(self->a5A8);
    func_005F2354(&self->w590,0);
    self->w5B8=0;
    self->b5BC=true;
    identity(work,self->last);
    self->value=300.f;
    func_00377EF0(self->handle,self);
    func_0025EA14(self->w460,2);
    func_00441F40(&matrix);
    Vec scale=(Vec)func_0044BD3C(0.f,0.f,0.f,0.f);
    /* matching device: the first argument is read before the matrix rows are stored. */
    Model *model=self->model;
    Vec x=__builtin_mips5900_vsub(14,scale,scale,scale);
    Vec y=__builtin_mips5900_vsub(13,scale,scale,scale);
    Vec z=__builtin_mips5900_vsub(11,scale,scale,scale);
    *(Vec *)&matrix.q[0]=x;
    *(Vec *)&work.q[0]=x;
    *(Vec *)&matrix.q[1]=y;
    *(Vec *)&work.q[3]=vz;
    *(Vec *)&work.q[1]=y;
    *(Vec *)&matrix.q[2]=z;
    *(Vec *)&work.q[2]=z;
    *(Vec *)&matrix.q[3]=vz;
    func_00267F8C(model,&work);
    self->model->flag=0;
    if (self->params.anim.ne(clear(end))) func_0023C3D8(self->model->id,&self->params.anim);
    /* matching device: an unused local keeps the 16-byte hole in the stack frame. */
    u8 hole[16];
    Data data;
    data.pos=pos;
    data.dir=Vector4().v;
    data.model=self->model;
    self->data=data;
    Handler *cb=self->params.handler;
    if (cb) cb->vt[0](cb,&self->data);
    self->index=func_0025F14C(func_0025F0CC(), &p->nB0);
    void *task=_Znwj(4);
    func_0025F5DC(task,self->index);
    self->task=task;
    func_0023F6C4(func_0023F4A0(),&p->key,self->model);
    func_00241200((s32 *)func_002410F8(),&p->key,self->model);
    func_00441F40(&matrix);
    {
        s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vz));
        s128 y = m2c_ee_pcpyud(w, 0);
        s128 x = m2c_ee_prot3w(y);
        s128 z = m2c_ee_prot3w(x);
        matrix.q[1]=y;
        matrix.q[3]=w;
        matrix.q[0]=x;
        matrix.q[2]=z;
        work.q[0]=x;
        work.q[1]=y;
        work.q[2]=z;
        work.q[3]=w;
        self->a.q[0]=work.q[0];
        first->q[1]=work.q[1];
        first->q[2]=work.q[2];
        first->q[3]=work.q[3];
        second->q[0]=self->a.q[0];
        second->q[1]=self->a.q[1];
        second->q[2]=self->a.q[2];
        second->q[3]=self->a.q[3];
    }
    if (self->params.nE0.ne(clear(end))) {
        right=self->params.nE0;
        func_0037FF94(self->player,&right);
    }
    if (self->params.n100.differs(clear(end))) {
        right=self->params.n100;
        func_0037FFDC(self->player,&right);
    }
    func_00380024(self->player,self->params.f140);
    if (self->params.kind.differs(clear(end))) {
        /* matching device: set the zero one block before the timers, so each call rebuilds it. */
        f32 zero=0.f;
        if (self->params.kind.is(end=D_0071A710)) {
            Action *a=(Action *)_Znwj(sizeof(Action));
            a->owner=self;
            a->vt=D_006B5DA0;
            func_0037A6DC(&a->timer,zero);
            func_0037A6DC(&a->duration,zero);
            f32 timer;
            func_0037A6DC(&timer,zero);
            a->timer=timer;
            self->action=(BaseAction *)a;
        } else if (self->params.kind.is(right=D_0071A730)) {
            void *a=_Znwj(0x1A0);
            func_005F262C(a,self,self->params.extra);
            self->action=(BaseAction *)a;
        }
    } else {
        BaseAction *a=(BaseAction *)_Znwj(sizeof(BaseAction));
        self->action=a;
        a->owner=self;
        a->vt=D_006B5E00;
    }
    if (!self->noLink()) {
        func_0035AB88(&right,D_0071A788);
        end=self->params.n220;
        void *link=_Znwj(0x30);
        func_003851B8(link,end);
        self->link=link;
    } else self->link=0;
    func_0037C384(self);
    self->value=func_0037B960(D_0071A798,300.f);
}
