#include "common.h"

/* The caller allocates 0xE0 bytes and supplies eight quadwords to copy. */
typedef struct {
    void *vt;
    _Bool flag4, flag5;
    u8 pad06[2];
    s32 field08, field0C, field10;
    u8 pad14[12];
    s128 data[8];
    s32 fieldA0, fieldA4, fieldA8;
    void *list;
    s32 count;
    u8 padB4[4];
    _Bool flagB8;
    u8 padB9[3];
    s32 fieldBC;
    s128 fieldC0, fieldD0;
} State;
typedef struct { s128 first, second; } VecPair;

extern u8 D_00692611;
extern u8 D_006B0300[];
void func_0053A9D8(void **, void *);
void func_0053AA18(void **);
void func_002A1B24(VecPair);

void func_0053A8F0(State *self, const s128 *data)
{
    struct { s128 scratch; VecPair pair; } tmp;
    void **list;

    self->flag4 = 0;
    list = &self->list;
    self->flag5 = 0;
    self->data[0] = data[0];
    self->field0C = 0;
    self->field10 = 0;
    self->vt = D_006B0300;
    self->data[1] = data[1];
    self->data[2] = data[2];
    self->data[3] = data[3];
    self->data[4] = data[4];
    self->data[5] = data[5];
    self->data[6] = data[6];
    self->data[7] = data[7];

    func_0053A9D8(list, &tmp.scratch);
    self->count = 0;
    func_0053AA18(list);
    self->flagB8 = 0;
    self->fieldC0 = 0;
    self->fieldD0 = 0;
    self->fieldBC = 0;

    /* matching device: separate the member clears from the global reset. */
    __asm__("" : "+r"(self) : : "memory");
    D_00692611 = 0;
    /* matching device: start a fresh quadword zero after the global store. */
    __asm__("" : "+r"(self) : : "memory");
    tmp.pair.first = 0;
    /* matching device: keep the member clear between the two stack stores. */
    __asm__("" : "+r"(self) : "m"(tmp.pair.first));
    *(volatile s32 *)&self->field08 = 0;
    *(volatile s128 *)&tmp.pair.second = 0;
    func_002A1B24(tmp.pair);
    self->fieldA4 = 0;
    self->fieldA0 = 12;
    self->fieldA8 = 0;
}
