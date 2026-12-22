#include "m2c_ee_packed.h"

/* Constructor of an aiming controller: copies the settings, looks up the joint, creates the two
 * children and collects one item for each of the eight records whose angles are in range.
 * Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
struct Name {
    u128 lo, hi;
};
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 pos, dir, scale; Matrix matrix; };

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");
struct Listener {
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
struct FirstRow {
    u8 pad[12];
    f32 x, y;
    Name key;
};
struct Row {
    f32 weight, x, y;
    Name key;
};
struct Settings {
    Name first, second, third;
    FirstRow firstRow;
    Row rows[7];
    f32 weight;
    u8 spare[12];
    f32 a, b;
};
struct Item;
struct Self {
    const char *vt;
    u8 pad[0x5C];
    Settings settings;
    Entry entry;
    void *manager;
    Child *left, *right;
    Vec pos;
    u128 start, end;
    f32 timer;
    Item **begin, **finish, **limit;
    s32 count;
    u8 sub[8];
    bool active;
};
struct Item {
    Self *parent;
    f32 x, y;
    u128 pos;
    f32 weight;
    bool valid;
    Item(Self *p) throw();
};

/* matching device: some of these return a struct here where the matched definitions take its address. */
extern "C" {
extern const char D_0071C980[], D_006B6DF8[], D_006B6E68[], D_0071C990[], D_006B6E30[],
                  D_0071C9A8[], D_0071C9B8[], D_0071C9C8[];
void func_0020AE70(Self *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void func_0037A6DC(f32 *, f32);
Entry func_00379B9C(const Name &, s32);
void func_00378AEC(void *, Self *);
Name func_0035AB88(const char *);
void func_00378100(Listener *, const Name &);
void func_00378820(void *, Listener *);
void func_0020B498(Child *, const Name &);
void func_0020B8F0(Child *);
void func_0037D5C0(void *);
void func_0037C384(Self *);
f32 func_0037B960(const char *, f32);
void func_00611970(Item ***, Item **);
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
    if (i == 0) return &s.firstRow.x;
    if (i == 1) return &s.rows[0].x;
    if (i == 2) return &s.rows[1].x;
    if (i == 3) return &s.rows[2].x;
    if (i == 4) return &s.rows[3].x;
    if (i == 5) return &s.rows[4].x;
    if (i == 6) return &s.rows[5].x;
    if (i == 7) return &s.rows[6].x;
    return 0;
}

/* matching device: inline the eight record choices in the loop. */
static inline __attribute__((always_inline)) f32 *angleY(Settings &s, int i)
{
    if (i == 0) return &s.firstRow.y;
    if (i == 1) return &s.rows[0].y;
    if (i == 2) return &s.rows[1].y;
    if (i == 3) return &s.rows[2].y;
    if (i == 4) return &s.rows[3].y;
    if (i == 5) return &s.rows[4].y;
    if (i == 6) return &s.rows[5].y;
    if (i == 7) return &s.rows[6].y;
    return 0;
}

/* matching device: inline the eight record choices in the loop. */
static inline __attribute__((always_inline)) Name *nameAt(Settings &s, int i)
{
    if (i == 0) return &s.firstRow.key;
    if (i == 1) return &s.rows[0].key;
    if (i == 2) return &s.rows[1].key;
    if (i == 3) return &s.rows[2].key;
    if (i == 4) return &s.rows[3].key;
    if (i == 5) return &s.rows[4].key;
    if (i == 6) return &s.rows[5].key;
    return &s.rows[6].key;
}

/* matching device: inline the eight record choices in the loop. */
static inline __attribute__((always_inline)) f32 *weightAt(Settings &s, int i)
{
    if (i == 0) return &s.rows[0].weight;
    if (i == 1) return &s.rows[1].weight;
    if (i == 2) return &s.rows[2].weight;
    if (i == 3) return &s.rows[3].weight;
    if (i == 4) return &s.rows[4].weight;
    if (i == 5) return &s.rows[5].weight;
    if (i == 6) return &s.rows[6].weight;
    return &s.weight;
}

static inline s32 valid(f32 angle)
{
    if (-180.0f <= angle && angle <= 180.0f) return 1;
    return 0;
}

inline Item::Item(Self *p) throw()
{
    parent = p;
    weight = 0;
    valid = false;
}

extern "C" void func_006113DC(Self *self, const Settings *settings)
{
    /* matching device: 16 unused bytes at the bottom of the frame. */
    f32 unused[4];
    Item *item;
    func_0020AE70(self, D_0071C980, 0x340, &settings->second, 5);
    self->vt = D_006B6DF8;
    self->settings = *settings;
    func_00379864(&self->entry);
    self->pos = basis;
    func_0037A6DC(&self->timer, 0);
    self->begin = 0;
    self->finish = 0;
    self->limit = 0;
    self->count = 0;
    func_0037D5C0(self->sub);
    self->active = false;
    self->entry = locate(self->settings.third);
    self->entry.scale = m2c_ee_vec4_bits(5, 5, 5, 1);
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->manager = manager;
    Listener *listener = (Listener *)::operator new(sizeof(Listener));
    func_00378100(listener, func_0035AB88(D_0071C990));
    listener->vt = D_006B6E30;
    func_0037A6DC(&listener->timer, 0);
    func_00378820(self->manager, listener);
    func_0037C384(self);
    self->settings.a = func_0037B960(D_0071C9A8, 0);
    self->settings.b = func_0037B960(D_0071C9B8, 0);
    Child *left = (Child *)::operator new(sizeof(Child));
    startChild(left, self->settings.second);
    left->vt = D_006B6E68;
    func_00379864(&left->entry);
    self->left = left;
    left->pos = self->entry.pos;
    left->dir = (u128)self->pos;
    left->origin = (u128)self->pos;
    func_0020B8F0(left);
    self->start = self->entry.pos;
    self->end = (u128)self->pos;
    Child *right = (Child *)::operator new(sizeof(Child));
    func_0020B498(right, func_0035AB88(D_0071C9C8));
    right->vt = D_006B6E68;
    func_00379864(&right->entry);
    self->right = right;
    right->pos = self->entry.pos;
    right->dir = (u128)self->pos;
    right->origin = (u128)self->pos;
    func_0020B8F0(right);
    for (int i = 0; i < 8; ++i) {
        f32 *x = angleX(self->settings, i);
        f32 *y = angleY(self->settings, i);
        Name *n = nameAt(self->settings, i);
        f32 *weight = weightAt(self->settings, i);
        if (valid(*x) != 1 || valid(*y) != 1)
            continue;
        item = new Item(self);
        item->x = *x;
        item->y = *y;
        Entry e = locateRow(*n);
        item->valid = present(*n);
        item->weight = *weight;
        item->pos = e.pos;
        func_00611970(&self->begin, &item);
    }
}
