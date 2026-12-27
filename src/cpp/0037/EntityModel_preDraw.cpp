#include "common.h"

/* The four source matrices and the destination follow the observed 64-byte stride. */
struct Matrix { s128 row[4]; };
struct Model { u8 pad[0x30]; u8 visible; };
struct Owner {
    Model *model;
    s32 count;
    u8 pad[8];
    Matrix current;
    s32 id;
    u8 gap[0x4C];
    Matrix transforms[4];
    u8 names[8];
    void *controller;
    u8 gap1AC[8];
    void *extra;
};
struct Object {
    Owner *owner;
    u8 pad[0x4C];
    void *context;
    u8 gap[12];
    u8 local[0x70];
    s32 value;
};

extern "C" {
extern const char D_00719FD0[], D_00719FE0[];
s32 MessagePipe_takeText(void *, const char *);
void ValueInterfaceMap_preDraw(void **);
Matrix *EntityTransform_makeMatrix(void *);
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s32 Model_setMatrix(Model *, Matrix *);
u8 TrapShadow_draw(void *, Matrix *, s32);
void *Model_getCollision(Model *);
s32 ModelCollision_submit(void *, void *);
s32 Model_getShapes(Model *);
s32 SensorSet_submit(s32, void *, s32, s32);
void EntityModel_drawDebugText(Object *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* Obeys the messages disp_on and disp_off, places the model by its own place and four extra matrices and registers
 * shadow, collision and touch shapes for this picture. */
extern "C" void EntityModel_preDraw(Object *p)
{
    if (p->owner->count > 0) {
        if (MessagePipe_takeText(p->owner->names, D_00719FD0))
            p->owner->model->visible = 0;
        else if (MessagePipe_takeText(p->owner->names, D_00719FE0))
            p->owner->model->visible = 1;
    }
    ValueInterfaceMap_preDraw(&p->owner->controller);
    Owner *out = p->owner;
    Matrix *local = EntityTransform_makeMatrix(p->local);
    out->current = *local * p->owner->transforms[3] * p->owner->transforms[2]
                          * p->owner->transforms[1] * p->owner->transforms[0];
    Model_setMatrix(p->owner->model, &p->owner->current);
    if (p->owner->extra)
        TrapShadow_draw(p->owner->extra, &p->owner->current, 0);
    ModelCollision_submit(Model_getCollision(p->owner->model), p->context);
    Owner *owner = p->owner;
    owner->id = SensorSet_submit(Model_getShapes(owner->model), p->context, p->value, 0);
    EntityModel_drawDebugText(p);
}
