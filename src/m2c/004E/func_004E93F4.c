#include "common.h"

typedef struct {
    void *vtable;
    u8 active;
    s32 index;
    s32 xC;
} Named004E93F4;

extern char D_006AE430[];
extern char *D_00647BD8[];
int strcmp(const char *, const char *);

/* Construct the object and look up the index of name in the null-terminated name table. */
void func_004E93F4(Named004E93F4 *self, const char *name) {
    s32 i;
    self->vtable = D_006AE430;
    self->active = 0;
    self->xC = 0;
    self->index = -1;
    for (i = 0; D_00647BD8[i] != 0; i++) {
        if (strcmp(D_00647BD8[i], name) == 0) {
            self->index = i;
            return;
        }
    }
}
