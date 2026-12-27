/* matching device: -mvu0-use-vf1-vf31 supplies the identity matrix basis. */
#include "game/entity/CounterSwitchEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: copies use the integer quadwords. Clearing and comparing use the vector lanes, whose accesses
 * keep their order against the float fields. */
union Name {
    struct Quads { u128 lo, hi; } quads;
    u128 lanes[2];
    void clear()
    {
        lanes[0] = 0;
        lanes[1] = 0;
    }
};

/* Field roles are inferred from the name lookups and the copies of the seven result quadwords. */
struct Timer { f32 value; };
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 position, direction, scale; Matrix matrix; };
struct Model { u8 pad[0xFC]; void *animation; };

extern "C" {
extern const char D_00717620[];
extern const u8 CounterSwitchEntity_vtable[], CounterSwitchTrigger_vtable[];
extern const Name D_00717600;
void Entity_construct_base(CounterSwitchEntity *, const char *, s32, const Name *, s32);
/* matching device: the definition spells both pointers as s32. */
void *Animator_setMotionByName(void *, const Name *);
void Animator_setFirstTime(void *, f32);
/* matching device: the definition spells the pointer as s32. */
f32 Animator_getLength(void *, s32);
/* matching device: the definition returns s32, which is unused here. */
void Model_setMatrix(Model *, Matrix *);
Model *Scene_createModel(void *, const Name *, Matrix *, s32);
void *getSceneManager(void);
/* matching device: the definition spells the pointers and the result with other types of the same size. */
void *SceneManager_find(void *, const Name &);
void EntityTransform_construct(Entry *);
void EntityTransform_constructFromName(Entry *, const Name &, s32);
void EntityTransform_makeMatrix(Entry *);
void Timer_set(Timer *, f32);
void PathMotion_construct(void *, const Name &, const Name &, const Name &, f32);
void Matrix_construct(Matrix *);
}

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");

static inline void identity(Matrix &m)
{
    u128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((u128)basis));
    u128 y = m2c_ee_pcpyud(w, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.w = w;
    m.x = x;
    m.z = z;
}

/* The first half of the track name is already loaded. */
static inline bool hasTrack(const CounterSwitchEntity *self, u128 trackStart, const Name &blank)
{
    bool same = sameNameAsm2(trackStart, blank.lanes[0]) && sameNameAsm2(((const Name *)&self->settings.path)->lanes[1], blank.lanes[1]);
    return !same;
}

extern "C" void CounterSwitchEntity_construct(CounterSwitchEntity *self, const CounterSwitchEntitySettings *settings)
{
    Matrix copy, work;
    Entry entry;
    Name name, empty, track, palette;
    Timer delay;

    Entity_construct_base(self, D_00717620, sizeof(CounterSwitchEntity), (const Name *)&settings->name, 5);
    *(const void **)self = CounterSwitchEntity_vtable;
    self->trigger.vtable = CounterSwitchTrigger_vtable;
    self->trigger.on = false;
    self->trigger.count = self->trigger.limit = settings->count;
    self->trigger.f10 = 0;
    self->frames = 0;
    EntityTransform_construct((Entry *)&self->transform);
    self->settings = *settings;
    Timer_set((Timer *)&self->hitTime, 0.0f);
    Timer_set((Timer *)&self->swingTime, 0.0f);
    EntityTransform_construct((Entry *)&self->local);
    self->path = 0;
    Matrix_construct((Matrix *)self->drag);
    Matrix_construct((Matrix *)self->pathMatrix);
    Matrix_construct(&work);
    identity(work);
    copy = work;
    *(Matrix *)self->pathMatrix = copy;
    *(Matrix *)self->drag = work;

    name.quads = ((Name *)&self->settings.place)->quads;
    EntityTransform_constructFromName(&entry, name, 1);
    *(Entry *)&self->transform = entry;
    EntityTransform_makeMatrix((Entry *)&self->transform);
    self->position = self->transform.position;
    void *registry = getSceneManager();
    name = D_00717600;
    self->model = Scene_createModel(SceneManager_find(registry, name), (const Name *)&self->settings.model, (Matrix *)self->transform.matrix, 0);
/* matching device: the definition returns s32, which is unused here. */
    Model_setMatrix((Model *)self->model, (Matrix *)self->transform.matrix);

    void *animation = ((Model *)self->model)->animation;
/* matching device: the definition spells both pointers as s32. */
    Animator_setMotionByName(animation, (const Name *)&self->settings.animation);
    f32 rate = Animator_getLength(animation, 0);
    self->animationTime = rate;
    Animator_setFirstTime(animation, rate);
    self->touched = self->hit = false;
    self->prohibitTime = self->settings.prohibitTime;
    self->waitTime = 0.0f;
    self->phase = 0;
    self->startTime = 0.0f;
    Timer_set(&delay, 999.0f);

    name.clear();
    /* matching device: read the first half of the track name before the delay is stored. */
    u128 trackStart = ((const Name *)&self->settings.path)->lanes[0];
    *(Timer *)&self->swingTime = delay;
    if (hasTrack(self, trackStart, name)) {
        void *tracker = ::operator new(0x30);
        empty.clear();
        palette.quads = ((Name *)&self->settings.tripBehavior)->quads;
        track.quads = ((Name *)&self->settings.path)->quads;
        PathMotion_construct(tracker, palette, track, empty, self->settings.startTime);
        self->path = tracker;
    } else {
        self->path = 0;
    }
}
