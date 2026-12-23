#include "common.h"

/* crtstuff.c frame_dummy */
extern void __register_frame_info(void *, void *) __attribute__((weak));
extern void func_0(void *) __attribute__((weak));               /* _Jv_RegisterClasses */
extern char D_006B7F90[];                                         /* __EH_FRAME_BEGIN__ */
extern void *__JCR_LIST__[];
extern char D_0072D688[];                                         /* object */

void frame_dummy(void) {
    if (__register_frame_info)
        __register_frame_info(D_006B7F90, D_0072D688);
    if (__JCR_LIST__[0]) {
        if (func_0)
            func_0(__JCR_LIST__);
    }
}
