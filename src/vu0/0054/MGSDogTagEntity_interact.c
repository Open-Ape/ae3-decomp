#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Name;

void Entity_kill(void *);
s32 *func_002716BC(void);
void func_002C3330(s128, s32);
v4si func_002EA5F4(void);
Name Octaword_fromText(const char *);
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32);
s32 func_003713F8(void *, const Name *);
void func_00371424(s32 *, const Name *, s32);
f32 func_004748AC(Vec, Vec);
int sprintf(char *, const char *, ...);
extern const char D_006FA128[];
extern const char D_006FA138[];

static inline s128 Subtract(s128 a, s128 b)
{
    Vec x = (Vec)a;
    Vec y = (Vec)b;

    return (s128)__builtin_mips5900_vsub(15, x, y, x);
}

void MGSDogTagEntity_interact(void *self)
{
    struct {
        char text[0x20];
        Name name;
    } tmp;
    s128 *position = &M2C_FIELD(self, s128 *, 0x60);
    Vec reference;
    s128 delta;
    s32 *table;

    if (M2C_FIELD(self, s32 *, 0xB8) & 2) {
        reference = (Vec)(s128)func_002EA5F4();
        __asm__("" : "+j"(reference) : : "memory"); /* matching device: transfer the vector before the load. */
        delta = Subtract(M2C_FIELD(self, s128 *, 0x30), (s128)reference);
        if (func_004748AC((Vec)delta, (Vec)delta) < 25.0f) {
            sprintf(tmp.text, D_006FA128, M2C_FIELD(self, s32 *, 0xB4));
            table = func_002716BC();
            tmp.name = Octaword_fromText(tmp.text);
            func_003713F8(table, &tmp.name);
            table = func_002716BC();
            tmp.name = Octaword_fromText(tmp.text);
            func_00371424(table, &tmp.name, 1);
            tmp.name = Octaword_fromText(D_006FA138);
            func_0036252C(&tmp.name, *position, 0x40, 0x40, 0, 0, 0, 1.0f);
            func_002C3330(M2C_FIELD(self, s128 *, 0x60), 9);
            Entity_kill(self);
        }
    }
}
