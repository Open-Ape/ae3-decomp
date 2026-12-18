#include "common.h"
#include "m2c_macros.h"

/* matching device: max-pending-list-length=7 keeps the history copies in order. */
void func_0023D7F0(void *);
s32 func_0023CE90(void *);

/* The two passes call consecutive virtual slots on the same linked list. */
typedef struct Node Node;
struct Node {
    void (**vt)(Node *);
    u32 unknown;
    Node *next;
};

void func_0023CF94(void *self)
{
    void *nodes = self + 0xC0;
    void *src, *dst;
    void *initialSrc, *initialDst;
    Node *first, *second;

    if (M2C_FIELD(self, u8 *, 0xCC)) {
        func_0023CE90(self);
        first = M2C_FIELD(self, Node **, 0x140);
        while (first) {
            first->vt[2](first);
            first = first->next;
        }
        second = M2C_FIELD(self, Node **, 0x140);
        while (second) {
            second->vt[3](second);
            second = second->next;
        }
        dst = M2C_FIELD(self, void **, 0xD8);
        src = (void *)func_0023CE90(self);
        s32 remaining = M2C_FIELD(self, s32 *, 0xC4);
        if (remaining > 0) {
            do {
                --remaining;
                M2C_FIELD(dst, s128 *, 0) = M2C_FIELD(src, const s128 *, 0);
                M2C_FIELD(dst, s128 *, 0x10) = M2C_FIELD(src, const s128 *, 0x10);
                M2C_FIELD(dst, s128 *, 0x20) = M2C_FIELD(src, const s128 *, 0x20);
                M2C_FIELD(dst, s128 *, 0x30) = M2C_FIELD(src, const s128 *, 0x30);
                src += 0x40;
                dst += 0x40;
            } while (remaining != 0);
        }
        M2C_FIELD(self, s128 *, 0xE0) = M2C_FIELD(self, s128 *, 0x80);
        M2C_FIELD(self, s128 *, 0xF0) = M2C_FIELD(self, s128 *, 0x90);
        M2C_FIELD(self, s128 *, 0x100) = M2C_FIELD(self, s128 *, 0xA0);
        M2C_FIELD(self, s128 *, 0x110) = M2C_FIELD(self, s128 *, 0xB0);
    } else {
        func_0023D7F0(nodes);
        initialSrc = (void *)func_0023CE90(self);
        /* matching device: read the count and destination after obtaining the source. */
        __asm__("" : "+r"(initialSrc) : : "memory");
        /* matching device: keep the copy count in t6 on the allocation path. */
        register s32 count asm("t6") = M2C_FIELD(self, s32 *, 0xC4);
        initialDst = M2C_FIELD(self, void **, 0xD8);
        if (count > 0) {
            do {
                --count;
                M2C_FIELD(initialDst, s128 *, 0) = M2C_FIELD(initialSrc, const s128 *, 0);
                M2C_FIELD(initialDst, s128 *, 0x10) = M2C_FIELD(initialSrc, const s128 *, 0x10);
                M2C_FIELD(initialDst, s128 *, 0x20) = M2C_FIELD(initialSrc, const s128 *, 0x20);
                M2C_FIELD(initialDst, s128 *, 0x30) = M2C_FIELD(initialSrc, const s128 *, 0x30);
                initialSrc += 0x40;
                initialDst += 0x40;
            } while (count != 0);
        }

        s32 flag = 1;
        /* matching device: retain the four rows across the history flag store. */
        register s128 q0 asm("t6") = M2C_FIELD(self, s128 *, 0x80);
        register s128 q1 asm("t5") = M2C_FIELD(self, s128 *, 0x90);
        register s128 q2 asm("t4") = M2C_FIELD(self, s128 *, 0xA0);
        register s128 q3 asm("t3") = M2C_FIELD(self, s128 *, 0xB0);
        /* matching device: load the last row before setting the flag. */
        asm("" : "+r"(q3));
        M2C_FIELD(self, _Bool *, 0xCC) = flag;
        M2C_FIELD(self, s128 *, 0xE0) = q0;
        M2C_FIELD(self, s128 *, 0xF0) = q1;
        M2C_FIELD(self, s128 *, 0x100) = q2;
        M2C_FIELD(self, s128 *, 0x110) = q3;
    }
}
