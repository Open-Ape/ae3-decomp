/* matching device: -fno-schedule-insns preserves the instruction order. */
// Calls the owner's slot-3 handler when the record is idle and its 16-byte name equals D_006D09F0 over the
// filter's non-zero bytes (same compare as enemy_PlaceCounter_take).
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

extern v4si D_006D09F0;

typedef struct {
    v4si name;
    u8 pad10[0x40];
    s32 busy;
} Record;

typedef struct Owner {
    void (**vtbl)(struct Owner *);
} Owner;

/* matching device: pceqb against $zero (the builtin loads zero into a register first) */
static inline v4si ZeroBytes(v4si v)
{
    v4si r;
    __asm__("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

void enemy_EnemyPlaceVisitor_visit(Owner *self, Record *record)
{
    /* matching device: read the busy flag after saving the return address. */
    __asm__("" : "+r"(record));
    if (record->busy == 0) {
        register v4si value asm("$13"); /* matching device: register pins */
        register v4si name asm("$15");
        register v4si eq asm("$15");
        v4si mask;
        s64 r;

        name = D_006D09F0;
        value = record->name;
        mask = ZeroBytes(ZeroBytes(name));
        value = (v4si)__builtin_mips5900_pand((v2di)value, (v2di)mask);
        __asm__("pceqw %0,%1,%2" : "=r"(eq) : "r"(value), "r"(name)); /* matching device: pceqw helper */
        __asm__("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
        if (r) {
            self->vtbl[3](self);
        }
    }
}
