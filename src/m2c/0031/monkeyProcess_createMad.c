#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *operator_new();
void monkey_MadProcess_construct(void *, s32);

/* Creates the process of a mad monkey, which rages, searches and attacks until its madness is over. */
void *monkeyProcess_createMad(s32 arg0) {
    void *p = operator_new(0x20);
    monkey_MadProcess_construct(p, arg0);
    return p;
}
