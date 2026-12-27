#include "common.h"
#include "m2c_macros.h"

void CTask_kill();
M2C_UNK TaskList_destruct_base();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK spriteLayers_delete();
M2C_UNK GameLayoutSet_destruct();
M2C_UNK GameLayoutSet_clear();
s32 SHandle_h2p();
s32 SHandle_isAlive();
M2C_UNK operator_delete();
extern M2C_UNK ApeThrowInst_vtable;

typedef struct {
    void *vt;
    u8 pad[0x234];
    u8 sub[0x52C];
    s32 h;
} T30B;

static inline __attribute__((always_inline)) void destroy(T30B *arg0, int release) {
    arg0->vt = &ApeThrowInst_vtable;
    if (SHandle_isAlive(arg0->h) & 0xFF) {
        CTask_kill(SHandle_h2p(arg0->h));
    }
    GameLayoutSet_clear(arg0->sub);
    spriteLayers_delete(3);
    GameLayoutSet_destruct(arg0->sub);
    TaskList_destruct_base(arg0);
    if (release)
        operator_delete(arg0);
}

/* Copy for derived classes: removes the text, the layouts and sprite layer 3 of the instructions. */
void ApeThrowInst_destruct_base(T30B *arg0) {
    destroy(arg0, 0);
}

/* Removes the text, the layouts and sprite layer 3 of the instructions. */
void ApeThrowInst_destruct(T30B *arg0) {
    destroy(arg0, 0);
}

/* Tears down the instructions of Ape Throw and frees their memory. */
void ApeThrowInst_delete(T30B *arg0) {
    destroy(arg0, 1);
}
