/* Constructor of a model with optional second and third parts: copies the settings, loads the
 * parts by name, starts their clips and registers them.
 * matching device: -mvu0-use-vf1-vf31 provides the identity matrix basis and
 * -fno-optimize-sibling-calls keeps the shared call of the two registration branches. */
#include "game/entity/ButtonEntity.h"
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

struct Model { u8 pad[0xFC]; s32 id; };
struct Transform { s128 pos, dir, scale; Matrix matrix; };
struct Sub { u8 bytes[0x30]; };
static inline bool Modelled(const ButtonEntity *self, const Name &n) { return equalFirst(self->settings.model.lo, n.lo) && equal(self->settings.model.hi, n.hi); }
static inline bool NoSecond(const ButtonEntity *self, const Name &) { return equalFirst(self->settings.secondModel.lo, 0) && equal(self->settings.secondModel.hi, 0); }
static inline bool NoSub(const ButtonEntity *self, const Name &) { return equalFirst(self->settings.from.lo, 0) && equal(self->settings.from.hi, 0); }
static inline bool Active(const ButtonEntity *self) { if (self->settings.once == 1 && self->settings.on == 1) return true; return false; }
/* matching device: setting the flag through a helper keeps its constant out of a shared register. */
static inline void Mark(bool &flag, bool value) { flag = value; }
static inline s32 Again(const ButtonEntity *self, s32 marked) { if (marked) return 1; return self->settings.playerOnly ? 2 : 0; }
static inline s32 Mode(const ButtonEntity *self) { return self->settings.lever ? 1 : self->settings.playerOnly ? 2 : 0; }
/* matching device: names are passed by value or by reference as the calls here need them, and object
 * pointers use the local layouts, so some prototypes differ from the definitions. */
