#include "common.h"

typedef struct { u128 *value; int axis; } Component;
typedef struct { u128 data[12]; } Object;
u128 func_0044BD80(u128, int, float);
void func_00267FDC(Object *);

int func_002687E0(Object *self, float x, float y, float z)
{
    Component a, b, c;
    a.value = &self->data[9];
    a.axis = 0;
    self->data[9] = func_0044BD80(*a.value, a.axis, x);
    b.value = &self->data[9];
    b.axis = 1;
    self->data[9] = func_0044BD80(*b.value, b.axis, y);
    c.value = &self->data[9];
    c.axis = 2;
    self->data[9] = func_0044BD80(*c.value, c.axis, z);
    func_00267FDC(self);
    return 1;
}

int func_00268890(Object *self, float x, float y, float z)
{
    Component a, b, c;
    a.value = &self->data[10];
    a.axis = 0;
    self->data[10] = func_0044BD80(*a.value, a.axis, x);
    b.value = &self->data[10];
    b.axis = 1;
    self->data[10] = func_0044BD80(*b.value, b.axis, y);
    c.value = &self->data[10];
    c.axis = 2;
    self->data[10] = func_0044BD80(*c.value, c.axis, z);
    func_00267FDC(self);
    return 1;
}

int func_00268940(Object *self, float x, float y, float z)
{
    Component a, b, c;
    a.value = &self->data[11];
    a.axis = 0;
    self->data[11] = func_0044BD80(*a.value, a.axis, x);
    b.value = &self->data[11];
    b.axis = 1;
    self->data[11] = func_0044BD80(*b.value, b.axis, y);
    c.value = &self->data[11];
    c.axis = 2;
    self->data[11] = func_0044BD80(*c.value, c.axis, z);
    func_00267FDC(self);
    return 1;
}
