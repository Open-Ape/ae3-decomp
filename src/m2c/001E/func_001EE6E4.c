#include "common.h"

typedef struct { u128 a, b; } Payload;
typedef void **Receiver;
typedef struct { Payload payload; Receiver *cursor; } Visit;
typedef struct { Receiver *begin, *end; } List;

extern List D_0063F980;
void func_001EE2D0(void **, void *);

s32 func_001EE6E4(const Payload *src)
{
    Visit visit;
    s32 count = 0;
    Payload *copy = &visit.payload;
    /* matching device: keep the first half of the copy after the frame setup. */
    asm("" : "+r"(src) : : "memory");
    Receiver *it;
    Receiver *start = D_0063F980.begin;
    visit.payload = *src;
    visit.cursor = start;
    /* matching device: save the cursor before copying it for the loop test. */
    asm("" : "+r"(start));
    it = start;
    if (it != D_0063F980.end) {
        do {
            func_001EE2D0(*it, copy);
            count++;
            visit.cursor++;
            it = visit.cursor;
        } while (it != D_0063F980.end);
    }
    return count;
}
