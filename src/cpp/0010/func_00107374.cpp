#include "common.h"

struct Name { u128 first, second; };
extern "C" Name func_0035AB88(const char *) throw();

struct Item {
    Name name;
    bool active;
    int count;
};

extern "C" void func_00107374(Item *p, const char *s) {
    p->name = func_0035AB88(s);
    p->count = 0;
    p->active = false;
}
