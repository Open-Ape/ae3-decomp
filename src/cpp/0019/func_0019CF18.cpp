#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
};
struct Matrix { s128 row[4]; };
struct Owner {
    void *model;
    u8 pad[0x10 - 4];
    Matrix matrix;
    u8 tail[0xE4 - 0x50];
    s32 index;
};
extern "C" s32 func_00276380(void *, const Name &, s32);
extern "C" Matrix *func_002764AC(void *);

extern "C" void func_0019CF18(Owner *self, const char *name)
{
    if (self->model) {
        self->index = func_00276380(self->model, Name(name), 0);
        if (self->index < 0)
            self->model = 0;
        else {
            Matrix *base = func_002764AC(self->model);
            self->matrix = base[self->index];
        }
    }
}
