#include "common.h"

struct Name {
    u128 first, second;
};
struct Key {
    u128 first, second;
    Key(const Name &n) : first(n.first), second(n.second) {}
};
extern "C" Name func_0035AB88(const char *) throw();
extern "C" void func_003767F8(Key);

extern "C" void func_002115B0(void *self, const char *s)
{
    func_003767F8(func_0035AB88(s));
}
