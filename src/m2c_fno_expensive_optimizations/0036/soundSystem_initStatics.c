/* matching device: -fno-expensive-optimizations preserves the retail instruction order. */
#include "common.h"
typedef struct { u128 a, b; } Name;
void Octaword_fromText(Name *, const char *);
void LastKickedSe_construct(void *, Name *, s32);
void allocator_destruct_base_Char(void *);
void allocator_destruct_Char(void *);
void string_Rep_M_dispose(void *, void *);
extern s32 D_00697F90;
extern u8 D_00697FA0[];
extern const char D_00714618[];
extern u8 *D_00744CD0;
extern s32 D_00744CD8;
extern s32 D_00744CE0;
extern u8 *D_00744CE8;
typedef struct { s32 length, capacity, refs; } StringRep;
extern StringRep D_00772900;

/* Sets up the static objects of this file at the start, among them the names of the loaded music, and destroys them at
 * the end. */
void soundSystem_initStatics(s32 initialize, s32 order) {
    u8 sp[0x50] __attribute__((aligned(16)));
    s32 priority;
    u8 *empty;

    priority = order ^ 0xFFFF;
    if ((priority | (initialize ^ 1)) == 0) {
        StringRep *rep = &D_00772900;
        empty = (u8 *)(rep + 1);
        D_00744CD0 = empty;
        rep->refs++;
        allocator_destruct_Char(sp);
        rep->refs++;
        D_00744CE8 = empty;
        D_00697F90 = 0;
        D_00744CD8 = 0;
        D_00744CE0 = 0;
        allocator_destruct_Char(sp);
        Octaword_fromText((Name *)(sp + 0x30), D_00714618);
        LastKickedSe_construct(D_00697FA0, (Name *)(sp + 0x30), 0);
    }
    if ((priority | initialize) == 0) {
        string_Rep_M_dispose(D_00744CE8 - 0xC, sp);
        allocator_destruct_Char(sp);
        allocator_destruct_base_Char(&D_00744CE8);
        string_Rep_M_dispose(D_00744CD0 - 0xC, sp);
        allocator_destruct_Char(sp);
        allocator_destruct_base_Char(&D_00744CD0);
    }
}
