#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the position and velocity operations. */
typedef float Vec __attribute__((vector_size(16)));
struct Vec4;
struct Matrix { s128 row[4]; };
struct Name { s128 part[2]; };
extern "C" s128 func_0044BD80(s128, s32, f32);

/* matching device: the pointer is const, so each reference keeps its own stack slot. */
struct Lane {
    Vec4 *const p;
    s32 i;
    Lane(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 v) const;
};

struct Vec4 {
    s128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    s128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word into a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void Lane::operator=(f32 v) const
{
    p->q = func_0044BD80(p->q, i, v);
}

/* matching device: the constructor sets the order in which the fields are loaded.
   Input and output of the jump solver func_00105E98. */
struct Throw {
    f32 start, end, time, peak, gravity, speed;
    Throw(f32 start_, f32 end_, f32 time_, f32 peak_, f32 gravity_, f32 speed_)
        : start(start_), end(end_), time(time_), peak(peak_), gravity(gravity_), speed(speed_) {}
};

struct Partner {
    u8 gap[0x58];
    s32 kind;
};

/* Inferred from the state dispatch, jump motion, child object and event calls. */
struct Actor {
    void *vt;
    u8 gap04[0x5c];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[4];
    s32 pending;
    u8 blocked, gap79[2], active;
    u8 gap7c[0x64];
    void *model;
    u8 gapE4[12];
    Vec4 position, direction;
    u8 gap110[16];
    f32 delta;
    u8 gap124[12];
    f32 lean;
    Partner *partner;
    u8 gap138[12];
    void *child;
    u8 gap148[4];
    f32 elapsed;
    bool waiting;
    u8 gap151[15];
    u8 ready;
    u8 gap161[0x37];
    f32 gravity, flight, peak, speed, limit;
    u8 gap1ac[0x2674 - 0x1ac];
    f32 current;
    u8 gap2678[4];
    f32 maximum;
    u8 gap2680[0x3380 - 0x2680];
    Vec4 velocity;
    f32 remaining;
    u8 gap3394[4];
    u8 leaning, joined;
};

extern "C" {
void func_001043E8(void *, s32, u8);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
s32 func_001058B4(s32);
void func_00105E98(Throw *, s32);
s128 func_001063BC(s128);
s32 func_00106610(s32, s32, f32);
/* matching device: the caller uses the result, so it is declared s32; the definition returns nothing. */
s32 func_00106668(s128, s128, s32);
s128 func_001066C0(s128, s128, f32);
s128 func_00108830(void);
void func_00108990(const char *, f32);
s32 boss_Cutin_create(const char *, u8, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
f32 func_0010B0D4(s32, s32);
void func_0010BC58(void);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010D080(void *, s128);
void func_0010E4CC(void *, Actor *, const Name &, void *, s32);
/* matching device: the second argument is a number here and a pointer in the definition. */
s32 func_0010E7F0(void *, s32);
void func_0010EFE0(void *, const char *);
/* matching device: the matrix is returned by value; the definition spells the result as a pointer argument. */
Matrix func_0010F56C(void *, const char *);
void *getPlayer(void);
s128 func_00235940(void *, s128);
void func_00275BC4(void *);
Name Octaword_fromText(const char *);
s128 func_00495A60(Actor *);
/* matching device: the owner is a pointer here and a word in the definition. */
void boss_JanetWeapon_construct(void *, s128, s128, Actor *, u8, f32);
void *_Znwj(u32);
void _ZdlPv(void *);
extern u8 D_00631858[];
extern u8 D_0063189C;
extern s32 D_0072C794;
extern const char D_006C2F70[], D_006C2FA0[], D_006C3128[], D_006C3148[], D_006C3180[], D_006C3270[];
extern const char D_006C3558[], D_006C3570[], D_006C3B50[], D_006C3B60[];
}

static inline s128 Add(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Sub(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Scale(s128 a, f32 k) { return (s128)__builtin_mips5900_vmulf(15, (Vec)a, k, (Vec)a); }

static inline bool IsBusy(Partner *p) { return !(p->kind == 2 || p->kind == 3); }

static inline void Integrate(Actor *p)
{
    f32 dt = p->delta;
    Vec4 *position = &p->position;
    position->q = Add(position->q, Scale(p->velocity.q, dt));
    p->velocity[1] = p->velocity[1] - p->gravity * dt;
}

static inline void Launch(Actor *p, s128 target, Throw &jump)
{
    func_00105E98(&jump, 1);
    p->velocity[1] = jump.speed;
    p->remaining = jump.time;
    p->velocity.q = Scale(Sub(target, p->position.q), 1.0f / p->flight);
    p->velocity[1] = jump.speed;
}

static inline void Choose(Actor *p)
{
    s32 offset = 2 - func_00106668(p->position.q, func_00108830(), 0);
    s32 index = func_001058B4(func_00106610(0, 3, p->current / p->maximum) * 3 + offset);
    s32 choices[6] = {5, 6, 7, 2, 3, 4};
    func_001043E8(p, choices[index], 1);
    p->active = 1;
    if (p->elapsed >= p->limit)
        func_001043E8(p, 7, 1);
}

extern "C" void func_00493BA4(Actor *p)
{
    u8 *base = (u8 *)p;
    s32 state = -1;
    p->elapsed = 0.0f;
    if (!p->blocked && !(p->delay > p->elapsed))
        state = p->state;
    switch (state) {
    case -1:
        break;
    case 0:
        func_0010A73C(base + 0x26D0, 0);
        func_0010A744(base + 0x26D0, 0);
        if (!IsBusy(p->partner))
            Choose(p);
        else
            func_00104470(p, 1);
        break;
    case 1: {
        f32 volume = 0.7f;
        func_0010EFE0(p->model, D_006C2FA0);
        void *child = _Znwj(0x1F0);
        func_0010E4CC(child, p, Octaword_fromText(D_006C3B50), D_00631858, 1);
        p->child = child;
        func_0010EFE0(child, D_006C2FA0);
        func_0010CD64(base + 0xAA0, volume);
        func_0010D080(base + 0xAA0, p->position.q);
        func_0010CD64(base + 0x23F0, volume);
        p->joined = 0;
        boss_Cutin_create(D_006C3B60, 1, 3.25f);
        func_0010CD14(base + 0x11F0);
        func_0010CD64(base + 0x1270, 3.5f);
        D_0072C794 = 0;
        D_0063189C = 1;
        func_00104470(p, 1);
        p->delay = 0.8f;
        break;
    }
    case 2: {
        void *child = p->child;
        if (child) {
            func_00275BC4(child);
            _ZdlPv(child);
        }
        p->child = 0;
        func_00104470(p, 1);
        p->delay = 0.2f;
        break;
    }
    case 3:
        func_0010BC58();
        func_00108990(D_006C3128, 0.5f);
        p->ready = 0;
        func_00104470(p, 1);
        p->delay = 0.1f;
        break;
    case 4: {
        func_00104470(p, 1);
        s128 target = m2c_ee_vec4_bits(-210.0f, 0.0f, 0.0f, 0.0f);
        p->position[1] = 0.0f;
        Throw jump(p->position[1], 50.0f, p->flight, p->peak, p->gravity, p->speed);
        Launch(p, target, jump);
        p->leaning = 0;
        break;
    }
    case 5:
        if (func_0010E7F0(p->model, 0))
            p->leaning = 1;
        if (p->leaning)
            p->lean += p->delta * 25.0f;
        p->direction.q = func_001066C0(p->direction.q, m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f), 0.5f);
        Integrate(p);
        p->remaining -= p->delta;
        if (p->remaining <= 0.2f) {
            p->lean = 0.0f;
            func_0010EFE0(p->model, D_006C3128);
            func_00104470(p, 1);
        }
        break;
    case 6: {
        func_0010A73C(base + 0x26D0, 1);
        func_0010A744(base + 0x26D0, 1);
        Vec4 player;
        player.q = func_00108830();
        if (player[0] <= -160.0f)
            p->direction.q = func_001066C0(p->direction.q, m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 0.0f), 0.6f);
        else
            p->direction.q = func_001066C0(p->direction.q, func_001063BC(p->position.q), 0.6f);
        Integrate(p);
        p->remaining -= p->delta;
        if (p->remaining <= 0.0f) {
            p->position[1] = 50.0f;
            func_0010D080(base + 0x640, p->position.q);
            func_0010CD14(base + 0x640);
            func_0010CD14(base + 0x2570);
            func_00104470(p, 1);
        }
        break;
    }
    case 7: {
        p->waiting = 1;
        s32 on;
        /* matching device: form the second flag value after the first flag store. */
        asm("li %0,1" : "=r"(on) : "m"(p->waiting));
        p->active = on;
        Vec4 player;
        player.q = func_00108830();
        if (player[0] <= -160.0f)
            p->direction.q = m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 0.0f);
        else
            p->direction.q = func_00495A60(p);
        f32 volume = 3.4f;
        func_0010EFE0(p->model, D_006C3148);
        func_00104470(p, 1);
        D_0063189C = 0;
        func_0010CD64(base + 0xF00, volume);
        func_0010CD64(base + 0xFE0, volume);
        func_0010CD64(base + 0x12F0, 4.4f);
        p->delay = 1.6f;
        break;
    }
    /* After the last shot this state also runs the wait test below. */
    case 8:
        if (D_0072C794 < 7) {
            bool odd = D_0072C794 & 1;
            s128 hand = *(odd ? &func_0010F56C(p->model, D_006C3558).row[3] : &func_0010F56C(p->model, D_006C3570).row[3]);
            bool spread = D_0072C794 >= 5;
            boss_JanetWeapon_construct(_Znwj(0x410), hand, func_00235940(getPlayer(), hand), p, spread, -1.0f);
            func_0010CD14(base + 0x2070);
            D_0072C794++;
            p->delay = func_0010B0D4(0, func_00106610(1, 5, p->current / p->maximum));
        } else {
            func_00104470(p, 1);
        }
    case 9:
        if (func_001044B8(p, 1) >= func_0010B0D4(1, func_00106610(1, 5, p->current / p->maximum))) {
            func_0010CD9C(base + 0xF00);
            func_0010CD9C(base + 0xFE0);
            func_00104470(p, 1);
            func_0010A744(base + 0x26D0, 0);
            func_0010A73C(base + 0x26D0, 0);
        }
        break;
    case 10:
        D_0063189C = 1;
        func_0010EFE0(p->model, D_006C2F70);
        p->pending = 0;
        p->blocked = 1;
        func_00104470(p, 1);
        func_0010CD9C(base + 0x12F0);
        func_0010CD14(base + 0x1370);
        break;
    case 11: {
        s128 target = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
        Throw jump(p->position[1], 0.0f, p->flight, p->peak, p->gravity, p->speed);
        Launch(p, target, jump);
        func_0010EFE0(p->model, D_006C3180);
        func_00104470(p, 1);
        p->delay = 0.4f;
        func_001043E8(p->partner, 2, 1);
        p->waiting = 0;
        break;
    }
    case 12:
        Integrate(p);
        p->remaining -= p->delta;
        if (p->remaining <= 0.1f) {
            func_00104470(p, 1);
            func_0010EFE0(p->model, D_006C3270);
        }
        break;
    case 13:
        Integrate(p);
        if (p->remaining <= 0.0f) {
            func_00104470(p, 1);
            p->position[1] = 0.0f;
            func_0010D080(base + 0x640, p->position.q);
            func_0010CD14(base + 0x640);
            func_0010CD14(base + 0x1F70);
            p->pending = 0;
            p->blocked = 1;
        }
        p->remaining -= p->delta;
        break;
    case 14:
        func_0010A744(base + 0x26D0, 1);
        func_0010A73C(base + 0x26D0, 1);
        Choose(p);
        break;
    }
}
