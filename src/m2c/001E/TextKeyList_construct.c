#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new();
M2C_UNK std_vector_Octaword_construct();
M2C_UNK deque_construct_base_Octaword();

/* Makes an empty list for the keys of a text file. */
void TextKeyList_construct(M2C_UNK ***arg0) {
    u8 sp[0x10];
    M2C_UNK **temp_v0;

#ifdef VERSION_SCPS_15096
    /* the container is a std::vector here, a std::deque in the later versions */
    temp_v0 = operator_new(0xC);
    std_vector_Octaword_construct(temp_v0, sp);
#else
    temp_v0 = operator_new(0x28);
    deque_construct_base_Octaword(temp_v0, sp, 0);
#endif
    *arg0 = temp_v0;
}
