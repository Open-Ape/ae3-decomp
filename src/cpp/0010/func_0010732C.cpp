#include "common.h"

struct Name { u128 first, second; };
extern "C" Name func_0035AB88(const char *) throw();

extern char D_006B9938[];

struct Item {
    Name name;
    bool active;
    int count;
};

extern "C" void func_0010732C(Item *p) {
    p->name = func_0035AB88(D_006B9938);
    p->count = 0;
    p->active = false;
}
