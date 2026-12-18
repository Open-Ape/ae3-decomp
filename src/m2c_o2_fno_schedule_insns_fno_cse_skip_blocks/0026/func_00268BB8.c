#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

void _ZdlPv(void *);
void func_00269734(void *);
s32 *func_002697C8(void *, void *);
void *func_002697F4(void *);
void *func_00269844(void *);

/* matching device: -O2 -fno-schedule-insns -fno-cse-skip-blocks preserves
 * the separate moves into a0 at the two head tests. */
static inline s32 same_key(void *left, void *right)
{
    s32 equal = 0;
    if (EQ128(M2C_FIELD(left, s128 *, 0), M2C_FIELD(right, s128 *, 0)))
        equal = (EQ128(M2C_FIELD(left, s128 *, 0x10), M2C_FIELD(right, s128 *, 0x10)) != 0);
    return equal;
}

/* The head at 0x10C and the link updates suggest list removal by key. */
s32 func_00268BB8(void *owner, void *target)
{
    s32 head_matches;
    s32 matched;
    s32 result;
    void *cursor;
    void *node;
    void *previous;

    node = M2C_FIELD(owner, void **, 0x10C);
    if (node != NULL) {
        head_matches = same_key(func_00269844(node), target);
        /* matching device: keep the receiver in a0 across the first branch. */
        register void *head asm("a0") = node;
        cursor = head;
        if ((u8)head_matches != 0) {
            asm("" : "+r"(node) : "r"(head));
            M2C_FIELD(owner, void **, 0x10C) = func_002697F4(node);
            /* matching device: prepare a1 before reloading the receiver. */
            register void *empty asm("a1") = NULL;
            asm("" : "+r"(empty));
            func_002697C8(node, empty);
            goto destroy;
        }
        do {
            /* matching device: carry the predecessor in s1 across the lookup. */
            register void *saved asm("s1") = node;
            asm("" : "+r"(saved));
            previous = saved;
            node = func_002697F4(cursor);
            if (node == NULL)
                return 0;
            matched = same_key(func_00269844(node), target);
            cursor = node;
        } while ((u8)matched == 0);
        func_002697C8(previous, func_002697F4(node));
        func_002697C8(node, NULL);
        result = 1;
        if (node != NULL) {
destroy:
            func_00269734(node);
            _ZdlPv(node);
            result = 1;
        }
    } else {
        result = 0;
    }
    return result;
}
