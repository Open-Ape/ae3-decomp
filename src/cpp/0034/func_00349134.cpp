#include "common.h"
/* matching device: this folder has no VU0 registers to allocate; the draws of the Japanese version name theirs. */
#define RANDOM_RANGE_REGISTER "vf1"
#include "random_range.h"

/* Layouts inferred from the accesses below. */
namespace {

struct Handle {
    s16 id, generation;
    Handle() { id = -1; generation = -1; }
};
struct Effect { u16 id, state; };
struct Clock { s32 duration; };
struct Actor;
struct Voice { Actor *actor; };

}

extern "C" {
extern f32 D_00649918;
extern const char D_00711FC0[], D_00711FD8[], D_00711FE8[], D_00711E50[];
extern const char D_00712000[], D_00712018[], D_00712030[], D_00712048[];
void func_003482C0(Voice *, Handle *, s32, const char *, f32);
Effect *func_001652F0(Handle *);
Clock *func_0016533C(Handle *);
void func_00349B2C(Voice *, const char *);
void func_003497A8(Voice *, s32);
void func_00349EC8(Voice *, s32, f32);
void func_0020C0F8(f32, f32, f32, f32);
s32 func_00350988();
s32 func_00343800(Actor *);

/* The voice line for kind 3. The later versions have one more line before it in the table: in the Japanese version the
   kinds 1 and 2 share theirs. */
#ifdef VERSION_SCPS_15096
enum { KIND_3_LINE = 30 };
#else
enum { KIND_3_LINE = 31 };
#endif

void func_00349134(Voice *self, s32 kind, f32 scale)
{
    s32 keep = 1;
    s32 slot = 5;
    f32 size = 1.0f;
    const char *effect = D_00711FC0;
    const char *sound;
    s32 line;
#ifdef VERSION_SCPS_15096
    if (kind == 1) {
        effect = D_00711FD8;
        sound = D_00711FE8;
    common:
        line = 29;
    } else if (kind == 2) {
        keep = 0;
        effect = D_00711E50;
        sound = D_00711FE8;
        /* matching device: the line is set in one place, which decides its register. */
        goto common;
    }
#else
    if (kind == 1) {
        effect = D_00711FD8;
        sound = D_00711FE8;
        line = 29;
    } else if (kind == 2) {
        keep = 0;
        effect = D_00711E50;
        sound = D_00711FE8;
        line = 30;
    }
#endif
    else if (kind == 3) {
        effect = D_00712000;
        sound = D_00712018;
        line = KIND_3_LINE;
    } else {
        slot = 3;
        size = randomRange(1.3f, 1.5f) * scale;
        if (scale >= 1.0f) {
            sound = D_00712048;
            line = func_00350988() ? 24 : 25;
        } else {
            sound = D_00712030;
            line = func_00343800(self->actor) ? 23 : 24;
        }
    }
    Handle handle;
    func_003482C0(self, &handle, slot, effect, size);
    if (!func_001652F0(&handle)->state)
        func_001652F0(&handle)->state = 2;
    if (!keep)
        func_0016533C(&handle)->duration = 0;
    func_00349B2C(self, sound);
    if (D_00649918 > 0.0f)
        func_003497A8(self, line);
    func_00349EC8(self, 1, scale);
    func_0020C0F8(scale * 0.35f, 2.0f, scale * 0.3f, 0.0f);
}
}
