#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

s32 *func_002716BC(void);
void func_002767F4(void *);
s32 func_00276B68(void *, void *, s32, s32, f32);
f32 func_002773D4(void *, s32, s32);
void func_002C3330(s128, s32);
v4si func_002EA5F4(void);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
s32 func_0036252C(void *, s128, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32);
s32 func_003713F8(void *, const Name *);
void func_00371424(s32 *, s32, s32);
f32 func_004748AC(v4sf, v4sf);
void func_005470B4(void *, void *, s32);
extern M2C_UNK D_006FA2F0;
extern M2C_UNK D_006FA650;
extern M2C_UNK D_006FA660;

void MGSHostageEntity_interact(void *self) {
    Name key;
    f32 volume;
    v4sf delta;
    void *actor;
    void *table;
    s32 mask;
    s32 *dest;

    _Bool flag = M2C_FIELD(self, s32 *, 0x118) & 1;

    if (!(flag & 0xFF)) {
        v4sf origin = (v4sf)func_002EA5F4();
        /* matching device: transfer the origin before loading the local vector. */
        __asm__("" : "+j"(origin) : : "memory");
        v4sf position = M2C_FIELD(self, v4sf *, 0x30);
        delta = __builtin_mips5900_vsub(15, position, origin, position);
        if (func_004748AC(delta, delta) < 225.0f) {
            actor = M2C_FIELD(self, void **, 0x114);
            M2C_FIELD(self, s32 *, 0x118) |= 1;
            if (func_00276B68(actor, self + 0xB0, 0, 0, 0.0f) != 0) {
                func_002767F4(actor);
            }

            volume = 1.0f;
            func_002773D4(actor, 0, 0);
            func_005470B4(self + 0x60, M2C_FIELD(self, void **, 0x114), 0);
            table = func_002716BC();
            key = Octaword_fromText((const char *)&D_006FA2F0);
            mask = func_003713F8(table, &key) | (1U << M2C_FIELD(self, s32 *, 0x11C));
            func_002C3330(M2C_FIELD(self, s128 *, 0xF0), 8);
            dest = func_002716BC();
            key = Octaword_fromText((const char *)&D_006FA2F0);
            func_00371424(dest, (s32)&key, mask);
            key = Octaword_fromText((const char *)&D_006FA650);
            func_0036252C(&key, M2C_FIELD(self, s128 *, 0xF0), 0x40, 0x40, 0, 0, 0, volume);
            key = Octaword_fromText((const char *)&D_006FA660);
            func_0036252C(&key, M2C_FIELD(self, s128 *, 0xF0), 0x40, 0x40, 0, 0, 0, volume);
        }
    }
}
