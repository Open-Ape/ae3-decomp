#include <list>

// The retail value occupies one word. Its pointee type is unknown.
struct ListValue005DBBF8;

namespace std {
typedef list<ListValue005DBBF8*> ValueList;

template<> ValueList::iterator ValueList::erase(ValueList::iterator) __asm__("func_005DBD3C");
template void ValueList::unique();
}
