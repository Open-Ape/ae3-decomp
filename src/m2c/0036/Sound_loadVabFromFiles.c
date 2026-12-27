#include "common.h"
#include "m2c_macros.h"
void allocator_destruct_base_Char();
void allocator_destruct_Char();
void string_constructCopy();
void string_constructWithCString();
void * CTask_AddTask();
void CTask_setName();
void CTask_setSubname();
s32 CTask_getFolder();
typedef struct { s32 begin, end, limit; } Vec;
Vec text_split(void *, u8);
s32 *Sound_findVab();
s32 CVabdescTask_getVabId();
M2C_UNK CVabdescTask_loadFromFiles();
s32 SHandle_h2p();
s32 SHandle_none();
void vector_destroyPointers_String();
void StringVector_free();
void CVabdescTask_construct();
void string_Rep_M_dispose();
void * string_assignCharsN();
void * string_assign();
M2C_UNK sprintf();
u32 strlen(const char *);
extern void *D_00697F10;
extern M2C_UNK D_007140E0;
extern M2C_UNK D_00714130;
extern u8 D_0072BFB4;
void *_Znwj(u32);

/* Loads a set of instruments from a header file and a sample file, or returns it if it is loaded already. */
s32 Sound_loadVabFromFiles(s32 arg0, const char *arg1, const char *arg2, s32 arg3) {
    u8 sp[0xC0];
    /* matching device: share the allocator address across temporary strings. */
    register void *alloc asm("s3") = sp + 0x10;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    void *temp_v0;
    void *temp_v0_2;
    void *var_s1;

    string_constructWithCString(sp, arg1, alloc);
    /* matching device: retain the alloc value at the string operation. */
    __asm__("" : "+r"(alloc));
    string_constructCopy(&M2C_FIELD(sp, s32 *, 0x30), sp);
    M2C_FIELD(sp, Vec *, 0x20) = text_split(&M2C_FIELD(sp, s32 *, 0x30), 0x2F);
    string_assign(sp, M2C_FIELD(sp, s32 *, 0x24) - 4);
    vector_destroyPointers_String(M2C_FIELD(sp, s32 *, 0x20), M2C_FIELD(sp, s32 *, 0x24), 0);
    StringVector_free(M2C_FIELD(sp, s32 *, 0x20), (s32) (M2C_FIELD(sp, s32 *, 0x28) - M2C_FIELD(sp, s32 *, 0x20)) >> 2);
    string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x30) - 0xC, alloc);
    allocator_destruct_Char(alloc);
    allocator_destruct_base_Char(&M2C_FIELD(sp, s32 *, 0x30));
    var_s1 = Sound_findVab(arg0, sp);
    if (var_s1 == (void *)SHandle_none()) {
        temp_s1 = SHandle_h2p(CTask_getFolder(SHandle_h2p(M2C_FIELD(D_00697F10, s32 *, 0xC)), &D_007140E0));
        temp_v0 = _Znwj(0x30);
        CVabdescTask_construct(temp_v0);
        temp_v0_2 = CTask_AddTask(temp_s1, temp_v0);
        var_s1 = temp_v0_2;
        CVabdescTask_loadFromFiles(SHandle_h2p(temp_v0_2), arg1, arg2, arg3);
        temp_s0 = SHandle_h2p(var_s1) + 0x1C;
        string_assignCharsN(temp_s0, arg1, strlen(arg1));
        temp_s0_2 = SHandle_h2p(var_s1) + 0x20;
        string_assignCharsN(temp_s0_2, arg2, strlen(arg2));
        string_constructWithCString(&M2C_FIELD(sp, s32 *, 0x30), arg1, alloc);
        temp_a0 = SHandle_h2p(var_s1);
        *(u8 *)(M2C_FIELD(sp, void **, 0x0) + M2C_FIELD(M2C_FIELD(sp, void **, 0x0), s32 *, -0xC)) = D_0072BFB4;
        CTask_setName(temp_a0, M2C_FIELD(sp, void **, 0x0));
        sprintf(&M2C_FIELD(sp, M2C_UNK *, 0x40), &D_00714130, CVabdescTask_getVabId(SHandle_h2p(var_s1)));
        CTask_setSubname(SHandle_h2p(var_s1), &M2C_FIELD(sp, M2C_UNK *, 0x40));
        string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x30) - 0xC, alloc);
        allocator_destruct_Char(alloc);
        allocator_destruct_base_Char(&M2C_FIELD(sp, s32 *, 0x30));
    }
    string_Rep_M_dispose(M2C_FIELD(sp, void **, 0x0) - 0xC, alloc);
    allocator_destruct_Char(alloc);
    allocator_destruct_base_Char(sp);
    return (s32)var_s1;
}
