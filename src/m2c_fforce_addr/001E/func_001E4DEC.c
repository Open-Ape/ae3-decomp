#include "common.h"

/* The two list layouts are inferred from the inline insertions. */
typedef struct { u16 *begin, *end; } Buffer;
typedef struct { void **begin, **end, **limit; } List;

extern const char D_006DB8A0[];
u16 *func_001E1FA4(s32, const char *);
void func_004C9B58(List *, void **, u16 **);
void func_004C9CB4(List *, void **, void **);
void func_004CBD84(void *, void **);
void *_Znwj(unsigned);
s32 func_001F0430(void *, s32);
void *memmove(void *, const void *, unsigned);

/* matching device: -fforce-addr keeps each list address ready for the slow path. */
void func_001E4DEC(u8 *self, Buffer *src)
{
    u16 *copy;
    void *entry;
    s32 length = src->end - src->begin;
    if (length != 0) {
        s32 i;
        u16 *first, *last;
        copy = func_001E1FA4(length * 2 + 2, D_006DB8A0);
        i = 0;
next:
        if (i < (unsigned)(src->end - src->begin)) goto append;
        List *names = (List *)(self + 0x80);
        void **tail = names->end;
        if (tail != names->limit) {
            if (tail)
                *tail = copy;
            names->end = tail + 1;
        } else {
            func_004C9B58(names, tail, &copy);
        }
        void **slot = &entry;
#ifdef VERSION_SCPS_15096
        void *p = _Znwj(0x18);
#else
        void *p = _Znwj(0x14);
#endif
        func_001F0430(p, 1);
        *slot = p;
#ifdef VERSION_SCPS_15096
        List *items = (List *)(self + 0xC4);
#else
        List *items = (List *)(self + 0xD0);
#endif
        tail = items->end;
        if (tail != items->limit) {
            if (tail)
                *tail = p;
            items->end = tail + 1;
        } else {
            func_004C9CB4(items, tail, slot);
        }
        func_004CBD84(self + 0x74, slot);
        first = src->begin;
        last = src->end;
        /* The source erases its whole range, leaving a zero-length move. */
        memmove(first, last, 0);
        s32 len = last - first;
        src->end -= len;
        return;
append:
        {
            /* matching device: apply the byte offset after loading the buffer base. */
            u32 off = i * 2;
            copy[i] = *(u16 *)((u8 *)src->begin + off);
        }
        ++i;
        goto next;
    }
}
