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

/* func_00317140 answers this while the first of its two objects (D_00696CA0) is set. The Japanese version only
   distinguishes 0 and 1, the later versions 0, 1 and 2. */
#ifdef VERSION_SCPS_15096
#define FIRST_OBJECT 1
#else
#define FIRST_OBJECT 2
#endif

/* Picks one of three value pairs by mode and passes it on with a fixed second pair. */
void func_00562C54(s32 *self) {
    Pair arg;
    Pair tmp;

    if (func_00316FD0() == 0) return;
    if (func_00317140() == FIRST_OBJECT) {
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
