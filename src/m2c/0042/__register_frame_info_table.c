#include "common.h"

void __register_frame_info_table(s32 a0, s32 a1) {
    __register_frame_info_table_bases(a0, a1, 0, 0);
}
