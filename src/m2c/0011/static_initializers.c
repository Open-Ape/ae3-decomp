extern char D_0072DCD8[];
extern void func_0010FDB4(void *);

void func_00110D2C(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0)
        func_0010FDB4(D_0072DCD8);
}

extern char D_0063DD10[];
extern void func_004C28F8(void *);

void func_0018B3A8(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0)
        func_004C28F8(D_0063DD10);
}

extern char D_00647998[];
extern void func_004DCD78(void *);

void func_0020ACAC(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0)
        func_004DCD78(D_00647998);
}

extern char D_00649910[];
extern void func_0026FA04(void *);

void func_00271D14(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0)
        func_0026FA04(D_00649910);
}

extern char D_006970F0[];
extern void func_00237D48(void *);

void func_00326414(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0)
        func_00237D48(D_006970F0);
}

extern char D_00697C40[];
extern void func_00441F40(void *);

void func_003502A4(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0)
        func_00441F40(D_00697C40);
}

extern char D_00698E48[];
#ifdef VERSION_SCPS_15096
extern void func_0036F380(void *, unsigned);
#else
extern void func_0036F380(void *);
#endif

void func_0036F5A4(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0)
#ifdef VERSION_SCPS_15096
        func_0036F380(D_00698E48, 0x1571);
#else
        func_0036F380(D_00698E48);
#endif
}

extern char D_00699D70[];
extern void func_0039117C(void *);

void func_00391148(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        func_0039117C(D_00699D70);
        __asm__ volatile ("" ::: "memory");
    }
}
