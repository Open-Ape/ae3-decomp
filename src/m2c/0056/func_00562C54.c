#include "common.h"

/* Two 16-byte vectors; layout inferred from the copies. */
typedef struct Pair {
    u128 a;
    u128 b;
} Pair;

extern Pair D_00705830;
extern Pair D_00705850;
extern Pair D_00705870;
extern Pair D_00705890;
extern s32 D_00649910;
s32 func_00316FD0(void);
s32 func_00317140(void);
void func_003104CC(s32, Pair *, Pair *);

/* Picks one of three value pairs by mode and passes it on with a fixed second pair. */
void func_00562C54(s32 *self) {
    Pair arg;
    Pair tmp;

    if (func_00316FD0() == 0) return;
#ifdef VERSION_SCPS_15096
    if (func_00317140() == 1) {
#else
    if (func_00317140() == 2) {
#endif
        tmp = D_00705830;
        arg = tmp;
    } else if (D_00649910 == 0) {
        tmp = D_00705850;
        arg = tmp;
    } else {
        tmp = D_00705870;
        arg = tmp;
    }
    tmp = D_00705890;
    func_003104CC(self[1], &arg, &tmp);
}
