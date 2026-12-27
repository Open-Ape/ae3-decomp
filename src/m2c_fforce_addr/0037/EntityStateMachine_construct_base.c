/* matching device: -fforce-addr for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"
void *_Znwj(unsigned);
void Octaword_fromText(void *, const char *);
void EntityState_construct_base(void *, void *);
void deque_initializeMap_Octaword(void *, unsigned);
void deque_constructIterator_Octaword(char *);
extern M2C_UNK VIdleState_vtable;
extern const char D_007191E0[];

void EntityStateMachine_construct_base(void *arg0) {
    struct { u8 reserved[64]; u128 name[2]; } frame;
    M2C_UNK **object;

    /* matching device: retain the stack space for the temporary object */
    asm("" : "=m"(frame.reserved));
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    deque_constructIterator_Octaword(arg0 + 0x30);
    deque_initializeMap_Octaword(arg0 + 0x18, 0);
    M2C_FIELD(arg0, s8 *, 4) = 0;
    object = _Znwj(0x40);
    Octaword_fromText(frame.name, D_007191E0);
    EntityState_construct_base(object, frame.name);
    M2C_FIELD(arg0, M2C_UNK ***, 0x14) = object;
    *object = &VIdleState_vtable;
}
