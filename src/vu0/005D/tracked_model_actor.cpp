/* matching device: -mvu0-use-vf1-vf31 supplies the identity matrix basis. */
#include "game/entity/CounterSwitchEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: copies use the integer quadwords. Clearing and comparing use the vector lanes, whose accesses
 * keep their order against the float fields. */
union Name {
    struct Quads { u128 lo, hi; } quads;
    m2c_ee_v4si lanes[2];
    void clear()
    {
        lanes[0] = (m2c_ee_v4si)(s128)0;
        lanes[1] = (m2c_ee_v4si)(s128)0;
    }
};

/* Field roles are inferred from the name lookups and the copies of the seven result quadwords. */
struct Timer { f32 value; };
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 position, direction, scale; Matrix matrix; };
struct Model { u8 pad[0xFC]; void *animation; };

extern "C" {
extern const char D_00717620[];
extern const u8 CounterSwitchEntity_vtable[], D_006B49D0[];
extern const Name D_00717600;
void Entity_construct_base(CounterSwitchEntity *, const char *, s32, const Name *, s32);
/* matching device: the definition spells both pointers as s32. */
void *func_0023C3D8(void *, const Name *);
void func_0023C898(void *, f32);
/* matching device: the definition spells the pointer as s32. */
f32 func_0023CAE8(void *, s32);
/* matching device: the definition returns s32, which is unused here. */
void func_00267F8C(Model *, Matrix *);
Model *func_0027F8CC(void *, const Name *, Matrix *, s32);
void *func_00281870(void);
/* matching device: the definition spells the pointers and the result with other types of the same size. */
void *func_0028197C(void *, const Name &);
void func_00379864(Entry *);
void func_00379B9C(Entry *, const Name &, s32);
void func_0037A1CC(Entry *);
void Timer_set(Timer *, f32);
void func_003809E8(void *, const Name &, const Name &, const Name &, f32);
void func_00441F40(Matrix *);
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

static inline s32 equal(m2c_ee_v4si a, m2c_ee_v4si b)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw((s128)a, (s128)b));
    s32 result;
    /* matching device: reduce the packed comparison to one flag without a scheduling gap. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

/* The first half of the track name is already loaded. */
static inline bool hasTrack(const CounterSwitchEntity *self, m2c_ee_v4si trackStart, const Name &blank)
{
    bool same = equal(trackStart, blank.lanes[0]) && equal(((const Name *)&self->settings.path)->lanes[1], blank.lanes[1]);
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
    self->trigger.vtable = D_006B49D0;
    self->trigger.on = false;
    self->trigger.count = self->trigger.limit = settings->count;
    self->trigger.f10 = 0;
    self->frames = 0;
    func_00379864((Entry *)&self->transform);
    self->settings = *settings;
    Timer_set((Timer *)&self->hitTime, 0.0f);
    Timer_set((Timer *)&self->swingTime, 0.0f);
    func_00379864((Entry *)&self->local);
    self->path = 0;
    func_00441F40((Matrix *)self->drag);
    func_00441F40((Matrix *)self->pathMatrix);
    func_00441F40(&work);
    identity(work);
    copy = work;
    *(Matrix *)self->pathMatrix = copy;
    *(Matrix *)self->drag = work;

    name.quads = ((Name *)&self->settings.place)->quads;
    func_00379B9C(&entry, name, 1);
    *(Entry *)&self->transform = entry;
    func_0037A1CC((Entry *)&self->transform);
    (u128 &)self->position = (u128 &)self->transform.position;
    void *registry = func_00281870();
    name = D_00717600;
    self->model = func_0027F8CC(func_0028197C(registry, name), (const Name *)&self->settings.model, (Matrix *)self->transform.matrix, 0);
/* matching device: the definition returns s32, which is unused here. */
    func_00267F8C((Model *)self->model, (Matrix *)self->transform.matrix);

    void *animation = ((Model *)self->model)->animation;
/* matching device: the definition spells both pointers as s32. */
    func_0023C3D8(animation, (const Name *)&self->settings.animation);
    f32 rate = func_0023CAE8(animation, 0);
    self->animationTime = rate;
    func_0023C898(animation, rate);
    self->touched = self->hit = false;
    self->prohibitTime = self->settings.prohibitTime;
    self->waitTime = 0.0f;
    self->phase = 0;
    self->startTime = 0.0f;
    Timer_set(&delay, 999.0f);

    name.clear();
    /* matching device: read the first half of the track name before the delay is stored. */
    m2c_ee_v4si trackStart = ((const Name *)&self->settings.path)->lanes[0];
    *(Timer *)&self->swingTime = delay;
    if (hasTrack(self, trackStart, name)) {
        void *tracker = ::operator new(0x30);
        empty.clear();
        palette.quads = ((Name *)&self->settings.tripBehavior)->quads;
        track.quads = ((Name *)&self->settings.path)->quads;
        func_003809E8(tracker, palette, track, empty, self->settings.startTime);
        self->path = tracker;
    } else {
        self->path = 0;
    }
}