extern "C" {
void func_00441F40(Matrix *);
extern void *ButtonEntity_vtable[];
extern void (*D_006B46F8[])(void *,s32);
extern Name D_00716A30,D_00716A50,D_00716A70,D_00716A90,D_00716AB0,D_00716AD0,D_00716AF0;
extern Name D_00745070,D_00745050;
extern char D_00716B10[],D_00716B18[],D_00716B28[],D_00716B38[];
void Entity_construct_base(ButtonEntity *,const char *,u32,Name *,s32);
void func_00379864(Transform *);
void Timer_set(f32 *,f32);
void func_0037D5C0(s32 *);
void func_00375FA4(s32 *);
void func_004432CC(void *);
void func_00379B9C(Transform *,Name,s32);
Name Octaword_fromText(const char *) throw();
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

extern "C" void ButtonEntity_construct(ButtonEntity *self,ButtonEntitySettings *p) {
    union { Transform t; Matrix m; } work;
    Entity_construct_base(self,D_00716B10,0x730,(Name *)&p->name,5);
    *(void **)self = ButtonEntity_vtable;
    self->settings = *p;
    f32 zero = 0;
    bool enabled = p->on;
    s32 nine = 9;
    self->trigger.on = enabled;
    self->trigger.time = zero;
    self->animationOn = p->animationOn;
    self->owner = self;
    self->trigger.f0C = nine;
    self->trigger.f08 = nine;
    self->trigger.vtable = D_006B46F8;
    self->animationOff = p->animationOff;
    self->trigger.next = enabled;
    func_00379864((Transform *)&self->transform);
    func_00379864((Transform *)&self->local);
    self->motion = 0;
    func_00441F40((Matrix *)self->motionMatrix);
    func_00441F40((Matrix *)self->motionBase);
    self->f450 = false;
    Timer_set(&self->hitTime,0);
    self->pending = false;
    self->enabled = true;
    func_0037D5C0(self->messages);
    Timer_set(&self->barTime,0);
    Timer_set(&self->switchTime,0);
    self->f46C = false;
    func_00375FA4(self->events);
    self->hidden = false;
    self->soundHolder = 0;
    self->side = 0;
    self->f484 = 100;
    self->f488 = 0;
    self->blocked = false;
    func_004432CC(&self->hits);
    self->frames = 0;
    if (Active(self)) ((void (**)(void *,s32))self->trigger.vtable)[0](&self->trigger,1);
    self->side = self->trigger.on = self->trigger.next;
    self->thirdModel = 0;
    func_00379B9C(&work.t,(Name &)self->settings.place,1);
    (Transform &)self->transform = work.t;
    (s128 &)self->position = ((Transform &)self->transform).pos;
    if (Modelled(self,Octaword_fromText(D_00716B18))) Mark(self->settings.lever, true);
    if (Mode(self) == 1) {
        Load((Model *&)self->model,(Transform &)self->transform,D_00716A30,D_00745070);
        Start((Model *)self->model,D_00745070);
        Matrix *m = func_0037A1CC((Transform *)&self->transform);
        self->secondModel = func_0027F8CC(func_0028197C(func_00281870(),Copy(D_00716A50)),Octaword_fromText(D_00716B28),m,0);
        func_00267F8C((Model *)self->secondModel,func_0037A1CC((Transform *)&self->transform));
        Load((Model *&)self->thirdModel,(Transform &)self->transform,D_00716A70,D_00745050);
        Start((Model *)self->thirdModel,D_00745050);
        if (self->model) func_0023F6C4(func_0023F4A0(),D_00745070,(Model *)self->model);
        if (self->secondModel) {
            Name n = D_00716A90;
            func_0023F6C4(func_0023F4A0(),n,(Model *)self->secondModel);
        }
        if (self->thirdModel) func_0023F6C4(func_0023F4A0(),D_00745050,(Model *)self->thirdModel);
        if (self->model) func_00241200(func_002410F8(),D_00745070,(Model *)self->model);
        if (self->secondModel) {
            Name n = D_00716AB0;
            func_00241200(func_002410F8(),n,(Model *)self->secondModel);
        }
        if (self->thirdModel) func_00241200(func_002410F8(),D_00745050,(Model *)self->thirdModel);
    } else {
        LoadNamed((Model *&)self->model,(Transform &)self->transform,D_00716AD0,(Name &)self->settings.model);
        if (Mode(self) != 2) {
            const Name &second = (Name &)self->settings.secondModel;
            if (!NoSecond(self,Empty())) {
                work.m = *func_0037A1CC((Transform *)&self->transform);
                self->secondModel = func_0027F8CC(func_0028197C(func_00281870(),Copy(D_00716AF0)),second,&work.m,0);
                func_00267F8C((Model *)self->secondModel,&work.m);
            } else {
                self->secondModel = 0;
            }
        } else {
            self->secondModel = 0;
        }
        s32 id = ((Model *)self->model)->id;
        s32 marked = self->settings.lever;
        /* matching device: fix the register of the mode. */
        register s32 mode asm("$14");
        mode = 1;
        if (!marked) {
            /* matching device: the flag counts as changed here, so the later test narrows it again. */
            asm("" : "+r"(marked));
            mode = self->settings.playerOnly ? 2 : 0;
        }
        if (!mode) {
            func_0023C3D8(id,self->settings.on ? (Name &)self->animationOn : (Name &)self->animationOff);
            self->animationTime = 0;
            self->animationTime = func_0023CAE8(id,0);
        } else if (Again(self, (u8)marked) == 2) {
            func_0023C3D8(id,Octaword_fromText(D_00716B38));
            Set(self->animationTime, self->settings.on, id);
        }
        func_0023C898(id,self->animationTime);
        if (self->model) func_0023F6C4(func_0023F4A0(),(Name &)self->settings.model,(Model *)self->model);
        if (self->secondModel) func_0023F6C4(func_0023F4A0(),(Name &)self->settings.secondModel,(Model *)self->secondModel);
        if (self->model) func_00241200(func_002410F8(),(Name &)self->settings.model,(Model *)self->model);
        if (self->secondModel) func_00241200(func_002410F8(),(Name &)self->settings.secondModel,(Model *)self->secondModel);
    }
    f32 nil = 0;
    f32 w = 1.0f;
    self->hit = false;
    self->touched = false;
    self->f2C0 = w;
    s128 zw = m2c_ee_ppacw_bits(w,nil);
    s128 xy = m2c_ee_ppacw_bits(nil,nil);
    /* matching device: build the zero half before the two halves are joined. */
    asm("" : "+r"(xy));
    s128 at = zw; at = m2c_ee_ppacw(at,xy);
    *(Vec *)&self->local.position = (Vec)at;
    self->f2BC = 2;
    self->f3B0 = 0;
    self->f2C4 = self->settings.f138;
    self->f3B4 = 999.0f;
    /* matching device: the word at 0x2C4 is stored before the vector. */
    asm("" : "+r"(at) : "m"(self->f2C4));
    self->f3B8 = 0;
    if (!NoSub(self,Empty())) {
        Sub *sub = (Sub *)_Znwj(0x30);
        Name none, from, to;
        V4 lowTo = *(const V4 *)&self->settings.to.lo;
        *(V4 *)&to.lo = lowTo;
        V4 zero = (V4)(s128)0;
        V4 highTo = *(const V4 *)&self->settings.to.hi;
        *(V4 *)&none.lo = zero;
        *(V4 *)&to.hi = highTo;
        V4 lowFrom = *(const V4 *)&self->settings.from.lo;
        *(V4 *)&none.hi = zero;
        /* matching device: the stores of the empty name stay together. */
        asm("" : "=m"(none.hi) : "m"(none.lo));
        *(V4 *)&from.lo = lowFrom;
        V4 highFrom = *(const V4 *)&self->settings.from.hi;
        *(V4 *)&from.hi = highFrom;
        func_003809E8(sub,to,from,none,self->settings.f130);
        self->motion = sub;
    } else self->motion = 0;
    Matrix scratch;
    func_00441F40(&scratch);
    m2c_ee_v2di none = (m2c_ee_v2di)(s128)0;
    m2c_ee_v2di w3 = __builtin_mips5900_pcpyud(none, (m2c_ee_v2di)m2c_ee_prot3w((s128)unit));
    s128 y = (s128)__builtin_mips5900_pcpyud(w3, none);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    (s128 &)self->motionBase[1] = y;
    (s128 &)self->motionBase[0] = x;
    (s128 &)self->motionBase[2] = z;
    (s128 &)self->motionBase[3] = (s128)w3;
    (s128 &)self->motionMatrix[0] = x;
    (s128 &)self->motionMatrix[1] = y;
    (s128 &)self->motionMatrix[2] = z;
    (s128 &)self->motionMatrix[3] = (s128)w3;
}
