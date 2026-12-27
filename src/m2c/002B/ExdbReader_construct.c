#include "common.h"
#include "m2c_macros.h"
void tree_construct_ExdbColumn(void *, void *);
void tree_makeEmpty_ExdbColumn(void *);
void tree_construct_NamedData(void *, void *);
void tree_makeEmpty_NamedData(void *);
void allocator_destruct_Char(void *);
typedef struct { s32 len, cap, refs; u8 text[1]; } EmptyRep;
extern EmptyRep D_00772900;

/* Makes an empty reader for exdb files; called once at the start of the program for the only one. */
void ExdbReader_construct(void *arg0) {
    u8 storage[80] __attribute__((aligned(16)));
    void *temp_s1;
    /* matching device: pin temp_s2 to its original register. */
    register void *temp_s2 asm("s2");

    M2C_FIELD(arg0, void **, 0xC) = 0;
    /* matching device: keep the string representation address available for the reference count. */
    register EmptyRep *rep asm("t5") = &D_00772900;
    M2C_FIELD(arg0, void **, 0x18) = rep->text;
    rep->refs++;
    temp_s1 = arg0 + 0x34;
    temp_s2 = arg0 + 0x40;

    M2C_FIELD(arg0, void **, 0x10) = 0;
    M2C_FIELD(arg0, f32 *, 0x14) = 0;
    allocator_destruct_Char(storage + 16);
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    tree_construct_ExdbColumn(temp_s1, storage + 48);
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    tree_makeEmpty_ExdbColumn(temp_s1);
    tree_construct_NamedData(temp_s2, storage + 64);
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    tree_makeEmpty_NamedData(temp_s2);
    M2C_FIELD(arg0, s32 *, 0) = 0;
}
