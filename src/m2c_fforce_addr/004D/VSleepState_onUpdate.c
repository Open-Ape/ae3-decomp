/* matching device: -fforce-addr preserves the address calculations around the block copy. */
/* The 0x330-byte block and name fields are inferred from the copy and comparisons. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void stageCommand_beginModelEvent(s32);
M2C_UNK *getGameValues(void);
M2C_UNK *getStageValues(void);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
s32 sound_play(const Name *);
s32 Variables_getNumber(void *, const Name *);
void Variables_setNumber(s32 *, s32, s32);
void EntityState_construct_base(void *, const Name *);
void EntityState_changeTo(void *, void *);
u8 luaParam_getFlag(s32);
void luaParam_setNamespaceFromEntity(s32);
s32 DemoLauncherEntity_shouldStart(void *);
extern M2C_UNK VDeactiveState_vtable;
extern M2C_UNK VDemoState_vtable;
extern M2C_UNK D_006DFE98;
extern M2C_UNK D_006DFEA8;
extern M2C_UNK D_006DFEB8;

typedef struct { s128 words[51]; } Block;

void VSleepState_onUpdate(void *self) {
    Name name;
    M2C_UNK **next;
    s32 empty;
    void *table;
    void *owner;
    void *state;
    void *source;

    if (DemoLauncherEntity_shouldStart(M2C_FIELD(self, void **, 0x14)) != 0) {
        owner = M2C_FIELD(self, void **, 0x14);
        (*M2C_FIELD(owner, void (***)(void *, M2C_UNK), 0x58))(owner + 0x58, 1);
        if (M2C_FIELD(M2C_FIELD(self, void **, 0x14), u8 *, 0x378) != 0) {
            table = getGameValues();
        } else {
            table = getStageValues();
        }
        s32 missing = !(Variables_getNumber(table, M2C_FIELD(self, void **, 0x14) + 0x80) & 0xFF);
        s32 absent;
        /* matching device: keep the byte conversion separate from the table result. */
        __asm__("andi %0,%1,0xff" : "=&r"(absent) : "r"(missing));
        if (absent) {
            source = M2C_FIELD(self, void **, 0x14);
            empty = 0;
            /* matching device: retain the byte conversion on both name paths. */
            __asm__("" : "+r"(empty) : "r"(source));
            /* matching device: compare the two name halves with the MMI zero test. */
            if (emptyName(M2C_FIELD(source, s128 *, 0x380))) {
                /* matching device: use the same MMI test for the second half. */
                empty = emptyName(M2C_FIELD(source, s128 *, 0x390)) != 0;
                /* matching device: retain the byte conversion of the second test. */
                __asm__("" : "+r"(empty));
            }
            if ((empty & 0xFF) == 0) {
                sound_play(source + 0x380);
            }
            state = M2C_FIELD(self, void **, 0x14);
            M2C_FIELD(state, Block *, 0x470) = M2C_FIELD(state, Block *, 0x80);
            stageCommand_beginModelEvent((s32)(state + 0x460));
            next = _Znwj(0x40);
            name = Octaword_fromText((const char *)&D_006DFE98);
            EntityState_construct_base(next, &name);
            *next = &VDemoState_vtable;
            EntityState_changeTo(self, next);
        } else {
            next = _Znwj(0x40);
            name = Octaword_fromText((const char *)&D_006DFEB8);
            EntityState_construct_base(next, &name);
            *next = &VDeactiveState_vtable;
            EntityState_changeTo(self, next);
        }
        luaParam_setNamespaceFromEntity(M2C_FIELD(self, s32 *, 0x14));
        if (luaParam_getFlag((s32)&D_006DFEA8) == 0) {
            Variables_setNumber(getStageValues(), M2C_FIELD(self, s32 *, 0x14) + 0x80, 1);
            if (M2C_FIELD(M2C_FIELD(self, void **, 0x14), u8 *, 0x378) != 0) {
                Variables_setNumber(getGameValues(), M2C_FIELD(self, s32 *, 0x14) + 0x80, 1);
            }
        }
    }
}
