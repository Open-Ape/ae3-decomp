#include "common.h"
#include "m2c_macros.h"

typedef struct { u8 unused; } DeleteObject;
void _ZdlPv(void *);
DeleteObject TrackList_delete();
void TrackList_free();
DeleteObject EntityModels_deleteAll();
void vector_free_EntityModel();
void StoneTrigger_destruct();
void allocator_destruct_base_Char();
void allocator_destruct_Char();
void string_Rep_M_dispose();
extern M2C_UNK Entity_vtable;
extern M2C_UNK Stone_vtable;

void Stone_destruct(void *arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 temp_t7_2;
    s32 temp_t7_3;
    void ***var_s1;
    void **temp_t7;
    void *var_s0;
    void *var_s2;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Stone_vtable;
    var_s1 = M2C_FIELD(arg0, void ****, 0x180);
    var_s2 = arg0 + 0x1A0;
    if (var_s1 != NULL) {
        temp_t7 = *var_s1;
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        _ZdlPv(var_s1);
        M2C_FIELD(var_s0, void ****, 0x180) = NULL;
    }
    EntityModels_deleteAll(M2C_FIELD(var_s0, s32 *, 0x150), M2C_FIELD(var_s0, s32 *, 0x154), 0);
    TrackList_delete(M2C_FIELD(var_s0, s32 *, 0x15C), M2C_FIELD(var_s0, s32 *, 0x160), 0);
    string_Rep_M_dispose(M2C_FIELD(var_s0, s32 *, 0x1A0) - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(var_s2);
    StoneTrigger_destruct(var_s0 + 0x168);
    temp_t7_2 = M2C_FIELD(var_s0, s32 *, 0x15C);
    TrackList_free(temp_t7_2, (s32) (M2C_FIELD(var_s0, s32 *, 0x164) - temp_t7_2) >> 2);
    temp_t7_3 = M2C_FIELD(var_s0, s32 *, 0x150);
    vector_free_EntityModel(temp_t7_3, (s32) (M2C_FIELD(var_s0, s32 *, 0x158) - temp_t7_3) >> 2);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Entity_vtable;
}
