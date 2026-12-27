#include <list>

// The retail value occupies one word. Its pointee type is unknown.
struct ListValue005DBBF8;

namespace std {
typedef list<ListValue005DBBF8*> ValueList;

template<> ValueList::iterator ValueList::erase(ValueList::iterator) __asm__("list_erase_ForceTouch");
template void ValueList::unique();
}
