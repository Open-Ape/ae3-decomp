/* matching device: -fforce-addr preserves the address calculations around the block copy. */
/* The 0x330-byte block and name fields are inferred from the copy and comparisons. */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"
void *_Znwj(u32);
void func_00207F90(s32);
M2C_UNK *func_002716BC(void);
M2C_UNK *func_00271710(void);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
s32 func_00362178(const Name *);
s32 func_003713F8(void *, const Name *);
void func_00371424(s32 *, s32, s32);
void EntityState_construct_base(void *, const Name *);
void func_003781D0(void *, void *);
u8 func_0037BBAC(s32);
void func_0037C384(s32);
s32 func_004DBC2C(void *);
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

    if (func_004DBC2C(M2C_FIELD(self, void **, 0x14)) != 0) {
        owner = M2C_FIELD(self, void **, 0x14);
        (*M2C_FIELD(owner, void (***)(void *, M2C_UNK), 0x58))(owner + 0x58, 1);
        if (M2C_FIELD(M2C_FIELD(self, void **, 0x14), u8 *, 0x378) != 0) {
            table = func_002716BC();
        } else {
            table = func_00271710();
        }
        s32 missing = !(func_003713F8(table, M2C_FIELD(self, void **, 0x14) + 0x80) & 0xFF);
        s32 absent;
        /* matching device: keep the byte conversion separate from the table result. */
        __asm__("andi %0,%1,0xff" : "=&r"(absent) : "r"(missing));
        if (absent) {
            source = M2C_FIELD(self, void **, 0x14);
            empty = 0;
            /* matching device: retain the byte conversion on both name paths. */
            __asm__("" : "+r"(empty) : "r"(source));
            /* matching device: compare the two name halves with the MMI zero test. */
            if (EQ128_ZERO((s128) M2C_FIELD(source, s128 *, 0x380)) != 0) {
                /* matching device: use the same MMI test for the second half. */
                empty = (EQ128_ZERO((s128) M2C_FIELD(source, s128 *, 0x390)) != 0);
                /* matching device: retain the byte conversion of the second test. */
                __asm__("" : "+r"(empty));
            }
            if ((empty & 0xFF) == 0) {
                func_00362178(source + 0x380);
            }
            state = M2C_FIELD(self, void **, 0x14);
            M2C_FIELD(state, Block *, 0x470) = M2C_FIELD(state, Block *, 0x80);
            func_00207F90((s32)(state + 0x460));
            next = _Znwj(0x40);
            name = Octaword_fromText((const char *)&D_006DFE98);
            EntityState_construct_base(next, &name);
            *next = &VDemoState_vtable;
            func_003781D0(self, next);
        } else {
            next = _Znwj(0x40);
            name = Octaword_fromText((const char *)&D_006DFEB8);
            EntityState_construct_base(next, &name);
            *next = &VDeactiveState_vtable;
            func_003781D0(self, next);
        }
        func_0037C384(M2C_FIELD(self, s32 *, 0x14));
        if (func_0037BBAC((s32)&D_006DFEA8) == 0) {
            func_00371424(func_00271710(), M2C_FIELD(self, s32 *, 0x14) + 0x80, 1);
            if (M2C_FIELD(M2C_FIELD(self, void **, 0x14), u8 *, 0x378) != 0) {
                func_00371424(func_002716BC(), M2C_FIELD(self, s32 *, 0x14) + 0x80, 1);
            }
        }
    }
}
