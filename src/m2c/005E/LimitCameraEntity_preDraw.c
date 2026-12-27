#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
#include "game/entity/LimitCameraEntity.h"

typedef struct { s128 a, b; } Name;
typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;
void *_Znwj(u32);
void ScrollConsole_print();
struct SHandle;
struct SHandle *scrollConsoles_find();
s32 Camera_construct_base();
void cameras_add();
void collision_addBox();
int playerCamera_find();
Matrix *Matrix_fromQuaternion(Matrix *, Vec);
s32 SHandle_h2p();
s32 MessagePipe_takeText();
void Matrix_construct();
s128 simd_withW(s128, f32);
extern M2C_UNK LimitCamera_vtable;
extern s128 D_00719340; /* "MessagePipe" */
extern char D_00719350;
extern char D_00719360;
extern char D_00719368;
extern char D_00719388;
extern char D_00719398;

void LimitCameraEntity_preDraw(LimitCameraEntity *self)
{
    /* matching device: align the local storage to a quadword. */
    u8 sp[0xA0] __attribute__((aligned(16)));
    /* matching device: keep the format address in the second argument register. */
    register char *format asm("a1");
    s128 key;
    Vec rotation;
    /* matching device: keep the resolved handle in the first argument register. */
    register s32 handle asm("a0");
    void *child;
    void *owner;
    void *object;
    s128 *position;
    void *rows;
    void *param;
    if ((*(u8 *)&self->started) == 0)
    {
        *(_Bool *)&self->started = 1U;
        owner = (void *)playerCamera_find();
        object = _Znwj(0xA0);
        *(Name *)sp = *(Name *)&self->settings.name;
        Camera_construct_base(object, sp);
        M2C_FIELD(object, M2C_UNK **, 0) = &LimitCamera_vtable;
        self->camera = object;
        M2C_FIELD(object, s128 *, 0x30) = simd_withW(M2C_FIELD(owner, s128 *, 0x30), 1.0f);
        child = self->camera;
        M2C_FIELD(child, s128 *, 0x40) = simd_withW(M2C_FIELD(owner, s128 *, 0x40), 1.0f);
        cameras_add(self->camera);
    }
    key = D_00719340;
    if (MessagePipe_takeText(((Entity *)self)->vtable->query((Entity *)self, key), &D_00719350) != 0)
    {
        *(_Bool *)&self->sensor = 1U;
        param = &self->name.lo;
        handle = SHandle_h2p(scrollConsoles_find(&D_00719360));
        format = &D_00719368;
        ScrollConsole_print(handle, format, param);
    }
    else if (MessagePipe_takeText(((Entity *)self)->vtable->query((Entity *)self, key), &D_00719388) != 0)
    {
        *(_Bool *)&self->sensor = 0U;
        param = &self->name.lo;
        handle = SHandle_h2p(scrollConsoles_find(&D_00719360));
        format = &D_00719398;
        ScrollConsole_print(handle, format, param);
    }
    if (((*(u8 *)&self->hasArea) != 0) && ((*(u8 *)&self->sensor) != 0))
    {
        rotation = *(Vec *)&self->areaRotation;
        Matrix_construct((Matrix *)(sp + 0x60));
        rows = Matrix_fromQuaternion((Matrix *)(sp + 0x60), rotation);
        {
            /* matching device: pin the first matrix row to t7. */
            register typeof(M2C_FIELD(sp, s128 *, 0x20)) value asm("t7") = M2C_FIELD(rows, s128 *, 0);
            /* matching device: constrain scheduling at this point. */
            asm("" : "+r"(value));
            M2C_FIELD(sp, s128 *, 0x20) = value;
        }

        M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(rows, s128 *, 0x10);
        M2C_FIELD(sp, s128 *, 0x40) = M2C_FIELD(rows, s128 *, 0x20);
        position = &(*(s128 *)&self->areaScale);
        M2C_FIELD(sp, s128 *, 0x50) = M2C_FIELD(rows, s128 *, 0x30);
        collision_addBox(1, *(s128 *)&self->areaPosition, &(M2C_FIELD(sp, s128 *, 0x20)), *position, self, 0);
    }
}
