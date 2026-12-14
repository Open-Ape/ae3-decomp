#include "common.h"
struct Global {int x,y,count; void *text;};
extern "C" {
extern Global D_00772900;
extern char D_006AD780[], D_006AD6C0[];
int func_003705AC();
void func_001EF084(void *, int);
void func_00626F38(char *, int, void *);
void func_00626C70(void *);
}
struct B_001F0DE8 {
    void *vt;
    u8 pad[16];
    void *text;
    int a,b,x,y;
    void *p;
    int c;
    B_001F0DE8();
};

B_001F0DE8::B_001F0DE8()
{
    func_001EF084(this, func_003705AC());
    vt = D_006AD780;
    ++D_00772900.count;
    int alloc;
    func_00626F38((char *)&text, (int)&D_00772900.text, &alloc);
    func_00626C70(&alloc);
    vt = D_006AD6C0;
    a = 0;
    b = 0;
    x = 100;
    y = 100;
    c = 0;
    p = ::operator new(1);
}
