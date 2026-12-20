/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the instruction schedule. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
/* The link order and handle offset follow the sentinel walk. */
typedef struct Node Node;
struct Node { Node *next, *prev; s32 handle; };
typedef struct { Node *end; } List;
extern f32 D_006E3F00;
s128 func_0021B468(s32);

/* matching device: extract the squared length and issue the EE square root. */
static inline f32 Length(v4sf d)
{
    f32 x;
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return __builtin_sqrtf(x);
}

s32 func_004E3DEC(List *list, s128 point)
{
    /* matching device: delay the saved point copy until the cursor is ready. */
    register s128 input asm("a1") = point;
    /* matching device: preserve the zero result on the empty path. */
    s32 result = 0;
    asm("" : "+r"(result));
    Node *end = list->end;
    /* matching device: retain the first node for the empty check. */
    register Node *first asm("t7") = end->next;
    Node *cursor = first;
    if (first != end) {
        /* matching device: materialize the initial cursor. */
        asm("" : : "m"(cursor));
        Node *node = first;
        /* matching device: save the handle before the list pointer. */
        register s32 handle asm("s1") = result;
        List *base = list;
        asm("" : "+r"(base) : "r"(handle));
        f32 best = D_006E3F00;
        /* matching device: defer the point copy until the cursor is ready. */
        asm("" : "+r"(input) : "r"(node));
        point = input;
        do {
            v4sf p = (v4sf)func_0021B468(node->handle);
            v4sf d = __builtin_mips5900_vsub(15, (v4sf)point, p, p);
            f32 value = Length(d);
            if (value < best) {
                best = value;
                handle = cursor->handle;
            }
            Node *next = cursor->next;
            cursor = next;
            node = next;
        } while (cursor != base->end);
        result = handle;
    }
    return result;
}
