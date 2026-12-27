/* Constructor of a model with optional second and third parts: copies the settings, loads the
 * parts by name, starts their clips and registers them.
 * matching device: -mvu0-use-vf1-vf31 provides the identity matrix basis and
 * -fno-optimize-sibling-calls keeps the shared call of the two registration branches. */
#include "game/entity/ButtonEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };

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
static inline bool Modelled(const ButtonEntity *self, const Name &n) { return equalFirst(self->settings.model.lo, n.lo) && sameName(self->settings.model.hi, n.hi); }
static inline bool NoSecond(const ButtonEntity *self, const Name &) { return equalFirst(self->settings.secondModel.lo, 0) && emptyName(self->settings.secondModel.hi); }
static inline bool NoSub(const ButtonEntity *self, const Name &) { return equalFirst(self->settings.from.lo, 0) && emptyName(self->settings.from.hi); }
static inline bool Active(const ButtonEntity *self) { if (self->settings.once == 1 && self->settings.on == 1) return true; return false; }
/* matching device: setting the flag through a helper keeps its constant out of a shared register. */
static inline void Mark(bool &flag, bool value) { flag = value; }
static inline s32 Again(const ButtonEntity *self, s32 marked) { if (marked) return 1; return self->settings.playerOnly ? 2 : 0; }
static inline s32 Mode(const ButtonEntity *self) { return self->settings.lever ? 1 : self->settings.playerOnly ? 2 : 0; }
/* matching device: names are passed by value or by reference as the calls here need them, and object
 * pointers use the local layouts, so some prototypes differ from the definitions. */
extern "C" {
void Matrix_construct(Matrix *);
extern void *ButtonEntity_vtable[];
extern void (*ButtonTrigger_vtable[])(void *,s32);
extern Name D_00716A30,D_00716A50,D_00716A70,D_00716A90,D_00716AB0,D_00716AD0,D_00716AF0;
extern Name D_00745070,D_00745050;
extern char D_00716B10[],D_00716B18[],D_00716B28[],D_00716B38[];
void Entity_construct_base(ButtonEntity *,const char *,u32,Name *,s32);
void EntityTransform_construct(Transform *);
void Timer_set(f32 *,f32);
void MessagePipe_construct(s32 *);
void EvInterface_construct(s32 *);
void boss_HitHistory_construct(void *);
void EntityTransform_constructFromName(Transform *,Name,s32);
Name Octaword_fromText(const char *) throw();
Matrix *EntityTransform_makeMatrix(Transform *);
void ***getSceneManager();
s32 SceneManager_find(void ***,const Name &);
Model *Scene_createModel(s32,const Name &,Matrix *,s32);
s32 Model_setMatrix(Model *,Matrix *);
void Animator_setMotionByName(s32,const Name &);
void Animator_setFirstTime(s32,f32);
f32 Animator_getLength(s32,s32);
void **getShapeFiles();
s32 ShapeFiles_applyTo(void **,const Name &,Model *);
void **getCollisionMeshes();
void CollisionMeshes_attachTo(void **,const Name &,Model *);
void *_Znwj(unsigned);
void PathMotion_construct(Sub *,Name,Name,Name,f32);
}

static inline void LoadNamed(Model *&dest,Transform &t,const Name &key,const Name &name) {
    Matrix *m = EntityTransform_makeMatrix(&t);
    s32 id = SceneManager_find(getSceneManager(),Copy(key));
    /* matching device: a separate copy of the matrix pointer is passed before the name. */
    Matrix *place = m;
    asm("" : "+r"(place));
    dest = Scene_createModel(id,name,place,0);
    Model_setMatrix(dest,EntityTransform_makeMatrix(&t));
}

static inline void Load(Model *&dest,Transform &t,const Name &key,const Name &name) {
    Matrix *m = EntityTransform_makeMatrix(&t);
    dest = Scene_createModel(SceneManager_find(getSceneManager(),Copy(key)),name,m,0);
    Model_setMatrix(dest,EntityTransform_makeMatrix(&t));
}

static inline void Set(f32 &start, const bool &enabled, s32 id) { start = enabled ? Animator_getLength(id, 0) : 0; }

