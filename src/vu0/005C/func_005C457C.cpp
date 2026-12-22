/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "m2c_ee_packed.h"

/* Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
struct Name {
    u128 lo, hi;
};
struct Matrix { u128 x, y, z, w; };
/* The entries hold floats, so their copies may move across the quadword name copies. */
struct Quad { f32 v[4]; } __attribute__((aligned(16)));
struct Entry { Quad pos, dir, scale; f32 matrix[4][4]; } __attribute__((aligned(16)));
static inline u128 &bits(Quad &q) { return *(u128 *)&q; }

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
struct Model;
struct Callback {
    void (**vt)(Callback *, void *);
    u8 pad[12];
    u8 data[1];
};
struct Settings {
    Name first, second, model, spare, track, start, mid, end, extra;
    Callback *callback;
    bool useDefault;
};
struct Self {
    const char *vt;
    u8 pad[0x54];
    const char *vt2;
    bool active;
    s32 first, second, time;
    bool running;
    Settings settings;
    Entry base, start, mid, end;
    Vec firstDelta, secondDelta;
    u8 pad380[4], state[12], anim[0x30];
    Matrix firstMatrix, secondMatrix;
    Model *model;
    f32 timer;
    Callback *callback;
    bool done, paused, ready, hidden;
    u128 pos;
    s32 count;
    f32 delay;
    u8 sub[8];
    bool finished;
    s32 index;
    f32 duration;
};

extern "C" {
extern const char D_007166E0[], D_006B45A8[], D_006B45E0[], D_007166E8[], D_007166F8[];
void func_0020AE70(Self *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void func_0037A6DC(f32 *, f32);
void func_00441F40(Matrix *);
void func_00379B9C(Entry *, const Name &, s32);
void *func_00281870();
void *func_0028197C(void *, const Name &);
Model *func_0027F8CC(void *, const Name *, Matrix *, s32);
void func_0035AB88(Name *, const char *);
void func_00378C50(void *);
void func_003809E8(void *, const Name &, const Name &, const Name &, f32);
void func_0037D5C0(void *);
}

extern "C" void func_005C457C(Self *self, const Settings *settings)
{
    Name empty, spare[2], label, key;
    Matrix copy, work;
    Entry point, result;
    func_0020AE70(self, D_007166E0, 0x480, &settings->second, 5);
    self->vt = D_006B45A8;
    self->vt2 = D_006B45E0;
    self->active = false;
    self->second = 9;
    self->first = 9;
    self->time = 0;
    self->running = false;
    self->settings = *settings;
    func_00379864(&self->base);
    func_00379864(&self->start);
    func_00379864(&self->mid);
    func_00379864(&self->end);
    int i = 1;
    do {
        --i;
        /* matching device: retain the five idle cycles for each count. */
        asm("nop\n\tnop\n\tnop\n\tnop\n\tnop" : "+r"(i));
    } while (i != -1);
    func_00378C50(self->state);
    empty.lo = 0;
    empty.hi = 0;
    func_0035AB88(&label, D_007166E8);
    key = settings->track;
    func_003809E8(self->anim, label, key, empty, 0);
    func_00441F40(&self->firstMatrix);
    func_00441F40(&self->secondMatrix);
    func_0037A6DC(&self->timer, 0);
    self->callback = settings->callback;
    func_0037A6DC(&self->delay, 0);
    func_0037D5C0(self->sub);
    self->finished = false;
    self->index = 0;
    self->done = false;
    self->paused = false;
    self->duration = 0;
    func_00441F40(&work);
    identity(work);
    copy = work;
    self->firstMatrix = copy;
    self->secondMatrix = work;
    if (self->settings.useDefault) {
        bits(self->mid.pos) = m2c_ee_vec4_bits(0, 0, -100, 1);
        bits(self->end.pos) = m2c_ee_vec4_bits(0, 0, -200, 1);
        bits(self->start.pos) = m2c_ee_vec4_bits(0, 0, 0, 1);
    } else {
        func_00379864(&point);
        key = self->settings.start;
        func_00379B9C(&result, key, 0);
        point = result;
        self->start.pos = point.pos;
        key = self->settings.mid;
        func_00379B9C(&result, key, 0);
        point = result;
        self->mid.pos = point.pos;
        key = self->settings.end;
        func_00379B9C(&result, key, 0);
        point = result;
        self->end.pos = point.pos;
    }
    self->firstDelta = __builtin_mips5900_vsub(15, (Vec)bits(self->mid.pos), (Vec)bits(self->start.pos), basis);
    self->secondDelta = __builtin_mips5900_vsub(15, (Vec)bits(self->end.pos), (Vec)bits(self->mid.pos), basis);
    u128 xy = m2c_ee_ppacw_bits(20.0f, 20.0f);
    u128 zw = m2c_ee_ppacw_bits(1.0f, 20.0f);
    u128 scale = m2c_ee_ppacw(zw, xy);
    bits(self->start.scale) = bits(self->mid.scale) = bits(self->end.scale) = scale;
    func_00441F40(&copy);
    identity(copy);
    work = copy;
    void *registry = func_00281870();
    func_0035AB88(&key, D_007166F8);
    self->model = func_0027F8CC(func_0028197C(registry, key), &settings->model, &work, 0);
    self->pos = m2c_ee_vec4_bits(0, 0, 0, 1);
    self->count = 1;
    self->hidden = false;
    self->ready = false;
    Callback *cb = self->callback;
    if (cb)
        cb->vt[0](cb, cb->data);
}
