#include "common.h"

typedef struct { s64 data[4] __attribute__((aligned(16))); } Pair;
typedef struct {
    void *vtable;
    Pair first, second;
    int state;
    Pair third;
} Base;

typedef struct {
    Base base;
    s128 x, y;
    int value;
} VectorObject;

typedef struct {
    Base base;
    int value, x, y;
    Pair fourth;
} PairObject;

extern void *D_006AF700, *D_006AF6E8, *D_006AF6D0;

static __inline__ __attribute__((always_inline)) void initVector(void *table, VectorObject *obj, Pair *a, Pair *b, Pair *c, int value, s128 x, s128 y) {
    obj->base.first = *a;
    obj->base.second = *b;
    obj->base.state = 0;
    obj->base.vtable = table;
    obj->base.third = *c;
    obj->x = x;
    obj->y = y;
    obj->value = value;
}

static __inline__ __attribute__((always_inline)) void initPair(PairObject *obj, Pair *a, Pair *b, Pair *c, int value, Pair *d, int x, int y) {
    obj->base.first = *a;
    obj->base.second = *b;
    obj->base.state = 0;
    obj->base.vtable = &D_006AF6D0;
    obj->base.third = *c;
    obj->value = value;
    obj->x = x;
    obj->y = y;
    obj->fourth = *d;
}

void func_0027E4B0(VectorObject *obj, Pair *a, Pair *b, Pair *c, int value, s128 x, s128 y) {
    initVector(&D_006AF700, obj, a, b, c, value, x, y);
}

void func_0027E500(VectorObject *obj, Pair *a, Pair *b, Pair *c, int value, s128 x, s128 y) {
    initVector(&D_006AF700, obj, a, b, c, value, x, y);
}

void func_0027E5A8(VectorObject *obj, Pair *a, Pair *b, Pair *c, int value, s128 x, s128 y) {
    initVector(&D_006AF6E8, obj, a, b, c, value, x, y);
}

void func_0027E5F8(VectorObject *obj, Pair *a, Pair *b, Pair *c, int value, s128 x, s128 y) {
    initVector(&D_006AF6E8, obj, a, b, c, value, x, y);
}

void func_0027E6B0(PairObject *obj, Pair *a, Pair *b, Pair *c, int value, Pair *d, int x, int y) {
    initPair(obj, a, b, c, value, d, x, y);
}

void func_0027E710(PairObject *obj, Pair *a, Pair *b, Pair *c, int value, Pair *d, int x, int y) {
    initPair(obj, a, b, c, value, d, x, y);
}
