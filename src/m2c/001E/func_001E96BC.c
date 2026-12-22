#include "common.h"

#ifdef VERSION_SCPS_15096
void *func_001E2750(s32 *, s32, char *);
#else
void *func_001E2750(s32 *, s32);                  /* extern */
#endif
extern s32 *D_0063F92C;
extern u8 D_0072BFB4;

#ifdef VERSION_SCPS_15096
void *func_001E96BC(s32 arg0, char **name) {
    char *text = *name;
    text[((s32 *)text)[-3]] = D_0072BFB4;
    char *data = *name;
    return func_001E2750(D_0063F92C, arg0, data);
}
#else
void *func_001E96BC(s32 arg0) {
    return func_001E2750(D_0063F92C, arg0);
}
#endif
