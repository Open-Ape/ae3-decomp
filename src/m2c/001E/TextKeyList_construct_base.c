#include "common.h"
#include "m2c_macros.h"

s32 **operator_new();
M2C_UNK deque_initializeMap_Octaword();
M2C_UNK deque_constructIterator_Octaword();

#ifdef VERSION_SCPS_15096
/* a new, empty std::vector; the later versions create a std::deque */
void TextKeyList_construct_base(s32 ***arg0) {
    /* matching device: stack space of the constructor's allocator argument; nothing uses it. */
    u8 localArea[16];
    s32 **v = operator_new(0xC);

    v[0] = NULL; /* begin */
    v[1] = NULL; /* end */
    v[2] = NULL; /* end of storage */
    *arg0 = v;
}
#else
/* Makes an empty list of text keys; copy for derived classes, which nothing calls. */
void TextKeyList_construct_base(s32 ***arg0) {
    /* matching device: stack space of the constructor's allocator argument; nothing uses it. */
    u8 localArea[16];
    s32 ***var_s0;
    s32 **temp_v0;
    s32 **var_s1;

    var_s0 = arg0;
    temp_v0 = operator_new(0x28);
    M2C_FIELD(temp_v0, s32 **, 0) = NULL;
    var_s1 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
    deque_constructIterator_Octaword((u8 *)temp_v0 + 0x18);
    deque_initializeMap_Octaword(var_s1, 0);
    *var_s0 = var_s1;
    return;
}
#endif
