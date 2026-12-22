/* matching device: -mvu0-use-vf1-vf31 supplies the identity matrix basis. */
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
struct Settings {
    Name kind, actor, model, resource, spare, clip;
    s32 id;
    u8 padC4[4];
    f32 duration;
    Name track, palette;
    f32 speed;
    u8 pad114[0xC];
};
struct Model { u8 pad[0xFC]; void *animation; };
struct Self {
    const void *vt;
    u8 pad4[0x30 - 0x4];
    u128 position;
    u8 pad40[0x58 - 0x40];
    const void *switchVt;
    bool active;
    s32 on, off, ticks;
    Model *model;
    u8 pad70[4];
    f32 rate;
    bool done, playing;
    s32 frame;
    f32 current;
    u8 pad84[4];
    f32 duration, elapsed;
    s32 state;
    Entry entry;
    Settings settings;
    Timer timer, delay;
    Entry other;
    void *tracker;
    Matrix firstMatrix, secondMatrix;
};

extern "C" {
extern const char D_00717620[];
extern const u8 D_006B4998[], D_006B49D0[];
extern const Name D_00717600;
void func_0020AE70(Self *, const char *, s32, const Name *, s32);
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
void func_0037A6DC(Timer *, f32);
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
static inline bool hasTrack(const Self *self, m2c_ee_v4si trackStart, const Name &blank)
{
    bool same = equal(trackStart, blank.lanes[0]) && equal(self->settings.track.lanes[1], blank.lanes[1]);
    return !same;
}

extern "C" void func_005D0664(Self *self, const Settings *settings)
{
    Matrix copy, work;
    Entry entry;
    Name name, empty, track, palette;
    Timer delay;

    func_0020AE70(self, D_00717620, sizeof(Self), &settings->actor, 5);
    self->vt = D_006B4998;
    self->switchVt = D_006B49D0;
    self->active = false;
    self->on = self->off = settings->id;
    self->ticks = 0;
    self->state = 0;
    func_00379864(&self->entry);
    self->settings = *settings;
    func_0037A6DC(&self->timer, 0.0f);
    func_0037A6DC(&self->delay, 0.0f);
    func_00379864(&self->other);
    self->tracker = 0;
    func_00441F40(&self->firstMatrix);
    func_00441F40(&self->secondMatrix);
    func_00441F40(&work);
    identity(work);
    copy = work;
    self->secondMatrix = copy;
    self->firstMatrix = work;

    name.quads = self->settings.resource.quads;
    func_00379B9C(&entry, name, 1);
    self->entry = entry;
    func_0037A1CC(&self->entry);
    self->position = self->entry.position;
    void *registry = func_00281870();
    name = D_00717600;
    self->model = func_0027F8CC(func_0028197C(registry, name), &self->settings.model, &self->entry.matrix, 0);
/* matching device: the definition returns s32, which is unused here. */
    func_00267F8C(self->model, &self->entry.matrix);

    void *animation = self->model->animation;
/* matching device: the definition spells both pointers as s32. */
    func_0023C3D8(animation, &self->settings.clip);
    f32 rate = func_0023CAE8(animation, 0);
    self->rate = rate;
    func_0023C898(animation, rate);
    self->done = self->playing = false;
    self->duration = self->settings.duration;
    self->elapsed = 0.0f;
    self->frame = 0;
    self->current = 0.0f;
    func_0037A6DC(&delay, 999.0f);

    name.clear();
    /* matching device: read the first half of the track name before the delay is stored. */
    m2c_ee_v4si trackStart = self->settings.track.lanes[0];
    self->delay = delay;
    if (hasTrack(self, trackStart, name)) {
        void *tracker = ::operator new(0x30);
        empty.clear();
        palette.quads = self->settings.palette.quads;
        track.quads = self->settings.track.quads;
        func_003809E8(tracker, palette, track, empty, self->settings.speed);
        self->tracker = tracker;
    } else {
        self->tracker = 0;
    }
}
