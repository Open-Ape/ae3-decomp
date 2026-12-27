#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef struct {
    u32 index;
    u8 pad[12];
    v4sf matrix[4];
} Record;
typedef struct {
    s128 rows[4];
    Record *current;
} Work;

void Matrix_construct(void *);
v4sf *Matrix_multiply(v4sf *, v4sf *, v4sf *);

v4sf *monkeyBody_multiplyTurns(Record *first, Record *end, u32 matrices)
{
    Work work;
    Record *current = first;

    work.current = current;
    if (current != end) {
        do {
            v4sf *matrix = current->matrix;
            v4sf *dst = (v4sf *)((current->index << 6) + matrices);
            Matrix_construct(work.rows);
            Matrix_multiply((v4sf *)work.rows, dst, matrix);
            ((s128 *)dst)[0] = work.rows[0];
            current = ++work.current;
            ((s128 *)dst)[1] = work.rows[1];
            ((s128 *)dst)[2] = work.rows[2];
            ((s128 *)dst)[3] = work.rows[3];
        } while (current != end);
    }
    return (v4sf *)matrices;
}
