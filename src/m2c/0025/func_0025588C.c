#include "common.h"

void **func_00252E1C(void);
s32 func_00252B8C(void **, const char *);
s32 snprintf(char *, u32, const char *, ...);
extern char D_00649448[256];
extern const char D_006EB7E0[];
extern const char D_006EB850[], D_006EB860[], D_006EB870[], D_006EB880[], D_006EB890[];

void func_0025588C(void)
{
    char *base = D_00649448;
    const char *format = D_006EB7E0;
    char *path = base + 128;
    void **table = func_00252E1C();

    snprintf(path, 128, format, base, D_006EB850);
    func_00252B8C(table, path);
    snprintf(path, 128, format, base, D_006EB860);
    func_00252B8C(table, path);
    snprintf(path, 128, format, base, D_006EB870);
    func_00252B8C(table, path);
    snprintf(path, 128, format, base, D_006EB880);
    func_00252B8C(table, path);
    snprintf(path, 128, format, base, D_006EB890);
    func_00252B8C(table, path);
}
