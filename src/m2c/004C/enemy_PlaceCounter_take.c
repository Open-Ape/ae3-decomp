// Counts a record whose 16-byte name equals the filter's name, compared only over the filter's non-zero bytes.
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

typedef struct {
    u8 pad0[0x10];
    v4si name;
    s32 count;
} NameCounter;

/* matching device: pceqb against $zero (the builtin loads zero into a register first) */
static inline v4si ZeroBytes(v4si v)
{
    v4si r;
    __asm__("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

void enemy_PlaceCounter_take(NameCounter *self, v4si *record)
{
    register v4si name asm("$15") = self->name; /* matching device: register pins */
    register v4si value asm("$13");
    register v4si eq asm("$15");
    v4si mask;
    s64 r;

    __asm__ volatile("" : "+r"(name)); /* matching device: barrier keeps the name load first */
    value = *record;
    mask = ZeroBytes(ZeroBytes(name));
    value = (v4si)__builtin_mips5900_pand((v2di)value, (v2di)mask);
    __asm__("pceqw %0,%1,%2" : "=r"(eq) : "r"(value), "r"(name)); /* matching device: pceqw helper */
    __asm__("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    if (r) {
        self->count++;
    }
}
