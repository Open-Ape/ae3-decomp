/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: read the VU zero and unit lanes from vf0. */
register Vec basis asm("vf0");

static inline s32 equal(s128 a, s128 b)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the packed comparison to one flag without a scheduling gap. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

struct Name {
    s128 words[2];
    bool empty() const { return equal(words[0], 0) && equal(words[1], 0); }
};

/* A reference to one float of a point. */
struct Point;
struct Lane {
    Point *const p;
    const s32 i;
    Lane(Point *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 f) const;
    operator f32() const;
};
struct Point {
    s128 q;
    Point() {}
    Lane operator[](s32 i) { return Lane(this, i); }
};

struct Matrix { s128 x, y, z, w; };

struct Volume {
    const void *vtable;
    s32 left, pan, right;
    bool muted;
};

extern "C" {
extern const char D_00715F88[];
extern const u8 D_006B4578[], D_006B4598[];
/* matching device: not const, so the load keeps its place. */
extern Name D_007165E0;
void *func_00253074(void);
s32 func_00253260(void *, const Name *);
void *func_0027F8CC(void *, const Name *, const Matrix &, s32);
void *func_00281870(void);
/* matching device: the definition spells the pointers and the result with other types of the same size. */
void *func_0028197C(void *, const Name *);
void Octaword_fromText(Name *, const char *);
/* matching device: the definition returns a float vector. The quadword keeps the product in a general register. */
s128 func_00359D08(void);
/* matching device: the definition spells the second pointer as s32. */
void func_00383E00(void *, Volume *);
void func_0038424C(void *, const Name *, s32);
void func_00441F40(Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044BD80(s128, s32, f32);
}

/* matching device: the game's lane read shifts the wanted word down before the transfer. */
inline Lane::operator f32() const
{
    s128 t;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: transfer the selected low word. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void Lane::operator=(f32 f) const { p->q = func_0044BD80(p->q, i, f); }

static inline f32 absolute(f32 f)
{
    f32 result;
    /* matching device: abs.s as a helper keeps the lane stores ahead of the lane read. */
    asm("abs.s %0,%1" : "=f"(result) : "f"(f));
    return result;
}

static inline s128 multiply(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a);
}

static inline void identity(Matrix &m)
{
    func_00441F40(&m);
    u128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((u128)basis));
    u128 y = m2c_ee_pcpyud(w, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.y = y;
    m.x = x;
    m.z = z;
}

struct End {
    Point position, speed, acceleration;
    End()
    {
        position.q = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
        speed.q = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
        acceleration.q = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    }
};

/* Layout shared with func_005C3984. */
struct Link {
    const void *vtable;
    bool dead;
    Name name, effect;
    s32 bounces;
    f32 time, length;
    s32 effects;
    End ends[2];
    void *model;
    s32 frames;
    void *sound;
    Volume volume;
};

inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

/* matching device: the two loop variables are set in scopes of their own, which moves their live ranges into the
 * registers the original uses. */
static inline void setBegin(End *&end, End *first) { end = first; }
static inline void setLast(s32 &left, s32 count) { left = count - 1; }

extern "C" void func_005C35F4(Link *self, Name name, s32 effects, Name key)
{
    self->vtable = D_006B4578;
    self->dead = false;
    self->name = name;
    self->time = 0.0f;
    self->length = 5.0f;
    self->effects = effects;

    End *end;
    s32 left;
    setBegin(end, self->ends);
    setLast(left, 2);
    while (left != -1) {
        new (end) End;
        end++;
        left--;
    }

    Volume *volume = &self->volume;
    self->sound = 0;
    self->volume.vtable = D_006B4598;
    self->volume.left = 100;
    self->volume.pan = 0;
    self->volume.right = 100;
    self->volume.muted = false;
    self->frames = 0;

    Matrix unit;
    Name text;
    identity(unit);
    Octaword_fromText(&text, D_00715F88);
    self->effect = text;
    self->bounces = 0;
    if (!key.empty()) {
        void *sound = ::operator new(4);
        func_0038424C(sound, &key, 1);
        self->sound = sound;
/* matching device: the definition spells the second pointer as s32. */
        func_00383E00(sound, volume);
    }
    if (func_00253260(func_00253074(), &name) >= 0) {
        void *models = func_00281870();
        text = D_007165E0;
        self->model = func_0027F8CC(func_0028197C(models, &text), &self->name, unit, 0);
        for (s32 i = 0; i < 2; i++) {
            self->ends[i].speed.q = multiply(func_00359D08(), m2c_ee_vec4_bits(0.5f, 2.0f, 0.5f, 1.0f));
            self->ends[i].speed[1] = absolute(self->ends[i].speed[1]);
            self->ends[i].acceleration[1] = -0.1f;
        }
    } else {
        self->model = 0;
    }
}
