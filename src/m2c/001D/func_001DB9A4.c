#include "common.h"

typedef struct {
    u8 pad0[0xC];
    u8 *start;
    u8 *end;
    u8 *cur;
    u8 *mark1;
    u8 pad1C[0x20 - 0x1C];
    u8 *mark2;
} Ring_001DB9A4;

typedef struct {
    u32 size;
    u32 a;
    u32 b;
    u32 c;
} Hdr_001DB9A4;

extern void func_004363D8(void *, void *);

u8 *func_001DB9A4(Ring_001DB9A4 *r, u32 n)
{
    u8 *cur = r->cur;
    u8 *end = r->end;
    u8 *next = cur + n;
    Hdr_001DB9A4 *h;

    if (next >= end) {
        if (cur < r->mark1 || cur < r->mark2) {
            return NULL;
        }
        h = (Hdr_001DB9A4 *)cur;
        h->size = end - cur;
        h->a = 0;
        h->b = 0;
        h->c = 0;
        func_004363D8(cur, end - 1);
        cur = r->start;
        next = cur + n;
    }
    if (cur < r->mark1 && next >= r->mark1) {
        return NULL;
    }
    if (cur < r->mark2 && next >= r->mark2) {
        return NULL;
    }
    r->cur = next;
    return cur;
}
