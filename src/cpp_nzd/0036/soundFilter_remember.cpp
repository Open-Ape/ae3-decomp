// soundFilter_remember: push a copy of a 32-byte record onto the vector of the current slot (D_006980F4 % 7)
#include "common.h"

struct T {
    s128 a;
    s128 b;
};
struct vector;
extern "C" void std_vector_Octaword_pushBack(vector *v, const T &__x);
struct vector {
    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;
    void push_back(const T &__x) { std_vector_Octaword_pushBack(this, __x); }
};

extern "C" {
extern s32 D_006980F4;
extern vector D_00698120[];
}

extern "C" void soundFilter_remember(T *p) {
    T t = *p;
    D_00698120[D_006980F4 % 7].push_back(t);
}
