#include "common.h"

typedef struct { u16 *begin, *end; } Buffer;

extern const char D_006DB8B0[];
u32 func_001E1FA4(s32, const char *);
void func_004CBD2C(void *, u16 **);
void func_004CBD84(void *, void **);
void *_Znwj(unsigned);
s32 func_001F0430(void *, s32);
void *memmove(void *, const void *, unsigned);

void func_001E4F50(u8 *self, Buffer *src)
{
    u16 *copy;
    void *entry;
    s32 length = src->end - src->begin;
    if (length != 0) {
        s32 i;
        u16 *first, *last;
        copy = (u16 *)func_001E1FA4(length * 2 + 2, D_006DB8B0);
        i = 0;
next:
        if (i < (unsigned)(src->end - src->begin)) goto append;
        func_004CBD2C(self + 0x90, &copy);
        void **slot = &entry;
#ifdef VERSION_SCPS_15096
        void *p = _Znwj(0x18);
#else
        void *p = _Znwj(0x14);
#endif
        func_001F0430(p, 9);
        *slot = p;
#ifdef VERSION_SCPS_15096
        func_004CBD84(self + 0xC4, slot);
#else
        func_004CBD84(self + 0xD0, slot);
#endif
        func_004CBD84(self + 0x74, slot);
        first = src->begin;
        last = src->end;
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
