/* matching device: -mvu0-use-vf1-vf31 and -fforce-addr for matrix operations and field addresses. */
#include "game/entity/PlatformEntity.h"
#include "name_compare.h"
typedef int v4si __attribute__((vector_size(16)));

#include "m2c_ee_packed.h"

struct Name {
    s128 q[2];
    bool eq(const Name &n) const { return sameName(q[0], n.q[0]) && sameName(q[1], n.q[1]); }
    bool differs(const Name &n) const { return !same(n); }
    /* matching device: the later empty-name tests use the paired form of the comparison. */
    bool same(const Name &n) const { return sameNameAsm2(q[0], n.q[0]) && sameNameAsm2(q[1], n.q[1]); }
    bool ne(const Name &n) const { return !eq(n); }
    bool is(const Name &n) const { return sameName(q[0], n.q[0]) && sameName(q[1], n.q[1]); }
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
extern char PlatformEntity_vtable[], PlatformTrigger_vtable[], PlatformMonkeyRide_vtable[], EscalatorPlugin_vtable[], PlatformPlugin_vtable[];
extern char D_0071A750[], D_0071A760[], D_0071A768[], D_0071A770[], D_0071A788[], D_0071A798[];
extern Name D_0071A710, D_0071A730;
void Entity_construct_base(PlatformEntity *, const char *, int, Name *, int);
void Matrix_construct(Rows *);
void ***getSceneManager();
/* matching device: the name is passed by reference. */
s32 SceneManager_find(void ***, const Name &) throw();
void Octaword_fromText(Name *,const char *) throw();
/* matching device: the owner is passed as a word and the references as pointers. */
Model *Scene_createModel(s32,Name *,Rows *,s32);
void Timer_set(float *,float);
/* matching device: the three names are passed by address so that their stack slots can be reused. */
void PathMotion_construct(void *,Name *,Name *,Name *,float) throw();
void MessagePipe_construct(void *);
void luaParam_setNamespace(const char *);
/* matching device: the returned name is written through an explicit result pointer. */
void luaParam_getName(Name *,const char *,const char *) throw();
void InfTransmitter_construct(void *);
void deque_constructIterator_PlatformMatrix(void *);
void deque_initializeMap_PlatformMatrix(void *,int);
void InfTransmitter_setOwner(void *,PlatformEntity *);
void MotionEventSlots_reserveEffects(void *,int);
/* matching device: the result is read as an integer vector. */
v4si simd_Vector_make(f32,f32,f32,f32);
s32 Model_setMatrix(Model *, Rows *);
/* matching device: the second word is a name pointer. */
void Animator_setMotionByName(s32,Name *);
void *getMotionTable();
/* matching device: the second word is a name pointer. */
s32 MotionTable_find(void *,Name *);
void *_Znwj(unsigned);
void I3dMotionHandle_construct(void *,int);
void **getShapeFiles();
/* matching device: the words are a name and a model pointer. */
s32 ShapeFiles_applyTo(void **, Name *, Model *);
void **getCollisionMeshes();
/* matching device: the name and model are also set up in the registers that the definition ignores. */
void CollisionMeshes_attachTo(s32 *, Name *, Model *);
/* matching device: the name copy is passed by address. */
void PathMotion_setDriver(void *,const Name *) throw();
/* matching device: the name copy is passed by address. */
void PathMotion_setStartTrigger(void *,const Name *) throw();
void PathMotion_setSpeed(void *,f32);
/* matching device: the owner word is an object pointer. */
void FloatFlorePlugin_construct(void *,PlatformEntity *,void *);
void TrapShadow_construct(void *,const Name &);
/* matching device: the word is the object pointer. */
void luaParam_setNamespaceFromEntity(PlatformEntity *);
f32 luaParam_getNumber(const char *, float);
}
/* A vector with an empty constructor: a default-made one keeps whatever the stack held. */
struct Vector4 { s128 v; Vector4() {} };
static inline u8 noShapes(PlatformEntity *self) { return emptyName(self->settings.shapes.lo) && emptyName(self->settings.shapes.hi); }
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
    Matrix_construct(&work);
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
    Matrix_construct(&work);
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
    self->trigger.vtable = (const TriggerPartMethods *)PlatformTrigger_vtable;
    self->trigger.on=false;
    self->trigger.f0C=9;
    self->trigger.f08=9;
    self->trigger.value=0;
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
    void ***registry=getSceneManager();
    Octaword_fromText(&type,D_0071A760);
    s32 h=SceneManager_find(registry,type);
    self->model=Scene_createModel(h,(Name *)&p->model,&matrix,0);
    s128 pos=m2c_ee_vec4_bits(0,0,0,1);
    self->place.position=pos;
    s128 dir=m2c_ee_vec4_bits(0,0,1,0);
    self->place.direction=dir;
    self->place.model=self->model;
    Timer_set(&self->time,0.f);
    Timer_set(&self->touchTime,1000.f);
    Rows *first=(Rows *)self->local;
    Rows *second=(Rows *)self->change;
    Matrix_construct(first);
    Matrix_construct(second);
    /* matching device: the player address is made before the names are copied. */
    u8 *player=self->mover;
    left=(Name &)p->f090;
    right=(Name &)p->path;
    end=(Name &)p->f1D0;
    PathMotion_construct(player,&left,&right,&end,p->f0D0);
    Timer_set(&self->animationTime,0.f);
    self->plugin=0;
    identity(work,*(Rows *)self->base);
    self->updates=0;
    self->frames=0;
    MessagePipe_construct(self->messages);
    self->visible=true;
    identityRows(work,*(Rows *)self->world);
    self->f470=true;
    self->motionEvents[0]=0;
    self->motionEvents[1]=0;
    self->motionEvents[2]=0;
    self->motionEvents[3]=0;
    self->movement=(s128)vz;
    self->shapes=0;
    self->ride.vtable=PlatformMonkeyRide_vtable;
    self->ride.owner=self;
    (Name &)self->ride.f10=clearShared(end);
    self->ride.pending=false;
    luaParam_setNamespace((const char *)&p->name);
    luaParam_getName(&right,D_0071A770,D_0071A768);
    (Name &)self->ride.monkey=right;
    self->soundHolder=0;
    InfTransmitter_construct(self->transmitter);
    self->history.map=0;
    self->history.capacity=0;
    deque_constructIterator_PlatformMatrix(&self->history.begin);
    deque_constructIterator_PlatformMatrix(&self->history.end);
    deque_initializeMap_PlatformMatrix(&self->history,0);
    self->snap=0;
    self->f5BC=true;
    identity(work,*(Rows *)self->dragBase);
    self->nearDistance=300.f;
    InfTransmitter_setOwner(self->transmitter,self);
    MotionEventSlots_reserveEffects(self->motionEvents,2);
    Matrix_construct(&matrix);
    Vec scale=(Vec)simd_Vector_make(0.f,0.f,0.f,0.f);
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
    Model_setMatrix(model,&work);
    ((Model *)self->model)->flag=0;
    if (((Name &)self->settings.animation).ne(clear(end))) Animator_setMotionByName(((Model *)self->model)->id,(Name *)&self->settings.animation);
    /* matching device: an unused local keeps the 16-byte hole in the stack frame. */
    u8 hole[16];
    Data data;
    data.pos=pos;
    data.dir=Vector4().v;
    data.model=(Model *)self->model;
    (Data &)self->place=data;
    Handler *cb=(Handler *)self->settings.listener;
    if (cb) cb->vt[0](cb,(Data *)&self->place);
    self->path=MotionTable_find(getMotionTable(), (Name *)&p->path);
    void *task=_Znwj(4);
    I3dMotionHandle_construct(task,self->path);
    self->pathMotion=task;
    ShapeFiles_applyTo(getShapeFiles(),(Name *)&p->model,(Model *)self->model);
    CollisionMeshes_attachTo((s32 *)getCollisionMeshes(),(Name *)&p->model,(Model *)self->model);
    Matrix_construct(&matrix);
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
        PathMotion_setDriver(self->mover,&right);
    }
    if (((Name &)self->settings.roller).differs(clear(end))) {
        right=(Name &)self->settings.roller;
        PathMotion_setStartTrigger(self->mover,&right);
    }
    PathMotion_setSpeed(self->mover,self->settings.f140);
    if (((Name &)self->settings.plugin).differs(clear(end))) {
        /* matching device: set the zero one block before the timers, so each call rebuilds it. */
        f32 zero=0.f;
        if (((Name &)self->settings.plugin).is(end=D_0071A710)) {
            Action *a=(Action *)_Znwj(sizeof(Action));
            a->owner=self;
            a->vt=EscalatorPlugin_vtable;
            Timer_set(&a->timer,zero);
            Timer_set(&a->duration,zero);
            f32 timer;
            Timer_set(&timer,zero);
            a->timer=timer;
            self->plugin=(BaseAction *)a;
        } else if (((Name &)self->settings.plugin).is(right=D_0071A730)) {
            void *a=_Znwj(0x1A0);
            FloatFlorePlugin_construct(a,self,self->settings.pluginSettings);
            self->plugin=(BaseAction *)a;
        }
    } else {
        BaseAction *a=(BaseAction *)_Znwj(sizeof(BaseAction));
        *(BaseAction **)&self->plugin=a;
        a->owner=self;
        a->vt=PlatformPlugin_vtable;
    }
    if (!noShapes(self)) {
        Octaword_fromText(&right,D_0071A788);
        end=(Name &)self->settings.shapes;
        void *link=_Znwj(0x30);
        TrapShadow_construct(link,end);
        self->shapes=link;
    } else self->shapes=0;
    luaParam_setNamespaceFromEntity(self);
    self->nearDistance=luaParam_getNumber(D_0071A798,300.f);
}
