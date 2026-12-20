#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the position subtraction. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
struct Result { s16 first, second; };
struct Name { s128 lo, hi; };
/* The link, distance test and subtraction suggest a list of damageable nodes. */
struct Node {
    u8 pad[0x40];
    u16 effect[0x18];
    Vec position;
    u8 gap[0x48];
    s32 object;
    u8 padCC[0x14];
    Node *next;
    s32 health;
    u32 flags;
};
struct Request { u8 pad[0x10]; Vec position; f32 damage; };

extern "C" {
extern Node *D_00693C84;
extern f32 D_006FB848;
extern const char D_006FB810[], D_006FB818[], D_006FB830[];
f32 func_004748AC(s128, s128);
void func_0035AB88(Name *, const char *);
Result *func_00165578(Result *, s128 *, Words);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void func_0054BC90(s32, void *);
void ***func_00281870();
s32 func_0028197C(void ***, const s128 *);
void func_002801EC(void *, s32);
void func_00165220(u16 *);

s32 func_0054B3A8(s32 self, s32, s32, Request *req)
{
    struct { Result effect; Name name; } work;
    Node *nearest = 0;
    Node *p = D_00693C84;
    if (p) {
        f32 best = D_006FB848;
        do {
            Vec d = __builtin_mips5900_vsub(15, p->position, req->position, p->position);
            f32 distance = __builtin_sqrtf(func_004748AC((s128)d, (s128)d));
            if (distance < best) {
                nearest = p;
                best = distance;
            }
            p = p->next;
        } while (p);
    }
    if (!nearest)
        return 0;
    nearest->health -= (s32)req->damage;
    if (nearest->health < 0) {
        nearest->flags |= 0x8000;
        Name *key = &work.name;
        func_0035AB88(key, D_006FB818);
        func_00165578(&work.effect, &key->lo, (Words)nearest->position);
        Vec position = nearest->position;
        func_0035AB88(key, D_006FB830);
        func_0036252C(key, (s128)position, 64, 64, 0, 0, 0, 1.0f);
        func_0054BC90(self, nearest);
        if (nearest->object) {
            void ***group = func_00281870();
            func_0035AB88(key, D_006FB810);
            func_002801EC((void *)func_0028197C(group, &key->lo), nearest->object);
        }
        func_00165220(nearest->effect);
        delete nearest;
    }
    return 1;
}
}
