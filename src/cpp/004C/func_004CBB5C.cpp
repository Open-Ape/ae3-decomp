#include "common.h"

struct Iter { void **cur; };
struct DeleteObject {};
struct Vector {
    void **first, **last, **limit;
};

extern "C" {
extern char D_006DB8E8[];
void func_001E2194(void *, const char *);
DeleteObject func_004CC26C(Iter, Iter, DeleteObject);
void *memmove(void *, const void *, u32);
}

/* The pointer triples and zero-length moves suggest vector erase operations. */
struct State {
    u8 pad[0x74];
    Vector a, b;
    u8 pad8C[4];
    Vector c;
#ifdef VERSION_SCPS_15096
    u8 pad9C[0x28];
#else
    u8 pad9C[0x34];
#endif
    Vector d;
};

/* matching device: expand each full-range erase in place, including the empty tail move. */
#define CLEAR_RANGE(v) do {                                      \
    void **begin = (v).first;                                    \
    void **end = (v).last;                                       \
    memmove(begin, end, 0);                                      \
    (v).last = (void **)((u8 *)(v).last -                        \
                         (((u8 *)end - (u8 *)begin) >> 2) * 4);   \
} while (0)

extern "C" void func_004CBB5C(State *s)
{
    /* matching device: the iterator occupies one aligned stack slot. */
    struct { void **cur; u8 pad[12]; } it;
    {
        /* matching device: keep the initial iterator in t6. */
        register void **ptr asm("t6") = s->b.first;
        it.cur = ptr;
        if (ptr != s->b.last) {
            void **p = ptr;
            do {
                func_001E2194(*p, D_006DB8E8);
                p = ++it.cur;
            } while (p != s->b.last);
        }
    }

    {
        /* matching device: keep the initial iterator in t6. */
        register void **ptr asm("t6") = s->c.first;
        it.cur = ptr;
        if (ptr != s->c.last) {
            void **p = ptr;
            do {
                func_001E2194(*p, D_006DB8E8);
                p = ++it.cur;
            } while (p != s->c.last);
        }
    }
    CLEAR_RANGE(s->b);
    CLEAR_RANGE(s->a);
    CLEAR_RANGE(s->c);
    Iter last = { s->d.last }, first = { s->d.first };
    func_004CC26C(first, last, DeleteObject());
    CLEAR_RANGE(s->d);
}
