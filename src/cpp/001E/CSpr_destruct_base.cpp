#include "text_letter.h"

extern "C" {
extern char CSpr_vtable[];
void func_0046327C(TextVector *, TextVector *, int) throw();
void func_004632AC(TextVector *, int) throw();
void func_001ECE70(void *) throw();
void _ZdlPv(void *) throw();
void func_001EF33C(void *) throw();
}

/* The part of the class before the members of the letter. */
struct Base : TextLetter {
    ~Base() { func_001EF33C(this); }
};

struct Letter : Base {
    ~Letter() {
        table = CSpr_vtable;
        void *p = motion;
        if (p) {
            func_001ECE70(p);
            _ZdlPv(p);
            motion = 0;
        }
        func_0046327C(moves.first, moves.last, 0);
        func_004632AC(moves.first, moves.limit - moves.first);
    }
};

extern "C" void CSpr_destruct_base(Letter *self) {
    self->~Letter();
}
