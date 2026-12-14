#include "common.h"

struct Base { ~Base() {} };
struct State : Base { void *table; };
struct Params { u8 pad[0xDC]; float x, y; };
extern Params *D_006971D8;
extern char D_006B2AE8[];
extern "C" void func_00325A74(void *);

extern "C" void func_00597408(State *self)
{
    self->table = D_006B2AE8;
    if (D_006971D8) {
        D_006971D8->x = 0;
        D_006971D8->y = 0.4f;
    }
    func_00325A74(self);
    self->Base::~Base();
}
