#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU transform and the constant W vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec basis asm("vf0");

/* matching device: test all four packed word comparisons at once. */
static inline s32 equal(s128 a, s128 b)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}

/* Inferred from the record queries, transform copies and animation calls. */
struct Name {
    s128 lo, hi;
    bool operator==(const Name &n) const {
        return equal(lo, n.lo) && equal(hi, n.hi);
    }
};
struct Matrix { s128 x, y, z, w; };
struct Rows { Vec x, y, z, w; };
struct Record {
    u8 pad[0x20];
    s128 pos, rotation, scale;
    s32 pad50, count, pad58;
    Name *args;
};
struct Actor {
    u8 pad[0x114];
    f32 rate;
    u8 pad118[9];
    bool flag;
};
struct Child {
    const char *vt;
    u8 pad[0x2C];
    s128 pos, scale;
    u8 pad50[0x30];
    f32 rate;
    u8 pad84[0x1C];
};
struct Self {
    const char *vt;
    u8 pad[0x54];
    const char *vt58;
    Self *owner;
    u8 state[0x250];
    const char *vt2B0;
    void *data;
    u8 ready;
    Matrix base;
    Child *child;
    u8 pad304[12];
    u8 work[0x290];
    u8 enabled;
    s32 count;
    Record **records;
    Record *root;
    f32 rate;
    s32 total;
    Actor **actors;
    s32 *ids;
    u8 active;
    Matrix transform;
    s32 pad610;

    static bool countAsActor(Record **records, s32 i, const Name &name, Name *args) {
        /* matching device: keep the count pass flag in t1 across the packed comparison. */
        register bool ok asm("t1") = false;
        if (args[0] == name) {
            /* matching device: reload the slot after comparing the name. */
            s32 count = ((Record *volatile *)records)[i]->count;
            if (count >= 3)
                ok = true;
        }
        /* matching device: widen the flag into the branch register. */
        register s32 result asm("t7") = ok;
        return result;
    }
    static bool matchesActor(Record **records, s32 i, const Name &name) {
        /* matching device: the creation pass uses t0 while t1 holds the table. */
        register bool ok asm("t0") = false;
        if (records[i]->args[0] == name) {
            /* matching device: reload the slot after comparing the name. */
            s32 count = ((Record *volatile *)records)[i]->count;
            if (count >= 3)
                ok = true;
        }
        /* matching device: widen the flag into the branch register. */
        register s32 result asm("t7") = ok;
        return result;
    }
};
struct Work {
    Matrix a, b;
    Name key;
    struct Move { Vec lo, hi; } second, first;
    s128 type, query, group, scale, pos;
    s128 dir;
};

extern "C" {
extern const char D_006EFA60[], D_006AFB78[], D_006AFBB0[], D_006AFBE8[], D_006AFBC0[];
extern s128 D_006EF990, D_006EF9A0, D_006EF9B0;
extern Name D_006EF9C0, D_006EF9E0, D_006EFA00;
extern Work::Move D_006EFA20, D_006EFA40;
void func_0020AE70(Self *, const char *, s32, const Name *, s32);
void func_005264FC(void *);
void func_00441F40(Matrix *);
void func_004432CC(void *);
s32 func_00291E68(const s128 *);
s32 func_00291EC8(const s128 *, Record **);
Matrix *func_00359E74(Matrix *, s128);
f32 atoff(const char *);
Actor *func_00291F2C(const Name *, s128 *, Vec *, s128 *);
s32 func_00276B68(Actor *, const Name &, u8, u32, f32);
void func_002767F4(Actor *);
f32 func_002773D4(Actor *, s32, s32);
s32 func_00277138(Actor *, const Work::Move *, const Work::Move *);
void *func_0025F0CC();
s32 func_0025F14C(void *, const Name *);
void func_0027651C(Actor *, s32);
void func_0020B498(Child *, const Name &);
void func_0020B8F0(Child *);
}

static inline Vec forward(Vec rx, Vec ry, Vec rz, Vec rw)
{
    /* matching device: the first mask writes XYW and the next writes Z before any lane is used. */
    Vec v;
    v = __builtin_mips5900_vsub(11, basis, basis, v);
    v = __builtin_mips5900_vaddbc(4, basis, basis, 8, v);
    Vec acc = __builtin_mips5900_vmulbc(15, rx, v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, ry, v, 2, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, rz, v, 4, acc);
    return __builtin_mips5900_vmaddbc(15, acc, rw, v, 8, acc);
}

