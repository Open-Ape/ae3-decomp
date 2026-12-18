/* matching device: -fno-elide-constructors loads both name pairs before their stack stores. */
#include "common.h"

/* Layouts inferred from the two virtual calls and the byte copy between them. */
struct Item {
    void (**table)(Item *);
    u8 current, next;
};

struct Owner {
    u8 pad[8];
    Item *item;
    u8 state[1];
};

struct Name { u128 words[2]; };

extern "C" {
extern s32 *D_00649434;
extern const Name D_006F13C0, D_006F13E0;
void func_0015A7C0(void *);
void func_0015A830(void *);
void func_0015A8A0(void *);
void func_0015A910(void *);
void func_0015A9F0(void *);
void *func_0020C3F8(u128 *, u128 *);
void func_002402CC();
void func_0026CC30();
void ***func_00281870();
void func_002819FC(void ***);
void func_002874B4(s32);
void func_00288798();

void *func_0052AEB4(Owner *self)
{
    void *state = self->state;
    func_0015A7C0(state);
    func_0015A9F0(state);
    func_0026CC30();

    Item *item = self->item;
    item->table[3](item);
    Item *updated = self->item;
    updated->current = updated->next;
    updated->table[2](updated);

    func_0015A8A0(state);
    func_00288798();
    func_002402CC();
    func_0015A910(state);
    func_002819FC(func_00281870());
    func_002874B4(D_00649434[2]);
    func_0015A830(state);

    void *result = 0;
    if (!self->item->next) {
        Name first = D_006F13C0, second = D_006F13E0;
        result = func_0020C3F8(second.words, first.words);
    }
    return result;
}
}
