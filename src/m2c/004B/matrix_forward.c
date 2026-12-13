#include "common.h"

typedef struct { s128 rows[4]; } Matrix;
extern void func_001AF964(void *, Matrix *);

void func_004B7A84(void *self, Matrix matrix) {
    func_001AF964(self, &matrix);
}

void func_004B7AC4(void *self, Matrix matrix) {
    func_001AF964(self, &matrix);
}

void func_004B7B04(void *self, Matrix matrix) {
    func_001AF964(self, &matrix);
}

void func_004B7B44(void *self, Matrix matrix) {
    func_001AF964(self, &matrix);
}
