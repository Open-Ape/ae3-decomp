#include "common.h"

struct Name { u128 a, b; };
extern int D_006B0130;
struct Item {
    int *table;
    bool flag;
    Name name;
    u128 tail;
    Item(const Name &key) : flag(false), name(key) {
        table = &D_006B0130;
    }
};
extern "C" Item *func_0029BFA8(const Name *key) {
    return new Item(*key);
}
