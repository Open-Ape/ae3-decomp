#include "common.h"

s32 func_003FCA28(s32);

/* "st == 1" (not plain st) keeps the else arm two insns until combine, so the
   if-conversion runs late and leaves the retail "xori v1,v1,0; movz". */
s32 func_003CEE78(s32 arg0) {
    s32 v = func_003FCA28(arg0);
    s32 su = (v == 3 || v == 4);
    s32 st = (v == 1 || v == 2);

    return su ? 2 : st == 1;
}
