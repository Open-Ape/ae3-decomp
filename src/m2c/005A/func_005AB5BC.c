#include "common.h"

typedef struct Body { u8 pad0[0x24C]; f32 height; } Body;
typedef struct Obj { u8 pad0[0x20]; Body *body; } Obj;
typedef struct Params { u8 pad0[0x48]; f32 b; f32 a; } Params;

extern Params *D_00697CF4;
void func_00343FB8(Body *);
void func_003455A4(Body *, f32, f32);
s32 func_0033E6F4(Body *);
s32 func_0033E9CC(Body *);
s32 func_0033F5BC(Body *);

s32 func_005AB5BC(Obj *p)
{
    Body *b = p->body;
    _Bool below;
    s32 r;
    func_00343FB8(b);
    func_003455A4(b, D_00697CF4->a, D_00697CF4->b);
    if (func_0033E6F4(b)) {
        return func_0033E9CC(b);
    }
    below = !(0.0f <= b->height);
    if (below && (r = func_0033F5BC(b)) != 0) {
        return r;
    }
    return 0;
}
