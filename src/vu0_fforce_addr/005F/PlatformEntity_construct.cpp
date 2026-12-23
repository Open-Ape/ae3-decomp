/* matching device: -mvu0-use-vf1-vf31 and -fforce-addr for matrix operations and field addresses. */
#include "game/entity/PlatformEntity.h"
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
/* A matrix. */
union Rows { s128 q[4]; float f[16]; };

struct Model { u8 pad[0x30]; u8 flag; u8 pad31[0xCB]; int id; };
struct Data { s128 pos, dir; Model *model; };
struct Handler { void (**vt)(Handler *, Data *); };
extern "C" {
extern char PlatformEntity_vtable[], D_006B5D78[], D_006B5D90[], D_006B5DA0[], D_006B5E00[];
extern char D_0071A750[], D_0071A760[], D_0071A768[], D_0071A770[], D_0071A788[], D_0071A798[];
extern Name D_0071A710, D_0071A730;
void Entity_construct_base(PlatformEntity *, const char *, int, Name *, int);
void func_00441F40(Rows *);
void ***func_00281870();
/* matching device: the name is passed by reference. */
s32 func_0028197C(void ***, const Name &) throw();
void Octaword_fromText(Name *,const char *) throw();
/* matching device: the owner is passed as a word and the references as pointers. */
Model *func_0027F8CC(s32,Name *,Rows *,s32);
void Timer_set(float *,float);
/* matching device: the three names are passed by address so that their stack slots can be reused. */
void func_003809E8(void *,Name *,Name *,Name *,float) throw();
void func_0037D5C0(void *);
void func_0037C0D8(const char *);
/* matching device: the returned name is written through an explicit result pointer. */
void func_0037BDC8(Name *,const char *,const char *) throw();
void func_00377FA4(void *);
void func_005F2340(void *);
void func_005F2354(void *,int);
void func_00377EF0(void *,PlatformEntity *);
void func_0025EA14(void *,int);
/* matching device: the result is read as an integer vector. */
v4si func_0044BD3C(f32,f32,f32,f32);
s32 func_00267F8C(Model *, Rows *);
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
void func_005F262C(void *,PlatformEntity *,void *);
void func_003851B8(void *,const Name &);
/* matching device: the word is the object pointer. */
void func_0037C384(PlatformEntity *);
f32 func_0037B960(const char *, float);
}
/* A vector with an empty constructor: a default-made one keeps whatever the stack held. */
struct Vector4 { s128 v; Vector4() {} };
static inline u8 noShapes(PlatformEntity *self) { return Eq128(self->settings.shapes.lo, 0) && Eq128(self->settings.shapes.hi, 0); }
#define REPEAT4(x) x x x x
struct BaseAction { void *vt; PlatformEntity *owner; };
struct Action { void *vt; PlatformEntity *owner; f32 timer, duration; };

static inline const Name &clear(Name &n)
{
    n.q[0] = 0;
    n.q[1] = 0;
    return n;
}

/* matching device: write the two halves through the matrix union, so the later field stores stay behind them. */
static inline const Name &clearShared(Name &n)
{
    ((Rows &)n).q[0] = 0;
    ((Rows &)n).q[1] = 0;
    return n;
}

static inline void identity(Rows &work, Rows &out)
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
static inline void identityRows(Rows &work, Rows &out)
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

