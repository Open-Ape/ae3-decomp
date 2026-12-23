/* matching device: -mvu0-use-vf1-vf31 exposes the VU constant vector. */
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: vf0 holds (0, 0, 0, 1). */
register v4sf unit asm("vf0");

/* Layout inferred from the parallel slot arrays and the 0x30-byte entry stride. */
struct Name { u128 lo, hi; };
struct Entry { char name[0x20]; u8 tail[0x10]; };
struct Slots {
    s32 owner, unk4;
    s32 ids[16];
    void *links[16];
};

struct Cursor { void *data; };
extern "C" {
void *func_00252E1C();
void *func_00252CD8(void *, s32, s32);
void func_0026E704(Cursor *, void *);
void func_0026E7D8(Cursor *);
void func_0026EA64(Cursor *);
s32 func_0026E85C(Cursor *);
Entry *func_0026E880(Cursor *, s32);
}

/* The allocation size and the two name tests suggest a model. */
struct Model { u8 data[0x180]; };

extern "C" {
extern const char D_006EBD60[];
void Octaword_fromText(Name *, const char *);
void func_00275688(Model *, s32, const Name &, u128, u128, Entry *, const Name &);
s32 func_00276780(Model *, Entry *);
}

extern "C" Model *func_0025DC98(Slots *self, s32 index, const Name &key)
{
    /* matching device: form the indexed address with the offset first. */
    s32 *slot = (s32 *)((u32)index * 4 + (u32)self->ids);
    if (*slot != -1) {
        void *mgr = func_00252E1C();
        if (func_00252CD8(mgr, self->owner, *slot)) {
            Name name;
            Cursor cursor;
            Cursor *c = &cursor;
            func_0026E704(c, func_00252CD8(mgr, self->owner, *slot));
            func_0026EA64(c);
            const char *s = func_0026E880(c, 0)->name;
            if (!(s[0] == 's' && s[1] == 'b' && s[5] == '_' &&
                  ((s[6] == 'a' && s[7] == 'p' && s[8] == 'e') ||
                   (s[6] == 'b' && s[7] == 'o' && s[8] == 's')))) {
                func_0026E7D8(c);
                return NULL;
            }

            Model *model = new Model;
            v4sf forward;
            /* matching device: reserve a VU destination. The two masks replace every lane. */
            asm("" : "=j"(forward));
            forward = __builtin_mips5900_vsub(11, unit, unit, forward);
            forward = __builtin_mips5900_vaddbc(4, unit, unit, 8, forward);
            u128 pos = m2c_ee_vec4_bits(0, 0, 0, 1.0f);
            u128 dir = (u128)forward;
            Entry *entry = func_0026E880(c, 0);
            Octaword_fromText(&name, D_006EBD60);
            func_00275688(model, 0, key, pos, dir, entry, name);
            for (s32 i = 1; i < func_0026E85C(c); ++i)
                func_00276780(model, func_0026E880(c, i));
            func_0026E7D8(c);
            return model;
        }
    }
    return NULL;
}
