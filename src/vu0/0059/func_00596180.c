#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* Next state: a function and an adjustment, as stored at D_0070D508. */
typedef struct {
    void *fn;
    s32 delta;
} Handler;

typedef struct {
    u8 pad0[0x4D];
    u8 visible;
} Model;

typedef struct {
    u8 pad0[0x20];
    Model *model;
} Shape;

typedef struct {
    u8 pad0[0xC];
    Shape *shape;
} Look;

typedef struct {
    u8 pad0[0x200];
    f32 f200;
    f32 f204;
    u8 pad208[8];
    v4sf v210;
    v4sf v220;
    v4sf v230;
    f32 f240;
    f32 f244;
    u8 pad248[4];
    f32 f24C;
    f32 f250;
    f32 f254;
    u8 pad258[0x2E4 - 0x258];
    Look *look;
    u8 pad2E8[0x3D0 - 0x2E8];
    u8 sound[0x48C - 0x3D0];
    s32 flags;
    u8 pad490[0x840 - 0x490];
    s32 pose;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x30 - 0x24];
    Handler next;
} Self;

typedef struct {
    u8 pad0[0x40];
    s32 enabled;
} Part;

typedef struct {
    u8 pad0[0x140];
    Part *part;
} Node;

/* A bone name as built by func_00350FA8. */
typedef struct {
    u8 data[0x30];
} Name;

/* matching device: pextlw puts y into lane 1 of the vector, as the EE vector set does. */
static inline v4sf SetY(v4sf v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4sf)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

v4sf func_0047DACC(v4sf, f32);
f32 func_0044C3A8(v4sf);
void func_0033C35C(void *, s32);
void func_00350FA8(Name *, const char *);
void *func_00344DA0(Body *);
Node *func_0031AF8C(void *, Name *, s32, f32);
void func_00349B2C(void *, const char *);
s32 func_00351218(Self *);
extern void *D_00697178;
extern const Handler D_0070D508;
extern const char D_0070D350[]; /* "wal_s_land1" */
extern const char D_0070D510[]; /* "COM3_Glide_Cloth_Open" */

/* Glide landing entry: hides the cloth, plays the landing motion, slows the body and resets its vectors, then
 * hands over to the next state. */
s32 func_00596180(Self *self)
{
    Body *body = self->body;
    void *card = D_00697178;
    f32 zero = 0.0f;
    Name name;
    v4sf v;
    Node *node;
    f32 r;

    body->flags = 0x1060;
    body->pose = 0x22;
    func_0033C35C(card, 0);
    body->look->shape->model->visible = 0;
    func_00350FA8(&name, D_0070D350);
    node = func_0031AF8C(func_00344DA0(body), &name, 0, 1.0f);
    v = SetY(body->v210, body->f24C);
    v = __builtin_mips5900_vmulf(15, v, 0.3f, v);
    v = SetY(v, -36.0f);
    node->part->enabled = 1;
    body->v220 = body->v230 = body->v210 = func_0047DACC(v, zero);
    body->f200 = body->f204 = zero;
    r = func_0044C3A8(v);
    body->f250 = body->f254 = body->f24C = r;
    body->f240 = body->f244 = zero;
    func_00349B2C(body->sound, D_0070D510);
    self->next = D_0070D508;
    return func_00351218(self);
}
