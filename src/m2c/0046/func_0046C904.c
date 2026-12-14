// Appends the value of a record whose 16-byte name equals the global filter name (compared only over the filter's
// non-zero bytes) to a fixed list of 16-byte values.
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

typedef struct {
    v4si name;
    v4si pad;
    v4si value;
} Record;

typedef struct {
    u8 pad0[0x10];
    v4si values[4];
    s32 count;
} ValueCollector;

extern v4si D_006BE310;

/* matching device: pceqb against $zero (the builtin loads zero into a register first) */
static inline v4si ZeroBytes(v4si v)
{
    v4si r;
    __asm__("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

void func_0046C904(ValueCollector *self, Record *record)
{
    register v4si value asm("$13") = record->name; /* matching device: register pins */
    register v4si name asm("$15") = D_006BE310;
    v4si mask;
    register v4si eq asm("$15");
    s64 r;

    mask = ZeroBytes(ZeroBytes(name));
    value = (v4si)__builtin_mips5900_pand((v2di)value, (v2di)mask);
    __asm__("pceqw %0,%1,%2" : "=r"(eq) : "r"(value), "r"(name)); /* matching device: pceqw helper */
    __asm__("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    if (r) {
        self->values[self->count] = record->value;
        self->count++;
    }
}


