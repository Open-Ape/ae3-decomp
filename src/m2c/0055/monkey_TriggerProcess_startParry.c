#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

#ifdef VERSION_SCPS_15096
typedef struct Step Step;
typedef struct {
    void *slots[4];
    s32 (*run)(Step *self, s32 arg1, s32 arg2);
} StepTable;
struct Step {
    const StepTable *table;
};
typedef struct {
    u8 unk0[8];
    Step *child;
} Owner;

/* The Japanese version passes the call on to the object it holds; without one it returns its third argument. */
s32 monkey_TriggerProcess_startParry(Owner *self, s32 arg1, s32 arg2) {
    if (self->child)
        return self->child->table->run(self->child, arg1, arg2);
    return arg2;
}
#else
/* Always returns 0 when an attack asks for a parry; the Japanese version asks the inner process instead. */
s32 monkey_TriggerProcess_startParry(void) {
    return 0;
}
#endif
