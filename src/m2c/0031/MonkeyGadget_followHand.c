#include "common.h"
#include "m2c_macros.h"
typedef struct { s128 a, b; } Name;
typedef struct { s128 row[4]; } Matrix;

s32 Model_setMatrix(void *, void *);
Matrix Puppet_markMatrixByName(void *, const Name *);
void *Scene_createModel(s32, const Name *, Matrix *, s32);
void ***getSceneManager(void);
s32 SceneManager_find(void ***, const s128 *);
Name MonkeyGadget_getModelName(s32);
extern const Name D_00707C90;
extern const Name D_00707CB0;

/* Keeps the net or club in the right hand of the monkey before each drawing; creates the model at the first time. */
void MonkeyGadget_followHand(void *self)
{
    Matrix matrix;
    Name key;
    void *source = M2C_FIELD(self, void **, 4);
    if (source) {
        void *object;
        key = D_00707C90;
        matrix = Puppet_markMatrixByName(source, &key);
        object = M2C_FIELD(self, void **, 8);
        if (object) {
            Model_setMatrix(object, &matrix);
        } else {
            s32 id;
            key = D_00707CB0;
            id = SceneManager_find(getSceneManager(), &key.a);
            key = MonkeyGadget_getModelName(M2C_FIELD(self, s32 *, 0));
            void *created = Scene_createModel(id, &key, &matrix, 0);
            M2C_FIELD(self, void **, 8) = created;
            M2C_FIELD(created, s64 *, 0x20) = 8;
        }
    }
}
