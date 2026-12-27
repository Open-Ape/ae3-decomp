#include "common.h"
#include "m2c_macros.h"

/* Name and matrix layouts inferred from 16-byte loads and copies. */
typedef struct { s128 a, b; } Name;
typedef struct { s128 a, b, c, d; } Matrix;
typedef struct { unsigned active : 1; } Flags;
/* matching device: enable VU0 subtraction with -mvu0-use-vf1-vf31. */
typedef float v4sf __attribute__((vector_size(16)));

void EffectPlacement_setMatrix(void *, void *);
void *EffectHandle_placement(void *);
s32 LocatorSet_getMatrixByName(void *, const Name *, Matrix *);
void *Model_getShapes(void *);
void *Model_getMarks(void *);
int SensorSet_submit(void *, s32, s32, s32);
s32 mgsStage_getAlertState(void);
void Matrix_construct(Matrix *);
f32 Vector_dot(v4sf, v4sf);
void MGSMonicaCamera_aimJoint(void *);
void MGSMonicaCamera_setLampColor(void *, void *, s32);
extern Name D_006FB950;
extern Name D_006FB970;

/* Prepares one security camera for drawing in each frame, but only if it is within 300 units of the eye of the picture. */
void MGSMonicaCamera_preDraw(void *self, s32 owner, s128 position)
{
    Name key;
    Matrix first, second;
    v4sf point = (v4sf)position;
    v4sf offset;
    void *model;
    void *otherModel;

    offset = __builtin_mips5900_vsub(15, point, M2C_FIELD(self, v4sf *, 0x70), point);
    if (!(Vector_dot(offset, offset) > 90000.0f)) {
        MGSMonicaCamera_aimJoint(self);
        SensorSet_submit(Model_getShapes(M2C_FIELD(self, void **, 0xC8)), owner, -1, 0);
        u8 flag = ((Flags *)((u8 *)self + 0xE8))->active;
        /* matching device: retain the low byte test. */
        __asm__("" : "+r"(flag));
        if (flag || mgsStage_getAlertState() == 2) {
            MGSMonicaCamera_setLampColor(self, M2C_FIELD(self, void **, 0xC8), 2);
        } else if (mgsStage_getAlertState() == 3) {
            MGSMonicaCamera_setLampColor(self, M2C_FIELD(self, void **, 0xC8), 1);
        } else {
            MGSMonicaCamera_setLampColor(self, M2C_FIELD(self, void **, 0xC8), 0);
        }
        key = D_006FB950;
        model = Model_getMarks(M2C_FIELD(self, void **, 0xC8));
        Matrix_construct(&first);
        LocatorSet_getMatrixByName(model, &key, &first);
        *(Matrix *)self = first;
        EffectPlacement_setMatrix(EffectHandle_placement((u8 *)self + 0x40), self);
        Matrix_construct(&first);
        key = D_006FB970;
        otherModel = Model_getMarks(M2C_FIELD(self, void **, 0xC8));
        Matrix_construct(&second);
        LocatorSet_getMatrixByName(otherModel, &key, &second);
        M2C_FIELD(self, s128 *, 0xA0) = second.d;
        first.a = second.a;
        first.b = second.b;
        first.c = second.c;
        first.d = second.d;
    }
}
