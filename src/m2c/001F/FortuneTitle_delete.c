#include "common.h"
#include "m2c_macros.h"

void CTask_kill();
M2C_UNK FortuneDate_destruct();
M2C_UNK CursorGrid_destruct();
M2C_UNK YesNoMenu_destruct(M2C_UNK (***)(M2C_UNK));
M2C_UNK YesNoMenu_close(M2C_UNK (***)(M2C_UNK));
M2C_UNK TaskList_destruct_base();
M2C_UNK spriteLayers_delete();
M2C_UNK GameLayoutSet_destruct();
M2C_UNK GameLayoutSet_clear();
s32 SHandle_h2p();
s32 SHandle_isAlive();
M2C_UNK operator_delete();
extern M2C_UNK FortuneTitle_vtable;

typedef struct {
    void *vt;
    u8 pad4[0x23C - 4];
    u8 m23C[0x744 - 0x23C];
    u8 m744[0x770 - 0x744];
    u8 m770[0x814 - 0x770];
    u8 m814[0x858 - 0x814];
    s32 m858;
} S1FC024;

static inline __attribute__((always_inline)) void destroy(S1FC024 *arg0, int release) {
    arg0->vt = &FortuneTitle_vtable;
    if (SHandle_isAlive(arg0->m858) & 0xFF) {
        CTask_kill(SHandle_h2p(arg0->m858));
    }
    YesNoMenu_close(arg0->m770);
    GameLayoutSet_clear(arg0->m23C);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    spriteLayers_delete(5);
    spriteLayers_delete(0x21);
    CursorGrid_destruct(arg0->m814);
    YesNoMenu_destruct(arg0->m770);
    FortuneDate_destruct(arg0->m744);
    GameLayoutSet_destruct(arg0->m23C);
    TaskList_destruct_base(arg0);
    if (release)
        operator_delete(arg0);
}

/* Copy of the destructor for derived classes: frees the text, layouts and sprite layers of the title menu. */
void FortuneTitle_destruct_base(S1FC024 *arg0) {
    destroy(arg0, 0);
}

/* Closes the yes/no question of the title menu and frees its text, layouts and sprite layers. */
void FortuneTitle_destruct(S1FC024 *arg0) {
    destroy(arg0, 0);
}

/* Destroys the title menu of the fortune telling and frees its memory; called when Fortune_run closes it. */
void FortuneTitle_delete(S1FC024 *arg0) {
    destroy(arg0, 1);
}
