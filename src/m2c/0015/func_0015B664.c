#include "common.h"

typedef struct {
    s128 a;
    s128 b;
} Blk32;

extern s32 D_00635530;
extern Blk32 D_006CD2B0;
extern s32 D_006CD2A8;
void func_0015A59C(void *);
void func_0026CB18(void);
void func_00202CA8(void);
void func_00315FA4(void);
void func_0025C5BC(void);
void func_00246D68(void);
void func_00189F98(void);
void func_00208E28(void);
void func_0028FCA4(void);
void func_00290DBC(void);
void func_003631CC(void);
void func_001E93E4(void);
void func_001E9F78(Blk32 *);
void func_00168534(void *);
void func_00165480(void);
void func_00255CE8(void);
void func_002556D0(void);
void func_002555F8(void);

void func_0015B664(void) {
#ifndef VERSION_SCPS_15096
    Blk32 tmp;
#endif
    func_0015A59C(&D_00635530);
    func_0026CB18();
    func_00202CA8();
    func_00315FA4();
    func_0025C5BC();
    func_00246D68();
    func_00189F98();
    func_00208E28();
    func_0028FCA4();
    func_00290DBC();
    func_003631CC();
#ifdef VERSION_SCPS_15096
    func_001E93E4();
#else
    tmp = D_006CD2B0;
    func_001E9F78(&tmp);
#endif
    func_00168534(&D_006CD2A8);
    func_00165480();
    func_00255CE8();
    func_002556D0();
    func_002555F8();
}
