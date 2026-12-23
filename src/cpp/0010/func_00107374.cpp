#include "common.h"

struct Name { u128 first, second; };
extern "C" Name Octaword_fromText(const char *) throw();

struct Item {
    Name name;
    bool active;
    int count;
};

extern "C" void func_00107374(Item *p, const char *s) {
    p->name = Octaword_fromText(s);
    p->count = 0;
    p->active = false;
}
