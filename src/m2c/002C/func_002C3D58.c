#include "common.h"

typedef struct {
    u128 a, b;
} Name;

typedef struct {
    u8 pad[8];
    void *a;
    u8 pad0C[0x28 - 0x0C];
    void *b;
} Obj;

extern const Name D_006FA1C0;
void func_002C3AE8(void *);
void func_002C3B78(void *);
void *func_002716BC(void);
void *func_003714A0(Name *, void *, Name *);

void func_002C3D58(Obj *self) {
    Name out;
    Name name;
    void *owner;
    func_002C3AE8(self->a);
    func_002C3B78(self->b);
    owner = func_002716BC();
    name = D_006FA1C0;
    func_003714A0(&out, owner, &name);
}