extern "C" void func_00525EE8(Self *self, const Name &name)
{
    Work w;
    func_0020AE70(self, D_006EFA60, sizeof(Self), &name, 1);
    self->vt = D_006AFB78;
    self->vt58 = D_006AFBB0;
    self->owner = self;
    func_005264FC(self->state);
    self->vt2B0 = D_006AFBE8;
    self->data = self->state;
    self->ready = 0;
    func_00441F40(&self->base);
    func_004432CC(self->work);
    self->enabled = 0;
    self->count = 0;
    self->records = 0;
    self->root = 0;
    self->rate = 0.0f;
    self->total = 0;
    self->actors = 0;
    self->ids = 0;
    self->active = 0;
    func_00441F40(&self->transform);
    self->pad610 = 0;
    w.type = D_006EF990;
    func_00291E68(&w.type);
    Record **start = new Record *[1];
    w.query = D_006EF9A0;
    func_00291EC8(&w.query, start);
    s128 q = start[0]->rotation;
    func_00441F40(&w.b);
    w.a = *func_00359E74(&w.b, q);
    self->transform = w.a;
    s128 p = start[0]->pos;
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p));
    self->transform.w = m2c_ee_pcpyld(zw, p);
    delete[] start;

    w.group = D_006EF9B0;
    self->count = func_00291E68(&w.group);
    self->records = new Record *[self->count];
    func_00291EC8(&w.group, self->records);
    for (s32 i = 0; i < self->count; ++i) {
        if (self->records[i]->count == 0)
            continue;
        w.key = D_006EF9C0;
        if (self->records[i]->args[0] == w.key) {
            /* matching device: keep the root assignment and its subsequent read separate. */
            self->root = ((Record *volatile *)self->records)[i];
            Record *root = self->records[i];
            f32 *rate = &self->rate;
            f32 value = root->count >= 2 ? atoff((const char *)&root->args[1]) : 0.0f;
            *rate = value;
        }
        /* matching device: reload the table in t4 and copy the key after reading args. */
        register Record **list asm("t4") = self->records;
        Name *args = list[i]->args;
        __builtin_memcpy(&w.key, &D_006EF9E0, sizeof(Name));
        if (Self::countAsActor(list, i, w.key, args))
            ++self->total;
    }

    self->actors = new Actor *[self->total];
    self->ids = new s32[self->total];
    s32 n = 0;
    for (s32 i = 0; i < self->count; ++i) {
        if (self->records[i]->count == 0)
            continue;
        w.key = D_006EFA00;
        if (Self::matchesActor(self->records, i, w.key)) {
            /* matching device: read the slot again to get the rotation for this actor. */
            s128 rotation = ((Record *volatile *)self->records)[i]->rotation;
            func_00441F40(&w.a);
            Rows *rows = (Rows *)func_00359E74(&w.a, rotation);
            /* matching device: use vector loads and retain the packed matrix copy. */
            Vec rx = rows->x;
            w.b.x = (s128)rx;
            Vec ry = rows->y;
            w.b.y = (s128)ry;
            Vec rz = rows->z;
            w.b.z = (s128)rz;
            Vec rw = rows->w;
            w.b.w = (s128)rw;
            Record *row = self->records[i];
            Vec dir = forward(rx, ry, rz, rw);
            w.dir = (s128)dir;
            w.scale = row->scale;
            w.pos = row->pos;
            Actor *actor = func_00291F2C(&row->args[1], &w.pos, (Vec *)&w.dir, &w.scale);
            actor->flag = 0;
            self->actors[n] = actor;
            if (func_00276B68(actor, self->records[i]->args[2], 1, 0, 0.0f))
                func_002767F4(actor);
            func_002773D4(actor, 0, 0);
            w.second = D_006EFA20;
            w.first = D_006EFA40;
            func_00277138(self->actors[n], &w.first, &w.second);
            self->actors[n]->rate = 0.166666f;
            if (self->records[i]->count >= 4) {
                Name *args = self->records[i]->args;
                self->ids[n] = func_0025F14C(func_0025F0CC(), &args[3]);
            } else {
                self->ids[n] = -1;
            }
            func_0027651C(self->actors[n], 0);
            ++n;
        }
    }
    Child *child = (Child *)::operator new(sizeof(Child));
    func_0020B498(child, name);
    child->vt = D_006AFBC0;
    child->pos = self->root->pos;
    child->scale = self->root->scale;
    child->rate = self->rate;
    self->child = child;
    func_0020B8F0(child);
}
