#include "common.h"

extern s32 D_00635544;
extern s32 D_0064942C;

#ifdef VERSION_SCPS_15096
void func_00159B68(void *);
#else
void func_00159B68(s32, void **);
#endif
void func_00159BEC(void);
void func_00159728(char *, char *);
#ifdef VERSION_SCPS_15096
void func_0015B720(void);
#else
void func_0015B720(s32, char **);
#endif
s32 func_003B7DF0(s32);
void func_00253904(void);
void func_00253B98(s32);
s32 func_00253BB0(void);
void func_0015B750(void);
void func_0015993C(void);
void func_00253920(void);
void func_00253B44(void);
void func_00283F08(void);
void func_00159AAC(void);
void func_00101298(void);
void func_00253898(void);
void func_0015B894(void);
void func_0015B834(void);

s32 main(s32 argc, char **argv)
{
#ifdef VERSION_SCPS_15096
    func_00159B68(argv[0]);
#else
    func_00159B68(argc, (void **)argv);
#endif
    func_00159BEC();
    func_00159728(argv[0], argc < 2 ? 0 : argv[1]);
    D_00635544 = 1;
#ifdef VERSION_SCPS_15096
    func_0015B720();
#else
    func_0015B720(argc, argv);
#endif
    D_00635544 = 2;
    do {
        func_003B7DF0(D_0064942C);
        func_00253904();
        func_00253B98(0);
        func_00253B98(9);
        func_00253B98(10);
        func_00253B98(11);
        func_00253B98(12);
        func_00253B98(1);
        func_00253B98(2);
        func_00253B98(3);
        func_00253B98(4);
        func_00253B98(5);
        func_00253B98(6);
        func_00253B98(7);
        func_00253B98(8);
        func_00253B98(13);
        func_00253B98(14);
        func_00253B98(15);
        func_00253B98(16);
        func_00253B98(17);
        func_00253B98(18);
        func_00253BB0();
        func_0015B750();
        func_0015993C();
        func_00253920();
        func_00253B44();
        func_00283F08();
        func_00159AAC();
        func_00101298();
        func_00253898();
        if (D_00635544 == 3) {
            func_0015B894();
            D_00635544 = 2;
        }
    } while (D_00635544 == 2);
    func_0015B834();
    D_00635544 = 0;
    return 0;
}
