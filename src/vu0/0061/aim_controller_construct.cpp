#include "game/entity/StationCameraEntity.h"
#include "m2c_ee_packed.h"

/* Constructor of an aiming controller: copies the settings, looks up the joint, creates the two
 * children and collects one item for each of the eight records whose angles are in range.
 * Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
typedef simd::Octaword Name;
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 pos, dir, scale; Matrix matrix; };

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");
struct State {
    const char *vt;
    u8 pad[0x3C];
    f32 timer;
    u8 end[0xC];
};
struct Link { const char *vt; u8 pad[12]; Entry entry; };
struct Child {
    const char *vt;
    u8 pad[0x2C];
    u128 pos, dir;
    u8 pad50[0x3C];
    Link *link;
    u8 pad90[16];
    Entry entry;
    u128 origin;
};
typedef StationCameraEntitySettings Settings;
struct StationCameraEntitySector {
    StationCameraEntity *parent;
    f32 x, y;
    u128 pos;
    f32 weight;
    bool valid;
    StationCameraEntitySector(StationCameraEntity *p) throw();
};

/* matching device: some of these return a struct here where the matched definitions take its address. */
extern "C" {
extern const char D_0071C980[], StationCameraEntity_vtable[], D_006B6E68[], D_0071C990[], VWaitingForTouchState_006B6E30_vtable[],
                  D_0071C9A8[], D_0071C9B8[], D_0071C9C8[];
void Entity_construct_base(StationCameraEntity *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void Timer_set(f32 *, f32);
Entry func_00379B9C(const Name &, s32);
void func_00378AEC(void *, StationCameraEntity *);
Name Octaword_fromText(const char *);
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(void *, State *);
void func_0020B498(Child *, const Name &);
void func_0020B8F0(Child *);
void func_0037D5C0(void *);
void func_0037C384(StationCameraEntity *);
f32 func_0037B960(const char *, f32);
void func_00611970(StationCameraEntitySector ***, StationCameraEntitySector **);
}

static inline Entry locate(Name n) { return func_00379B9C(n, 1); }
static inline Entry locateRow(const Name &k)
{
    /* matching device: the unused slot keeps the copied name out of the slot used by locate. */
    Name spare, n = k;
    return func_00379B9C(n, 1);
}
static inline void startChild(Child *c, Name n) { func_0020B498(c, n); }

static inline int Equal(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    int result;
    /* matching device: reduce the packed mask in a general purpose register. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

static inline bool present(const Name &key)
{
    bool same = Equal(key.lo, 0) && Equal(key.hi, 0);
    return !same;
}

/* matching device: inline the eight record choices in the loop. */
static inline __attribute__((always_inline)) f32 *angleX(Settings &s, int i)
{
    if (i == 0) return &s.firstRow.from;
    if (i == 1) return &s.rows[0].from;
    if (i == 2) return &s.rows[1].from;
    if (i == 3) return &s.rows[2].from;
    if (i == 4) return &s.rows[3].from;
    if (i == 5) return &s.rows[4].from;
    if (i == 6) return &s.rows[5].from;
    if (i == 7) return &s.rows[6].from;
    return 0;
}

/* matching device: inline the eight record choices in the loop. */
static inline __attribute__((always_inline)) f32 *angleY(Settings &s, int i)
{
    if (i == 0) return &s.firstRow.to;
    if (i == 1) return &s.rows[0].to;
    if (i == 2) return &s.rows[1].to;
    if (i == 3) return &s.rows[2].to;
    if (i == 4) return &s.rows[3].to;
    if (i == 5) return &s.rows[4].to;
    if (i == 6) return &s.rows[5].to;
    if (i == 7) return &s.rows[6].to;
    return 0;
}

/* matching device: inline the eight record choices in the loop. */
static inline __attribute__((always_inline)) Name *nameAt(Settings &s, int i)
{
    if (i == 0) return &s.firstRow.place;
    if (i == 1) return &s.rows[0].place;
    if (i == 2) return &s.rows[1].place;
    if (i == 3) return &s.rows[2].place;
    if (i == 4) return &s.rows[3].place;
    if (i == 5) return &s.rows[4].place;
    if (i == 6) return &s.rows[5].place;
    return &s.rows[6].place;
}

/* matching device: inline the eight record choices in the loop. */
static inline __attribute__((always_inline)) f32 *weightAt(Settings &s, int i)
{
    if (i == 0) return &s.rows[0].previousDrag;
    if (i == 1) return &s.rows[1].previousDrag;
    if (i == 2) return &s.rows[2].previousDrag;
    if (i == 3) return &s.rows[3].previousDrag;
    if (i == 4) return &s.rows[4].previousDrag;
    if (i == 5) return &s.rows[5].previousDrag;
    if (i == 6) return &s.rows[6].previousDrag;
    return &s.lastDrag;
}

static inline s32 valid(f32 angle)
{
    if (-180.0f <= angle && angle <= 180.0f) return 1;
    return 0;
}

inline StationCameraEntitySector::StationCameraEntitySector(StationCameraEntity *p) throw()
{
    parent = p;
    weight = 0;
    valid = false;
}

extern "C" void StationCameraEntity_construct(StationCameraEntity *self, const Settings *settings)
{
    /* matching device: 16 unused bytes at the bottom of the frame. */
    f32 unused[4];
    StationCameraEntitySector *item;
    Entity_construct_base(self, D_0071C980, 0x340, &settings->name, 5);
    *(const char **)self = StationCameraEntity_vtable;
    self->settings = *settings;
    func_00379864((Entry *)&self->transform);
    self->f2F0 = basis;
    Timer_set(&self->time, 0);
    self->sectors.begin = 0;
    self->sectors.end = 0;
    self->sectors.limit = 0;
    self->frames = 0;
    func_0037D5C0(self->messages);
    self->escaping = false;
    (Entry &)self->transform = locate(self->settings.place);
    ((Entry &)self->transform).scale = m2c_ee_vec4_bits(5, 5, 5, 1);
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->states = manager;
    State *listener = (State *)::operator new(sizeof(State));
    EntityState_construct_base(listener, Octaword_fromText(D_0071C990));
    listener->vt = VWaitingForTouchState_006B6E30_vtable;
    Timer_set(&listener->timer, 0);
    EntityStateMachine_change(self->states, listener);
    func_0037C384(self);
    self->settings.timeEnabled = func_0037B960(D_0071C9A8, 0);
    self->settings.timeDisabled = func_0037B960(D_0071C9B8, 0);
    Child *left = (Child *)::operator new(sizeof(Child));
    startChild(left, self->settings.name);
    left->vt = D_006B6E68;
    func_00379864(&left->entry);
    self->camera = left;
    left->pos = ((Entry &)self->transform).pos;
    left->dir = (u128)self->f2F0;
    left->origin = (u128)self->f2F0;
    func_0020B8F0(left);
    (u128 &)self->eye = ((Entry &)self->transform).pos;
    (u128 &)self->look = (u128)self->f2F0;
    Child *right = (Child *)::operator new(sizeof(Child));
    func_0020B498(right, Octaword_fromText(D_0071C9C8));
    right->vt = D_006B6E68;
    func_00379864(&right->entry);
    self->secondCamera = right;
    right->pos = ((Entry &)self->transform).pos;
    right->dir = (u128)self->f2F0;
    right->origin = (u128)self->f2F0;
    func_0020B8F0(right);
    for (int i = 0; i < 8; ++i) {
        f32 *x = angleX(self->settings, i);
        f32 *y = angleY(self->settings, i);
        Name *n = nameAt(self->settings, i);
        f32 *weight = weightAt(self->settings, i);
        if (valid(*x) != 1 || valid(*y) != 1)
            continue;
        item = new StationCameraEntitySector(self);
        item->x = *x;
        item->y = *y;
        Entry e = locateRow(*n);
        item->valid = present(*n);
        item->weight = *weight;
        item->pos = e.pos;
        func_00611970(&self->sectors.begin, &item);
    }
}
