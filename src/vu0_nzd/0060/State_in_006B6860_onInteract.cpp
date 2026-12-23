/* matching device: -mvu0-use-vf1-vf31 enables the VU0 moves and vector sums. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };

/* Layouts inferred from the calls and field accesses. Names are guesses. */
struct Handle { s16 index, serial; };
struct Effect { u8 pad[0x40]; s128 scale; };
struct Force { void (**table)(Force *, const Matrix &, s32); };
struct Player { Force *(**table)(Player *, s128); };
struct Body {
    u8 pad0[0x33C];
    f32 minSpeed;
    f32 pushScale;
    u8 pad344[0x32C];
    s128 rotation;
    u8 pad680[0x50];
    Matrix world;
};
struct Machine {
    u8 pad0[0x14];
    Body *body;
    u8 pad18[0x170];
    f32 speed;
    u8 pad18C[4];
    s32 frames;
};
struct State_in_006B6860 {
    u8 pad0[0x14];
    Machine *machine;
};

extern "C" {
extern const s128 D_0071BD20;
extern const char D_0071BD30[]; /* fx_com_SmokeRound */
void func_00441F40(void *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
s128 func_00468E24(const Matrix *, s128);
Player *getPlayer();
s128 func_0037A948();
Vec func_00359D08();
Effect *func_001652A8(Handle *);
void func_00165578(Handle *, const Name *, s128);
void Octaword_fromText(Name *, const char *);
}

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Matrix rotation(s128 q)
{
    Matrix m;
    func_00441F40(&m);
    return *func_00359E74(&m, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix translate(s128 position)
{
    Matrix m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 row = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(row, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    Matrix r;
    r.x = m.x;
    r.y = m.y;
    r.z = m.z;
    r.w = m.w;
    return r;
}

static inline f32 absf(f32 x)
{
    f32 r;
    /* matching device: take the absolute value after the body pointer is loaded. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

extern "C" void State_in_006B6860_onInteract(State_in_006B6860 *self)
{
    if (absf(self->machine->speed) > self->machine->body->minSpeed) {
        Player *player = getPlayer();
        Force *force = player->table[2](player, D_0071BD20);
        Matrix local = rotation(self->machine->body->rotation) * self->machine->body->world;
        Machine *owner = self->machine;
        s128 push = func_00468E24(&local, vec4(owner->speed * owner->body->pushScale, 0.0f, 0.0f, 1.0f));
        force->table[0](force, translate(push), 2);
        if (self->machine->frames % 19 == 1) {
            Handle handle;
            Name name, text;
            Octaword_fromText(&text, D_0071BD30);
            name = text;
            s128 origin = func_0037A948();
            Vec jitter = func_00359D08();
            jitter = __builtin_mips5900_vmulf(15, jitter, 1.0f, jitter);
            func_00165578(&handle, &name, (s128)__builtin_mips5900_vadd(15, (Vec)origin, jitter, jitter));
            func_001652A8(&handle)->scale = vec4(0.4f, 0.4f, 0.4f, 1.0f);
        }
    }
}
