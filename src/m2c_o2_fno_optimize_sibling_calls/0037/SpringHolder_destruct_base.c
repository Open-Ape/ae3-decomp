/* matching device: -O2 -fno-optimize-sibling-calls for instruction selection and scheduling */
#include "common.h"

typedef struct { u8 *begin, *end; } Buffer;
typedef struct { void *table; Buffer *buffer; } Owner;
typedef struct { u8 *first, *current; } Iterators;
void _ZdlPv(void *);
void vector_free_SpringParam(void *);
void vector_destroyRange_SpringParam(u8 *, u8 *, int);

/* Frees the list of spring settings; nobody calls this copy. */
void SpringHolder_destruct_base(Owner *self)
{
    Buffer *buf = self->buffer;
    if (buf) {
        /* matching device: retain the two iterator positions and the original end */
        Iterators it;
        u8 *first = buf->begin;
        u8 *last = buf->end;
        asm volatile("" ::: "memory");
        it.first = first;
        /* matching device: pin the second end load to t5 */
        register u8 *stop asm("$13") = buf->end;
        it.current = first;
        asm("" : "+r"(stop));
        if (first != stop) {
            /* matching device: keep the iterator in t3 across the empty destruction loop */
            register u8 *cur asm("$11") = first;
            do {
                u8 *next = cur + 96;
                asm("" : : "r"(cur));
                cur = next;
            } while (cur != stop);
            it.current = cur;
        }
        /* matching device: materialize the iterator pair before shortening the buffer */
        asm volatile("" : : "m"(it) : "memory");
        u8 *end = buf->end - (((last - first) >> 5) << 5);
        buf->end = end;
        vector_destroyRange_SpringParam(buf->begin, end, 0);
        vector_free_SpringParam(buf);
        _ZdlPv(buf);
    }
}
