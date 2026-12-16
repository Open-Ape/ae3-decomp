/* matching device: -O2 -G0 -fno-sched-interblock for instruction scheduling and register allocation. */
#include "quadword_pair.h"
#include "m2c_macros.h"

void func_001EAB00(s32);
void *func_0020C378(void *, void *);
s32 **func_0021AF24(void);
void func_0026F184(void);
void func_00288798(void);
void func_002C5D6C(s32);
void func_002EB444(void);
extern const QuadwordPair D_006F9870;
extern const QuadwordPair D_006F9890;

void *func_00544C08(void *arg0)
{
    QuadwordPair keys[2];
    s32 mode = M2C_FIELD(arg0, s32 *, 0x10);
    void *result;
    if (mode == 1) {
        result = func_0021AF24();
    } else if (mode == 2) {
        func_002EB444();
        func_001EAB00(3);
        keys[0] = D_006F9870;
        keys[1].words[0] = D_006F9890.words[0];
        keys[1].words[1] = D_006F9890.words[1];
        result = func_0020C378(&keys[1], &keys[0]);
    } else {
        func_0026F184();
        func_002C5D6C(M2C_FIELD(arg0, s32 *, 8));
        func_00288798();
        result = NULL;
    }
    return result;
}
