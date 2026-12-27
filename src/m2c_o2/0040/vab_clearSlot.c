#include "common.h"

/* Sg2 (-O2 -G0): release slot `id` of the 44-byte slot table D_0074F840 (32 entries) if it is in use
   (vab_isOpen). Returns 0, or -1 if the slot is not valid / not in use.
   The two sub-records are cleared through restrict pointers: their stores get their own alias sets, so the
   scheduler treats every store as independent (that is what gives retail's store order with the t6/t5 bases). */

typedef struct {
    s32 vol;        /* 0x10: 0x7F after load */
    void *hdr;      /* 0x14: sound header */
    s32 n;          /* 0x18 */
    void *p;        /* 0x1C */
} Sg2SlotX;

typedef struct {
    s32 n;          /* 0x20 */
    void *p;        /* 0x24 */
    void *q;        /* 0x28 */
} Sg2SlotY;

typedef struct {
    s32 state;      /* 0x00 */
    void *hdr;      /* 0x04 */
    s32 x8;         /* 0x08 */
    s32 xC;         /* 0x0C */
    Sg2SlotX x;     /* 0x10 */
    Sg2SlotY y;     /* 0x20 */
} Sg2Slot;          /* 0x2C */

extern Sg2Slot D_0074F840[];
extern s32 vab_isOpen(s32 id);

/* Frees the slot of a sound bank without stopping sounds that use it; returns -1 if the bank is not open. */
s32 vab_clearSlot(s32 id)
{
    Sg2Slot *s;
    Sg2SlotX *__restrict x;
    Sg2SlotY *__restrict y;

    if (!vab_isOpen(id)) {
        return -1;
    }
    s = &D_0074F840[id];
    x = &s->x;
    y = &s->y;
    s->state = 0;
    s->hdr = 0;
    s->x8 = 0;
    s->xC = 0;
    x->vol = 0;
    x->hdr = 0;
    x->n = 0;
    x->p = 0;
    y->n = 0;
    y->p = 0;
    y->q = 0;
    return 0;
}
