/* Starts the step effect and sound of an actor's foot; mode selects which of the entry's effects is used. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Layouts inferred from the accesses in this function. */
typedef float Vec __attribute__((vector_size(16)));
struct Name { char text[32]; } __attribute__((aligned(16)));
struct Handle { u16 id, generation; };
struct Random;
struct Matrix { s128 row[4]; };
struct Entry { u8 pad[0x40]; Name step, trail, heavy; };
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 ground;
    u8 pad60[0x2A0];
    u8 surface[0x20];
    s128 direction;
    u8 pad330[0x14E];
    bool swimming;
    u8 pad47F[0x41];
    Matrix part[14];
    u8 pad840[4];
    s32 mirrored;
};
struct Steps { Actor *actor; };

extern "C" {
extern s8 D_007420C0; /* guard of D_007420D0 */
extern Name D_007420D0;
extern const Name D_00711ED0;
extern Random D_00698E48;
f32 func_0036F548(Random *, f32, f32);
/* matching device: the result is not used here; the definition returns a pointer. */
void func_00165494(Handle *, const Name *, s128, s128, s128);
u8 *func_001652F0(Handle *);
/* matching device: the result is declared as a pointer; the definition returns it as s32. */
Entry *func_003507D0(void *);
s32 func_00350988();
s32 func_00350970();
void func_0020C0F8(f32, f32, f32, f32);
/* matching device: the unused output is declared as s32; the definition takes a pointer. */
void func_003482C0(Steps *, s32, s32, const Name *, f32);
void func_00348C5C(Steps *self, s32 mode);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline s128 withY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace Y and retain the upper two lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: read the low word of the rotated lanes as a float. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

static inline Matrix *partOf(Actor *actor, s32 slot) { return &actor->part[slot]; }

void func_00348C5C(Steps *self, s32 mode)
{
    Actor *actor = self->actor;
    s128 position = withY(actor->position, actor->ground);
    const Name *effect = 0;
    if (actor->swimming) {
        /* Function-local static, written out with its guard. */
        if (!D_007420C0) {
            D_007420D0 = D_00711ED0;
            /* matching device: the volatile store keeps the guard value after the copy. */
            *(volatile s8 *)&D_007420C0 = 1;
        }
        effect = &D_007420D0;
    } else {
        Entry *entry = func_003507D0(actor->surface);
        if (entry) {
            /* matching device: keep the part index in s7. */
            register s32 slot asm("s7") = 9;
            Vec sum = add((Vec)actor->part[1].row[0], (Vec)pack(0, 2.0f, 0, 0));
            position = (s128)sum;
            if (actor->mirrored)
                slot = 10;
            bool heavy = func_00350988() == 1 && func_00350970() == 0;
            effect = &entry->step;
            const Name *trail = &entry->trail;
            if (mode == 2) {
                /* Keep both default effect names. */
            } else if (mode == 3) {
                if (heavy) {
                    func_0020C0F8(0.2f, 2.0f, 0.2f, 0);
                    effect = &entry->heavy;
                }
                trail = 0;
            } else if (mode == 0) {
                position = withY(partOf(actor, slot)->row[0], getY(position));
            } else if (mode == 1) {
                effect = 0;
                trail = 0;
                position = withY(partOf(actor, slot)->row[0], getY(position));
            } else {
                effect = &entry->heavy;
                trail = 0;
            }
            if (trail) {
                char first = trail->text[0];
                if (first) {
                    f32 volume = 1.0f;
                    /* matching device: keep the first character live through the volume load
                     * and set the unused output argument in the call delay slot. */
                    asm("" : "+f"(volume) : "r"(first) : "a1");
                    func_003482C0(self, 0, slot, trail, volume);
                }
            }
        }
    }
    if (effect && effect->text[0]) {
        f32 size = func_0036F548(&D_00698E48, 0.8f, 1.1f);
        Handle handle;
        Name name(*effect);
        func_00165494(&handle, &name, position, pack(size, size, size, 0), actor->direction);
        func_001652F0(&handle)[1] = 1;
    }
}
