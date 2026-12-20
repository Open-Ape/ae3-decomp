#include "common.h"

/* Layout inferred from the slot and owner strides and the indexed position. */
struct Name { s128 a, b; };
/* matching device: the name handed to 00165578 has its own type, so its two stores do not
   order against the position load, while the stores of the spare copy do. */
struct Text { u64 w[4]; } __attribute__((aligned(16)));
struct Result { s16 first, second; };
struct Slot { void *ptr; s32 id; };
struct Child { u8 pad[0x4C]; u32 state; bool valid() const { return state < 2; } };
struct Path { s128 position[20]; u8 pad[4]; s32 current; };
struct Scene {
    u8 pad[0x60];
    Path path;
    Name *owners;
    s32 count;
    Slot *slots;
    f32 delay;
};

extern "C" {
extern f32 D_00635488;
extern const Name D_006F95D0;
s32 func_0020B470(void *);
Child *func_0020B468(void *);
void *func_0020B3F4(void *, void *);
s32 func_002EB150();
Result *func_00165578(Result *, Text *, s128);
s128 func_0044BD3C(f32, f32, f32, f32);
void *func_00315A0C(const void *, s128, s128, s32, s32, s32, s32);

void func_00544660(Scene *self)
{
    s32 active = 0;
    for (s32 i = 0; i < self->count; ++i) {
        if (func_0020B470(&self->slots[i])) {
            if (func_0020B468(&self->slots[i])->valid())
                ++active;
            else
                func_0020B3F4(&self->slots[i], 0);
        }
    }
    if (func_002EB150() == 2 && active < self->count) {
        if (self->delay <= 0.0f) {
            for (s32 i = 0; i < self->count; ++i) {
                if (!func_0020B470(&self->slots[i])) {
                    Result result;
                    Text effect;
                    Name key;
                    Path *path = &self->path;
                    s128 pos = path->position[path->current];
                    Name *owner = &self->owners[i];
                    key = D_006F95D0;
                    effect = *(const Text *)&D_006F95D0;
                    func_00165578(&result, &effect, pos);
                    s128 dir = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
                    void *obj = func_00315A0C(owner, pos, dir, 0, 0, 0, 0);
                    func_0020B3F4(&self->slots[i], obj);
                    break;
                }
            }
            self->delay = 1.0f;
        } else {
            self->delay -= D_00635488;
        }
    }
}
}
