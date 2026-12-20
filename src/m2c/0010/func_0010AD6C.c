#include "common.h"

/* The three subobjects are spaced 0xE0 bytes apart. Each mode selects two 32-byte records. */
typedef int Words __attribute__((vector_size(16)));
typedef struct { Words lo, hi; } Name;
typedef struct {
    s32 mode;
    u8 pad[4];
    void *body;
    u8 padC[4];
    u8 parts[3][0xE0];
} Object;

extern Name D_006B9AE0, D_006B9B00, D_006B9B20, D_006B9B40, D_006B9B60, D_006B9B80;
extern s32 func_00277138(void *, Name *, Name *);
extern void func_0010CD9C(void *);
extern void func_0010CD14(void *);

void func_0010AD6C(Object *self, u8 enabled)
{
    func_0010CD9C(self->parts[2]);
    func_0010CD9C(self->parts[1]);
    func_0010CD9C(self->parts[0]);
    Name a, b;
    if (enabled) {
        switch (self->mode) {
        case 0: {
            func_0010CD14(self->parts[2]);
            Name *pa = &a, *pb = &b;
            *pa = D_006B9AE0;
            *pb = D_006B9B00;
            func_00277138(self->body, &b, &a);
            break;
        }
        case 1: {
            func_0010CD14(self->parts[1]);
            Name *pa = &a, *pb = &b;
            *pb = D_006B9B20;
            *pa = D_006B9B40;
            func_00277138(self->body, &a, &b);
            break;
        }
        case 2: {
            func_0010CD14(self->parts[0]);
            Name *pa = &a, *pb = &b;
            *pb = D_006B9B60;
            *pa = D_006B9B80;
            func_00277138(self->body, &a, &b);
            break;
        }
        }
    }
}
