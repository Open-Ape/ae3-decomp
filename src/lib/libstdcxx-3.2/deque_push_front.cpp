#include <deque>

// The retail value occupies one word. Its pointee type is unknown.
struct DequeValue005C1AFC;

namespace std {
typedef deque<DequeValue005C1AFC*> ValueDeque;

template<> void ValueDeque::_M_push_front_aux(DequeValue005C1AFC* const&) __asm__("deque_pushFrontAux_DamageRecord");
template void ValueDeque::push_front(DequeValue005C1AFC* const&);
}
