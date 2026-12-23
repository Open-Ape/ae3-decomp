#include "common.h"

/* Offsets inferred from the sixteen handles, timers and virtual calls. */
struct Matrix { s128 rows[4]; };
struct Manager;
struct Target;
struct Part;
struct ManagerTable {
    u8 pad[0xC];
    s32 (*query)(Manager *, s128, Matrix *);
};
struct TargetTable {
    u8 pad[8];
    Part *(*find)(Target *, s128);
};
struct PartTable {
    u8 pad[0x20];
    void (*set)(Part *, s32);
};
struct Manager { ManagerTable *vt; };
struct Target { TargetTable *vt; u8 pad[0x2C]; s128 pos; };
struct Part { PartTable *vt; };
struct Handle { u32 data[2]; };
struct Object {
    u8 pad[0x120];
    f32 dt;
    u8 gap[0x64];
    Handle handles[16];
    f32 timers[16];
    u8 gap248[12];
    f32 limit;
    u8 gap258[4];
    f32 duration;
};
extern "C" {
extern s128 D_006B8E10, D_006B8E20;
void func_00441F40(Matrix *);
Manager *getPlayer();
s128 func_00107080();
s128 func_001070FC();
s128 func_001063EC(s128, s128);
f32 func_00106E84(s128, s128);
s32 EntityHandle_isValid(Handle *);
Target *func_0020B468(Handle *);
void EntityHandle_assign(Handle *, s32);

void func_00443804(Object *input)
{
    /* matching device: form both cursors from the receiver in s3 before the first call. */
    register Object *p asm("s3") = input;
    Handle *h = p->handles;
    u8 *cursor = (u8 *)p;
    Matrix m;
    func_00441F40(&m);
    Manager *manager = getPlayer();
    manager->vt->query(manager, D_006B8E10, &m);
    /* matching device: hold the direction in s4 through the handle loop. */
    register s128 dir asm("s4") = func_00107080();
    s32 count = 15;
    do {
        f32 &timer = *(f32 *)(cursor + 0x208);
        if (EntityHandle_isValid(h)) {
            s128 pos = func_0020B468(h)->pos;
            f32 angle = func_00106E84(dir, func_001063EC(func_001070FC(), pos));
            if (angle < -p->limit || p->limit < angle) {
                f32 elapsed = timer + p->dt;
                f32 end = p->duration;
                timer = elapsed;
                if (end <= elapsed) {
                    Target *obj = func_0020B468(h);
                    Part *part = obj->vt->find(obj, D_006B8E20);
                    part->vt->set(part, 1);
                    EntityHandle_assign(h, 0);
                }
            }
        } else {
            timer = 0;
        }
        cursor += 4;
        ++h;
    } while (--count >= 0);
}
}
