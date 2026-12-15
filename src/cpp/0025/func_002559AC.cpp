#include "common.h"

struct Name {
    u128 a, b;
    Name() { a = 0; b = 0; }
};

extern "C" {
extern u8 D_006354FC;
extern char D_00649548[];
extern Name D_00649650;
int strcmp(const char *, const char *);
char *strncpy(char *, const char *, unsigned int);
void *func_00252E1C(void);
void func_00252C38(void *);
void func_00252BFC(void *, char *);

void func_002559AC(const char *name)
{
    if (D_006354FC)
        return;
    if (strcmp(D_00649548, name) == 0)
        return;
    func_00252C38(func_00252E1C());
    char *s = strncpy(D_00649548, name, 0x80);
    func_00252BFC(func_00252E1C(), s);
    D_00649650 = Name();
}
}