extern "C" void PlatformEntity_construct(PlatformEntity *self, PlatformEntitySettings *incoming_p)
{
    PlatformEntitySettings *p = incoming_p;
    Entity_construct_base(self,D_0071A750,sizeof(PlatformEntity),(Name *)&p->name,5);
    *(void **)self=PlatformEntity_vtable;
    self->trigger.vtable=D_006B5D78;
    self->trigger.on=false;
    self->trigger.f0C=9;
    self->trigger.f08=9;
    self->trigger.time=0;
    self->trigger.next=false;
    self->settings=*p;
    Rows matrix, work;
    Name type;
    /* matching device: an unused local keeps the hole in the stack frame. */
    Rows unused;
    Name left, right, end;
    identity(work,matrix);
    {
        /* matching device: 320 dead assignments. The compiler forgets known addresses after every
           1000 instructions, and this puts that point just before the last identity matrix. */
        int step;
        REPEAT4(REPEAT4(REPEAT4(REPEAT4(step = 1;) step = 1;)))
    }
    void ***registry=func_00281870();
    Octaword_fromText(&type,D_0071A760);
    s32 h=func_0028197C(registry,type);
    self->model=func_0027F8CC(h,(Name *)&p->model,&matrix,0);
    s128 pos=m2c_ee_vec4_bits(0,0,0,1);
    self->place.position=(simd::Vector)pos;
    s128 dir=m2c_ee_vec4_bits(0,0,1,0);
    self->place.direction=(simd::Vector)dir;
    self->place.model=self->model;
    Timer_set(&self->time,0.f);
    Timer_set(&self->touchTime,1000.f);
    Rows *first=(Rows *)self->local;
    Rows *second=(Rows *)self->change;
    func_00441F40(first);
    func_00441F40(second);
    /* matching device: the player address is made before the names are copied. */
    u8 *player=self->mover;
    left=(Name &)p->f090;
    right=(Name &)p->path;
    end=(Name &)p->f1D0;
    func_003809E8(player,&left,&right,&end,p->f0D0);
    Timer_set(&self->animationTime,0.f);
    self->plugin=0;
    identity(work,*(Rows *)self->base);
    self->updates=0;
    self->frames=0;
    func_0037D5C0(self->messages);
    self->visible=true;
    identityRows(work,*(Rows *)self->world);
    self->f470=true;
    self->motionEvents[0]=0;
    self->motionEvents[1]=0;
    self->motionEvents[2]=0;
    self->motionEvents[3]=0;
    *(s128 *)&self->movement=(s128)vz;
    self->shapes=0;
    self->ride.vtable=D_006B5D90;
    self->ride.owner=self;
    (Name &)self->ride.f10=clearShared(end);
    self->ride.pending=false;
    func_0037C0D8((const char *)&p->name);
    func_0037BDC8(&right,D_0071A770,D_0071A768);
    (Name &)self->ride.monkey=right;
    self->soundHolder=0;
    func_00377FA4(self->transmitter);
    self->history.map=0;
    self->history.capacity=0;
    func_005F2340(&self->history.begin);
    func_005F2340(&self->history.end);
    func_005F2354(&self->history,0);
    self->snap=0;
    self->f5BC=true;
    identity(work,*(Rows *)self->dragBase);
    self->nearDistance=300.f;
    func_00377EF0(self->transmitter,self);
    func_0025EA14(self->motionEvents,2);
    func_00441F40(&matrix);
    Vec scale=(Vec)func_0044BD3C(0.f,0.f,0.f,0.f);
    /* matching device: the first argument is read before the matrix rows are stored. */
    Model *model=(Model *)self->model;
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
    ((Model *)self->model)->flag=0;
    if (((Name &)self->settings.animation).ne(clear(end))) func_0023C3D8(((Model *)self->model)->id,(Name *)&self->settings.animation);
    /* matching device: an unused local keeps the 16-byte hole in the stack frame. */
    u8 hole[16];
    Data data;
    data.pos=pos;
    data.dir=Vector4().v;
    data.model=(Model *)self->model;
    (Data &)self->place=data;
    Handler *cb=(Handler *)self->settings.listener;
    if (cb) cb->vt[0](cb,(Data *)&self->place);
    self->path=func_0025F14C(func_0025F0CC(), (Name *)&p->path);
    void *task=_Znwj(4);
    func_0025F5DC(task,self->path);
    self->pathMotion=task;
    func_0023F6C4(func_0023F4A0(),(Name *)&p->model,(Model *)self->model);
    func_00241200((s32 *)func_002410F8(),(Name *)&p->model,(Model *)self->model);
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
        ((Rows *)self->local)->q[0]=work.q[0];
        first->q[1]=work.q[1];
        first->q[2]=work.q[2];
        first->q[3]=work.q[3];
        second->q[0]=((Rows *)self->local)->q[0];
        second->q[1]=((Rows *)self->local)->q[1];
        second->q[2]=((Rows *)self->local)->q[2];
        second->q[3]=((Rows *)self->local)->q[3];
    }
    if (((Name &)self->settings.trigger).ne(clear(end))) {
        right=(Name &)self->settings.trigger;
        func_0037FF94(self->mover,&right);
    }
    if (((Name &)self->settings.roller).differs(clear(end))) {
        right=(Name &)self->settings.roller;
        func_0037FFDC(self->mover,&right);
    }
    func_00380024(self->mover,self->settings.f140);
    if (((Name &)self->settings.plugin).differs(clear(end))) {
        /* matching device: set the zero one block before the timers, so each call rebuilds it. */
        f32 zero=0.f;
        if (((Name &)self->settings.plugin).is(end=D_0071A710)) {
            Action *a=(Action *)_Znwj(sizeof(Action));
            a->owner=self;
            a->vt=D_006B5DA0;
            Timer_set(&a->timer,zero);
            Timer_set(&a->duration,zero);
            f32 timer;
            Timer_set(&timer,zero);
            a->timer=timer;
            self->plugin=(BaseAction *)a;
        } else if (((Name &)self->settings.plugin).is(right=D_0071A730)) {
            void *a=_Znwj(0x1A0);
            func_005F262C(a,self,self->settings.pluginSettings);
            self->plugin=(BaseAction *)a;
        }
    } else {
        BaseAction *a=(BaseAction *)_Znwj(sizeof(BaseAction));
        *(BaseAction **)&self->plugin=a;
        a->owner=self;
        a->vt=D_006B5E00;
    }
    if (!noShapes(self)) {
        Octaword_fromText(&right,D_0071A788);
        end=(Name &)self->settings.shapes;
        void *link=_Znwj(0x30);
        func_003851B8(link,end);
        self->shapes=link;
    } else self->shapes=0;
    func_0037C384(self);
    self->nearDistance=func_0037B960(D_0071A798,300.f);
}
