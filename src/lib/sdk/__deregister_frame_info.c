#include "common.h"

void *__deregister_frame_info_bases(void *begin);

/* __deregister_frame_info (libgcc): __deregister_frame frees what it returns. */
void *__deregister_frame_info(void *begin) {
    return __deregister_frame_info_bases(begin);
}
