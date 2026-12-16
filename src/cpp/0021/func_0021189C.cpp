#include "common.h"

struct Name;
extern "C" void func_0035AB88(Name *, const char *) throw();

struct Name {
    u128 first, second;
    Name() {}
    Name(const char *s) : first(0), second(0) { func_0035AB88(this, s); }
};
struct Key {
    Name n;
    Key(const char *s)
    {
        Name source;
        source.first = 0;
        source.second = 0;
        n.first = 0;
        n.second = 0;
        func_0035AB88(&source, s);
        n = source;
    }
};
extern "C" void *func_0037190C(Key);

extern "C" void func_0021189C(void *self, const char *s)
{
    func_0037190C(Key(s));
}
