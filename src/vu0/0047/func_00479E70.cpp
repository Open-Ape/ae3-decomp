#include "common.h"
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));
static inline s128 Sub(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Scale(s128 v, f32 f) { return (s128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }

struct Name { s128 lo, hi; };
struct Component { s128 *value; s32 axis; };

/* matching device: extract the indicated word using the EE shift register. */
static inline f32 readLane(s128 v, s32 lane)
{
    s128 shifted;
    f32 f;
    /* matching device: the three delay cycles precede mtsab. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
        : "=r"(shifted) : "r"(lane * 4), "r"(v));
    /* matching device: keep just the selected scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(shifted));
    return f;
}

/* State, timing and vector roles are inferred from dispatch and movement. */
struct Actor {
    u8 gap00[0x60];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[4];
    s32 pending;
    u8 blocked, gap79[2], active;
    f32 scale;
    u8 gap80[0x60];
    void *model;
    u8 gapE4[12];
    s128 position, direction;
    u8 gap110[16];
    f32 delta;
    u8 gap124[12];
    void *other;
    u8 gap134[0x1F0 - 0x134];
    s32 reset;
    u8 gap1F4[0x2F0 - 0x1F4];
    s32 mode;
    u8 gap2F4[12];
    f32 height;
    u8 gap304[0x2050 - 0x304];
    s128 start;
    f32 time;
    s128 target;
    s128 velocity;
};
struct Entry {
    struct Methods { void *gap[2]; void (*set)(Entry *, bool, s32); } *vt;
};
struct Index {
    struct Methods { void *gap[2]; Entry *(*lookup)(Index *, s128); } *vt;
};

extern "C" {
void *_Znwj(u32);
void func_001043E8(void *, s32, u8);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
void func_00105378(void *);
s128 func_00108830(void);
void func_00108990(const char *, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010EFE0(void *, const char *);
void func_00207F90(void *);
void Octaword_fromText(Name *, const char *);
void func_00105380(void *);
s32 boss_Cutin_create(const char *, u8, f32);
void func_0010BC58(void);
Actor *entities_find_0020B130(const Name *);
Index *getPlayer(void);
void boss_ThrowObject_006A5110_construct(void *);
void boss_ShildSp_construct(void *);
extern const char D_006BFAA0[], D_006C00D0[], D_006C00F0[], D_006C0830[];
extern const char D_006C09A8[], D_006C09B8[], D_006C09C8[], D_006C09D8[];
extern s128 D_006C0940;
extern u8 *D_0072C750;

static inline void setEntry(const s128 &key, bool enabled)
{
    Index *index = getPlayer();
    Entry *entry = index->vt->lookup(index, key);
    entry->vt->set(entry, enabled, 0);
}

/* matching device: -mvu0-use-vf1-vf31 enables interpolation on the vector unit. */
void func_00479E70(Actor *p)
{
    Name name, initial;
    Component x;
    s128 point;
    u8 *base = (u8 *)p;
    Actor *other;
    s32 state = -1;
    if (!p->blocked && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case 0: {
        func_0010A73C(base + 0x2D70, 1);
        func_0010A744(base + 0x2D70, 1);
        p->time = 0;
        p->start = p->position;
        p->target = m2c_ee_vec4_bits(0, p->height, -100, 0);
        p->velocity = Scale(Sub(p->target, p->start), 1.0f);
        p->mode = 2;
        D_0072C750 = 0;
        p->time = 1.0f;
        func_00104470(p, 1);
        Octaword_fromText(&initial, D_006C0830);
        other = entities_find_0020B130(&initial);
        if (other)
            func_001043E8(other, 1, 1);
        else
            boss_ShildSp_construct(_Znwj(0x230));
        break;
    }
    case 1:
        p->position = p->start;
        if (func_001044B8(p, 1) >= 1.5f) {
            Octaword_fromText(&name, D_006C00F0);
            other = entities_find_0020B130(&name);
            if (other)
                func_001043E8(other, 8, 1);
        }
        if (func_001044B8(p, 1) >= 2.0f) {
            Index *list = getPlayer();
            s128 key = D_006C0940;
            Entry *entry = list->vt->lookup(list, key);
            entry->vt->set(entry, true, 0);
            setEntry(key, false);
            boss_Cutin_create(D_006C09A8, 1, 0.05f);
            func_0010CD14(base + 0x1420);
            func_00104470(p, 1);
            p->delay = 0.1f;
        }
        break;
    case 2: {
        setEntry(D_006C0940, true);
        func_00108990(D_006C09B8, 0.0f);
        func_00105380(base + 0x140);
        func_00207F90(base + 0x140);
        p->mode = 1;
        p->position = m2c_ee_vec4_bits(0, p->height, -100, 0);
        p->direction = m2c_ee_vec4_bits(0, 0, 1, 0);
        func_0010EFE0(p->model, D_006BFAA0);
        func_0010EFE0(p->other, D_006BFAA0);
        p->blocked = 1;
        p->pending = 0;
        u8 *effect = (u8 *)_Znwj(0x360);
        boss_ThrowObject_006A5110_construct(effect);
        D_0072C750 = effect;
        func_00104470(p, 1);
        p->delay = 2.0f;
        func_0010A73C(base + 0x2D70, 0);
        func_0010A744(base + 0x2D70, 0);
        break;
    }
    case 3:
        point = func_00108830();
        x.value = &point;
        x.axis = 0;
        if (readLane(point, x.axis) > 0.0f)
            func_00108990(D_006C09C8, 0.0f);
        else
            func_00108990(D_006C09D8, 0.0f);
        func_00105378(base + 0x140);
        func_0010BC58();
        Octaword_fromText(&name, D_006C00F0);
        other = entities_find_0020B130(&name);
        if (other)
            func_001043E8(other, 9, 1);
        func_00104470(p, 1);
        break;
    case 4:
        if (D_0072C750[0x124] == 1) {
            func_00104470(p, 1);
            func_00108990(D_006C00D0, 0.6f);
        }
        break;
    case 5:
        Octaword_fromText(&name, D_006C0830);
        other = entities_find_0020B130(&name);
        if (other)
            func_001043E8(other, 2, 1);
        func_0010A73C(base + 0x2D70, 1);
        func_0010A744(base + 0x2D70, 1);
        p->scale = 0.5f;
        func_001043E8(p, 1, 1);
        p->reset = 0;
        break;
    }
}
}
