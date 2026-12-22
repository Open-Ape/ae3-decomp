#include "common.h"

typedef int Words __attribute__((vector_size(16)));

/* matching device: reduce the four equality masks to one scalar flag. */
static inline s32 Eq128(const s128 &a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 equal;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(equal) : "r"(mask));
    return equal;
}

struct Name;
extern "C" Name func_0035AB88(const char *);

/* A 32-byte name string. */
struct Name {
    s128 half[2];
    Name() { half[0] = 0; half[1] = 0; }
    const char *text() const { return (const char *)half; }
};

static inline bool operator==(const Name &a, const Name &b)
{
    return Eq128(a.half[0], b.half[0]) && Eq128(a.half[1], b.half[1]);
}

static inline bool operator!=(const Name &a, const Name &b) { return !(a == b); }

/* An empty name for the animation test, cleared while the test runs. */
struct EmptyName {
    mutable Words half[2];
    EmptyName() {}
};

/* matching device: the memory operands and the empty barrier fix the order of the two
 * stores of the empty name and of the cleared flag inside the first half of the test. */
static inline bool IsNamed(const Name &name, const EmptyName &none)
{
    Words zero = (Words)(s128)0;
    Words mask = __builtin_mips5900_pceqw((Words)name.half[0], (Words)(s128)0);
    s32 first;
    asm("ppach %0,$0,%1" : "=r"(first) : "r"(mask), "m"(none.half[0]));
    none.half[0] = zero;
    asm("nor %0,$0,%0" : "+r"(first) : "m"(none.half[0]), "m"(none.half[1]));
    none.half[1] = zero;
    asm("sltiu %0,%0,1" : "+r"(first) : "m"(none.half[1]));
    asm volatile("");
    bool same = false;
    if (first) {
        same = Eq128(name.half[1], 0);
        /* matching device: empty; keeps the zero live so the flag takes the lower register. */
        asm("" : : "r"(zero));
    }
    return !same;
}

struct Player;
struct Body;
struct Owner { u8 gap0[0xFC]; Body *body; };

/* Field names are inferred from the labels in the debug text. */
struct Actor {
    u8 gap0[0x80];
    Name name;
    u8 gapA0[0x40];
    Name state;
    u8 gap100[0x20];
    Name request, animation;
    f32 speed;
    u8 gap164[0x2BC];
    Name mode;
    u8 gap440[0x30];
    Name slot0, slot1, slot2, slot3;
    u8 gap4F0[0x104];
    u8 count;
    u8 gap5F5[0x4F];
    Player *player;
    u8 gap648[4];
    Owner *owner;
    u8 gap650[0x10];
    s128 textPosition;
};

extern "C" {
extern const char D_0071B198[], D_0071B1C0[], D_0071B1E8[], D_0071B590[], D_0071B5A0[], D_0071B5B0[];
extern const char D_0071B5C8[], D_0071B5D8[], D_0071B5E8[], D_0071B5F8[], D_0071B608[], D_0071B618[];
extern const char D_0071B6C0[], D_0071B708[], D_0071B758[], D_0071B778[], D_0071B800[];
f32 func_0023CAC8(Body *, s32);
f32 func_0023CAE8(Body *, s32);
Name func_00378578(Player *, s32);
void func_00378640(Player *);
void func_0037A598(s128, const char *, ...);
s32 func_0037A7AC();

/* Prints the state of an actor as debug text. */
void func_00602740(Actor *p)
{
    func_00378640(p->player);
    if (!func_0037A7AC())
        return;
    if (!p->owner) {
        const char *state = p->state.text();
        if (p->state == func_0035AB88(D_0071B1E8))
            func_0037A598(p->textPosition, D_0071B6C0, p->name.text(), p->slot0.text(), p->slot1.text(), p->slot2.text(), p->slot3.text());
        else
            func_0037A598(p->textPosition, D_0071B800, p->name.text(), state);
    }
    if (p->owner) {
        Body *body = p->owner->body;
        const char *animation = p->animation.text();
        if (IsNamed(p->animation, EmptyName())) if (body) {
            const char *state = p->state.text();
            if (p->state == func_0035AB88(D_0071B198)) {
                Name n0 = func_00378578(p->player, 0);
                Name n1 = func_00378578(p->player, 1);
                Name n2 = func_00378578(p->player, 2);
                Name n3 = func_00378578(p->player, 3);
                Name n4 = func_00378578(p->player, 4);
                Name n5 = func_00378578(p->player, 5);
                func_0037A598(p->textPosition, D_0071B708, n5.text(), n4.text(), n3.text(), n2.text(), n1.text(),
                              n0.text());
            } else if (p->state == func_0035AB88(D_0071B1C0)) {
                s32 count = p->count;
                func_0037A598(p->textPosition, D_0071B758, p->name.text(), count);
            } else {
                const char *name = p->name.text();
                const char *request = p->request.text();
                const char *mode = p->mode.text();
                double start = func_0023CAC8(body, 0);
                double end = func_0023CAE8(body, 0);
                /* The branches only selected a label that is no longer printed. */
                if (p->mode == Name()) {
                } else if (p->mode == func_0035AB88(D_0071B5A0)) {
#ifndef VERSION_SCPS_15096
                } else if (p->mode == func_0035AB88(D_0071B5B0)) {
#endif
                } else if (p->mode == func_0035AB88(D_0071B5C8)) {
                } else if (p->mode == func_0035AB88(D_0071B5D8)) {
                } else if (p->mode == func_0035AB88(D_0071B5E8)) {
                } else if (p->mode == func_0035AB88(D_0071B5F8)) {
                } else if (p->mode == func_0035AB88(D_0071B590)) {
                } else if (p->mode == func_0035AB88(D_0071B608)) {
                } else if (p->mode == func_0035AB88(D_0071B618)) {
                }
                func_0037A598(p->textPosition, D_0071B778, name, state, request, animation,
                              start, end, (double)p->speed, mode);
            }
        }
    }
}
}
