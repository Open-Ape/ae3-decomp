#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the high pair after the low pair. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* Inferred from the matrix calls, hit count and eight-byte entries. */
struct boss_Missile_006A4358;
struct Entry { s32 id, flags; };
struct Hits { Entry *entries; s32 count; u8 active, pad[7]; };
struct Matrix { s128 rows[4]; };
struct Name { s128 first, second; };
struct Vtable { u8 gap[0x2C]; void (*matrix)(Matrix *, boss_Missile_006A4358 *); };
struct boss_Missile_006A4358 { Vtable *vt; u8 pad[0xEC]; s128 pos; u8 gap100[0x290], part[0xE0]; };

extern "C" {
extern const char D_006BC460[], D_006BC9D0[];
void func_0028565C(Hits *, s128, s128, f32, s32, s32);
s32 isPlayer(s32);
void Entity_kill(boss_Missile_006A4358 *);
Name Octaword_fromText(const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
void ExploadeEntity_create(Name *, const char *, s128, s128, boss_Missile_006A4358 *);
void func_0020C0F8(f32, f32, f32, f32);
void func_0010CD14(void *);
void func_0044BE94(Hits *);

/* matching device: -mvu0-use-vf1-vf31 enables the two vertical offsets. */
void boss_Missile_006A4358_interact(boss_Missile_006A4358 *p)
{
    Matrix m;
    Hits hits;
    f32 height = 5.0f;
    p->vt->matrix(&m, p);
    Vec start = (Vec)m.rows[3];
    Vec rise = (Vec)Pack(0.0f, height, 0.0f, 0.0f);
    s128 from = (s128)__builtin_mips5900_vadd(15, start, rise, start);
    p->vt->matrix(&m, p);
    func_0028565C(&hits, from, m.rows[3], height, 0, 4);

    if (hits.active) {
        for (s32 i = 0; i < hits.count; ++i) {
            if (isPlayer(hits.entries[i].id)) {
                Entity_kill(p);
                Name name = Octaword_fromText(D_006BC460);
                Vec base = (Vec)p->pos;
                Vec offset = (Vec)Pack(0.0f, 10.0f, 0.0f, 0.0f);
                s128 pos = (s128)__builtin_mips5900_vsub(15, base, offset, base);
                ExploadeEntity_create(&name, D_006BC9D0, pos, func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), p);
                func_0020C0F8(0.5f, 5.0f, 0.5f, 0.0f);
                func_0010CD14(p->part);
            }
        }
    }
    func_0044BE94(&hits);
}
}