static inline void Start(Model *model,const Name &n) {
    s32 id = model->id;
    Animator_setMotionByName(id,n);
    Animator_setFirstTime(id,0);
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
    self->trigger.value = zero;
    self->animationOn = p->animationOn;
    self->owner = self;
    self->trigger.f0C = nine;
    self->trigger.f08 = nine;
    self->trigger.vtable = (const TriggerPartMethods *)ButtonTrigger_vtable;
    self->animationOff = p->animationOff;
    self->trigger.next = enabled;
    EntityTransform_construct((Transform *)&self->transform);
    EntityTransform_construct((Transform *)&self->local);
    self->motion = 0;
    Matrix_construct((Matrix *)self->motionMatrix);
    Matrix_construct((Matrix *)self->motionBase);
    self->f450 = false;
    Timer_set(&self->hitTime,0);
    self->pending = false;
    self->enabled = true;
    MessagePipe_construct(self->messages);
    Timer_set(&self->barTime,0);
    Timer_set(&self->switchTime,0);
    self->f46C = false;
    EvInterface_construct(self->events);
    self->hidden = false;
    self->soundHolder = 0;
    self->side = 0;
    self->f484 = 100;
    self->f488 = 0;
    self->blocked = false;
    boss_HitHistory_construct(&self->hits);
    self->frames = 0;
    if (Active(self)) ((void (**)(void *,s32))self->trigger.vtable)[0](&self->trigger,1);
    self->side = self->trigger.on = self->trigger.next;
    self->thirdModel = 0;
    EntityTransform_constructFromName(&work.t,(Name &)self->settings.place,1);
    (Transform &)self->transform = work.t;
    self->position.quad = ((Transform &)self->transform).pos;
    if (Modelled(self,Octaword_fromText(D_00716B18))) Mark(self->settings.lever, true);
    if (Mode(self) == 1) {
        Load((Model *&)self->model,(Transform &)self->transform,D_00716A30,D_00745070);
        Start((Model *)self->model,D_00745070);
        Matrix *m = EntityTransform_makeMatrix((Transform *)&self->transform);
        self->secondModel = Scene_createModel(SceneManager_find(getSceneManager(),Copy(D_00716A50)),Octaword_fromText(D_00716B28),m,0);
        Model_setMatrix((Model *)self->secondModel,EntityTransform_makeMatrix((Transform *)&self->transform));
        Load((Model *&)self->thirdModel,(Transform &)self->transform,D_00716A70,D_00745050);
        Start((Model *)self->thirdModel,D_00745050);
        if (self->model) ShapeFiles_applyTo(getShapeFiles(),D_00745070,(Model *)self->model);
        if (self->secondModel) {
            Name n = D_00716A90;
            ShapeFiles_applyTo(getShapeFiles(),n,(Model *)self->secondModel);
        }
        if (self->thirdModel) ShapeFiles_applyTo(getShapeFiles(),D_00745050,(Model *)self->thirdModel);
        if (self->model) CollisionMeshes_attachTo(getCollisionMeshes(),D_00745070,(Model *)self->model);
        if (self->secondModel) {
            Name n = D_00716AB0;
            CollisionMeshes_attachTo(getCollisionMeshes(),n,(Model *)self->secondModel);
        }
        if (self->thirdModel) CollisionMeshes_attachTo(getCollisionMeshes(),D_00745050,(Model *)self->thirdModel);
    } else {
        LoadNamed((Model *&)self->model,(Transform &)self->transform,D_00716AD0,(Name &)self->settings.model);
        if (Mode(self) != 2) {
            const Name &second = (Name &)self->settings.secondModel;
            if (!NoSecond(self,Empty())) {
                work.m = *EntityTransform_makeMatrix((Transform *)&self->transform);
                self->secondModel = Scene_createModel(SceneManager_find(getSceneManager(),Copy(D_00716AF0)),second,&work.m,0);
                Model_setMatrix((Model *)self->secondModel,&work.m);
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
            Animator_setMotionByName(id,self->settings.on ? (Name &)self->animationOn : (Name &)self->animationOff);
            self->animationTime = 0;
            self->animationTime = Animator_getLength(id,0);
        } else if (Again(self, (u8)marked) == 2) {
            Animator_setMotionByName(id,Octaword_fromText(D_00716B38));
            Set(self->animationTime, self->settings.on, id);
        }
        Animator_setFirstTime(id,self->animationTime);
        if (self->model) ShapeFiles_applyTo(getShapeFiles(),(Name &)self->settings.model,(Model *)self->model);
        if (self->secondModel) ShapeFiles_applyTo(getShapeFiles(),(Name &)self->settings.secondModel,(Model *)self->secondModel);
        if (self->model) CollisionMeshes_attachTo(getCollisionMeshes(),(Name &)self->settings.model,(Model *)self->model);
        if (self->secondModel) CollisionMeshes_attachTo(getCollisionMeshes(),(Name &)self->settings.secondModel,(Model *)self->secondModel);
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
    self->local.position = at;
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
        PathMotion_construct(sub,to,from,none,self->settings.f130);
        self->motion = sub;
    } else self->motion = 0;
    Matrix scratch;
    Matrix_construct(&scratch);
    m2c_ee_v2di none = (m2c_ee_v2di)(s128)0;
    m2c_ee_v2di w3 = __builtin_mips5900_pcpyud(none, (m2c_ee_v2di)m2c_ee_prot3w((s128)unit));
    s128 y = (s128)__builtin_mips5900_pcpyud(w3, none);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    self->motionBase[1] = y;
    self->motionBase[0] = x;
    self->motionBase[2] = z;
    self->motionBase[3].quad = (s128)w3;
    self->motionMatrix[0] = x;
    self->motionMatrix[1] = y;
    self->motionMatrix[2] = z;
    self->motionMatrix[3].quad = (s128)w3;
}
