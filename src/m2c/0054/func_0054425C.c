#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct { u8 pad[8]; void *task; s32 step; u8 active; } State;
extern const Name D_006F9580, D_006F95A0;

void func_002C5D6C(void *);
void func_00288798(void);
void *func_002716BC(void);
void *func_003714A0(Name *, void *, const Name *);
void *func_0020C378(Name *, Name *);
void *func_002EB3C4(void);

void *func_0054425C(State *self)
{
    Name first, second, key;
    if (!self->step) {
        self->step = 1;
    } else if (self->step == 1) {
        func_002C5D6C(self->task);
        func_00288798();
    } else if (self->step == 2) {
        if (self->active) {
            void *owner = func_002716BC();
            second = D_006F9580;
            /* matching device: preserve argument preparation order. */
            register void *object asm("a1") = owner;
            const Name *name = &second;
            __asm__("" : "+r"(object), "+r"(name));
            func_003714A0(&first, object, name);
            key = D_006F95A0;
            func_003714A0(&second, owner, &key);
            return func_0020C378(&second, &first);
        }
        return func_002EB3C4();
    }
    return 0;
}
