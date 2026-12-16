#include "common.h"

struct String { char *data; };
struct Queue {
    s32 pad[2];
    String *first, *start, *limit;
    s32 pad2;
    String *end;
};

extern "C" {
String *func_00627718(String *, const String &);
void func_006271F8(String *);
void func_004A016C(Queue *);
extern Queue D_0063D840;
extern String D_0063D868;
extern u8 D_0072BFB4;
}

extern "C" char *func_0016F2D4()
{
    if (D_0063D840.end == D_0063D840.first)
        return 0;
    func_00627718(&D_0063D868, *D_0063D840.first);
    if (D_0063D840.first != D_0063D840.limit - 1) {
        func_006271F8(D_0063D840.first);
        ++D_0063D840.first;
    } else {
        func_004A016C(&D_0063D840);
    }
    char *p = D_0063D868.data;
    p[((s32 *)p)[-3]] = D_0072BFB4;
    return D_0063D868.data;
}
