#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for the query endpoints; -fno-exceptions because the results have a
   destructor and retail has no unwind path. */
typedef float Vec __attribute__((vector_size(16)));

/* The result stride, virtual slot and parameter fields follow the query callbacks. */
struct Params { s128 direction, position; f32 amount; s128 extra; s64 serial; };
struct Target;
struct VTable {
    u8 pad[0x18];
    s32 (*notify)(Target *, void *, s32, const Params *) throw();
};
struct Target { VTable *vt; u8 pad[0x2C]; s128 position; };
struct Hit { Target *target; s32 id; };
struct Results;
extern "C" void func_0044BE94(Results *) throw();
struct Results {
    Hit *items;
    s32 count;
    u8 valid;
    /* The destructor runs on the early return and at the end of the scope; retail shows both calls merged. */
    ~Results() { func_0044BE94(this); }
};

extern "C" {
extern s64 D_006A2F28;
void func_0028565C(Results *, s128, s128, f32, void *, s32) throw();
extern const char D_006C12B8[];
Params *func_00105998(Params *, const char *, s128, s128, s64) throw();
void func_0010CD14(void *) throw();
void func_0010D080(void *, s128) throw();
void func_0010D0BC(void *, s128) throw();
void func_0010D098(void *, f32) throw();

struct boss_Beam {
    u8 pad[0x7B];
    u8 enabled;
    f32 timer;
    u8 gap[0x70];
    Vec pos, dir;
    u8 gap110[0x14];
    f32 distance, radius;
    u8 gap12C[8];
    void *owner;
    s64 serial;
    u8 gap140[0x380];
    u8 effect[4];
    bool ready() const { return enabled && timer <= 0.0f; }
};

static inline s128 End(Vec start, Vec dir, f32 distance)
{
    Vec delta = __builtin_mips5900_vmulf(15, dir, distance, dir);
    Vec end = __builtin_mips5900_vadd(15, start, delta, start);
    return (s128)end;
}

/* matching device: inline the counter update between the query and cleanup. */
static inline s64 NextSerial() { return D_006A2F28++; }

void boss_Beam_interact(boss_Beam *p)
{
    if (p->ready()) {
        Results hits;
        f32 radius = p->radius;
        func_0028565C(&hits, (s128)p->pos, End(p->pos, p->dir, p->distance), radius, p->owner, 4);
        for (int i = 0; i < hits.count; ++i) {
            Target *target = hits.items[i].target;
            s32 id = hits.items[i].id;
            Params params;
            func_00105998(&params, D_006C12B8, (s128)p->dir, (s128)p->pos, p->serial);
            s32 result = target->vt->notify(target, p, id, &params) ^ 1;
            /* matching device: keep the exclusive-or test separate from the branch. */
            asm("" : "+r"(result));
            if (!result) {
                p->timer = 0.5f;
                func_0010CD14(p->effect);
                func_0010D080(p->effect, hits.items[i].target->position);
                func_0010D0BC(p->effect, (s128)p->dir);
                func_0010D098(p->effect, 1.0f);
                p->serial = NextSerial();
                return;
            }
        }
    }
}
}
