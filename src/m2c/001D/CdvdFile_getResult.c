#include "common.h"

/* Gives the result of a request; here the number of the request already is the result, a size or an error below 0. */
s32 CdvdFile_getResult(s32 arg0, s32 *arg1, s32 **arg2) {
    *arg2 = arg1;
    return 1;
}
