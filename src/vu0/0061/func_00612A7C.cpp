/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "m2c_ee_packed.h"

/* Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
struct Name {
    s128 lo, hi;
};
struct Matrix { s128 x, y, z, w; };
struct Entry { s128 pos, dir, scale; Matrix matrix; };

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");

struct Settings {
    Name first, model, clip, path;
    f32 time, height;
    u8 pad[8];
    Name start, mid, end;
};
struct Path { f32 (**vt)(Path *); };
struct Pool { u8 pad[8]; s32 refs; u8 data[1]; };
struct Params {
    Name model, clip;
    u8 pad[16];
    Entry transform;
    u8 tail[16];
};
struct Self {
    const char *vt;
    u8 pad[0x5C];
    Settings settings;
    void *items[6];
    const char *vt2;
    bool active;
    s32 first, second;
    f32 time;
    bool running;
    Path **path;
    void *obj;
    s32 count;
    bool done;
    s128 origin;
    void *pool;
    u8 sub[12];
    s128 pos;
    bool enabled;
    s32 step;
    s128 direction;
    f32 timer, spare;
    s32 frame;
    bool ready;
    f32 delay;
    bool valid;
    Entry start, mid, end;
    s32 index;
    u8 pad354[0x1C];
    f32 a, b;
    s32 speed;
    f32 ratio;
    bool paused;
    s32 state;
    bool visible;
    f32 x, y;
};
extern "C" {
extern const char D_0071CAA0[], D_006B6EC8[], D_006B6F00[], D_0071CAA8[];
extern Pool D_00772900;
void func_0020AE70(Self *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void func_0037A6DC(f32 *, f32);
void func_00379B9C(Entry *, const Name &, s32);
void func_00626C70(void *);
void func_0037A778(void *, s32);
void *func_0025F0CC();
s32 func_0025F14C(void *, const Name *);
void func_0025F5DC(Path **, s32);
void func_00613718(Entry *, Self *, f32);
void func_0037E7A8(Params *, Self *);
void func_0037F5DC(void *, Params *);
void func_0037E84C(void *, const char *);
void func_005DEFEC(void *, void **);
}
static inline u64 Unequal(s128 a, s128 b) { return ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b)); }
static inline s32 Equal(s128 a, s128 b)
{
    s32 result;
    /* matching device: reduce the packed mask in a general purpose register. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(Unequal(a, b)));
    return result;
}

static inline bool PathEmpty(Self *self, s32 low) { return low && Equal(self->settings.path.hi, 0); }
static inline bool StartEmpty(Self *self)
{
    return Equal(self->settings.start.lo, 0) && Equal(self->settings.start.hi, 0);
}
static inline void Set(f32 &t, f32 v) { t = v; }
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 Add(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Sub(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 WithY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}
static inline s128 Normalize(s128 v)
{
    /* The squared length and the result share one variable. */
    Vec r, t = (Vec)v;
    r = __builtin_mips5900_vmul(15, t, t, t);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, t, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(basis, 8, r, 1)), r);
    return (s128)r;
}

extern "C" void func_00612A7C(Self *self, const Settings *settings)
{
    Name scratch;
    u8 alloc[16];
    Entry sample, work;
    union { Params params; Name key; } arg;
    f32 time;
    func_0020AE70(self, D_0071CAA0, 0x3A0, settings, 5);
    self->vt = D_006B6EC8;
    self->settings = *settings;
    /* matching device: form both member addresses before the field stores. */
    void **items = self->items;
    void **obj = &self->obj;
    self->items[0] = 0;
    self->items[1] = 0;
    self->items[2] = 0;
    self->items[3] = 0;
    self->items[4] = 0;
    self->items[5] = 0;
    self->vt2 = D_006B6F00;
    self->active = false;
    self->second = 9;
    self->first = 9;
    Set(self->time, 0);
    self->running = false;
    self->path = 0;
    self->obj = 0;
    self->count = 0;
    self->done = false;
    self->origin = (s128)basis;
    ++D_00772900.refs;
    self->pool = D_00772900.data;
    func_00626C70(alloc);
    func_0037A778(self->sub, 0);
    self->pos = (s128)basis;
    self->enabled = false;
    self->step = 0;
    self->direction = Pack(1, 0, 0, 1);
    func_0037A6DC(&self->timer, 0);
    self->frame = 0;
    self->ready = true;
    func_0037A6DC(&self->delay, 0);
    self->valid = false;
    func_00379864(&self->start);
    func_00379864(&self->mid);
    func_00379864(&self->end);
    self->index = 0;
    func_0037A6DC(&self->a, 0);
    func_0037A6DC(&self->b, 0);
    self->speed = 0;
    self->ratio = 1;
    self->paused = false;
    self->state = 0;
    s32 low;
    /* matching device: test the first half of the path name before the last store to y. */
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(Unequal(self->settings.path.lo, 0)), "m"(self->y));
    self->visible = false;
    self->x = 0;
    self->y = 0;
    if (!PathEmpty(self, low)) {
        int id = func_0025F14C(func_0025F0CC(), &settings->path);
        Path **path = (Path **)::operator new(4);
        func_0025F5DC(path, id);
        self->path = path;
        func_00613718(&sample, self, (*path)->vt[6](*path));
        s128 end = sample.pos;
        func_00613718(&work, self, 0);
        self->direction = Normalize(WithY(Sub(end, work.pos), 0.0f));
    }
    func_0037A6DC(&time, self->settings.time);
    self->timer = time;
    func_0037E7A8(&arg.params, self);
    func_00613718(&work, self, self->timer);
    arg.params.transform = work;
    arg.params.transform.pos = Add(arg.params.transform.pos, Pack(0, self->settings.height, 0, 0));
    arg.params.model = self->settings.model;
    arg.params.clip = self->settings.clip;
    void *model = ::operator new(0xE0);
    func_0037F5DC(model, &arg.params);
    self->obj = model;
    func_0037E84C(model, D_0071CAA8);
    bool named = !StartEmpty(self);
    if (named) {
        arg.key = self->settings.start;
        func_00379B9C(&work, arg.key, 1);
        self->start = work;
        arg.key = self->settings.mid;
        func_00379B9C(&work, arg.key, 1);
        self->mid = work;
        arg.key = self->settings.end;
        func_00379B9C(&work, arg.key, 1);
        self->end = work;
        self->valid = true;
    }
    func_005DEFEC(items, obj);
}
