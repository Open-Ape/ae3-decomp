#include "text_letter.h"

void func_001ECE70(void *);
void func_001EF33C(void *);
void func_0041A3B0(void *);
/* matching device: the third argument is an empty object in the definition. */
void func_0046327C(TextVector *, TextVector *, s32);
void func_004632AC(TextVector *, s32);
extern u32 CSpr_vtable[];

/* Destroys and deletes the letter. */
void CSpr_delete(TextLetter *self) {
    void *motion;

    self->table = CSpr_vtable;
    motion = self->motion;
    if (motion != NULL) {
        func_001ECE70(motion);
        func_0041A3B0(motion);
        self->motion = NULL;
    }
    func_0046327C(self->moves.first, self->moves.last, 0);
    func_004632AC(self->moves.first, self->moves.limit - self->moves.first);
    func_001EF33C(self);
    func_0041A3B0(self);
}
