/* matching device: -fno-exceptions -fforce-addr -mno-check-zero-division -finline-limit=200. The lower limit keeps
   the allocator call out of line. */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <deque>

// The retail value occupies one word. Its pointee type is unknown.
struct DequeValue005C1AFC;

namespace std {
typedef deque<DequeValue005C1AFC*> ValueDeque;

// Same label as in deque_push_front.cpp. The body is the library's own, written as a specialization so that the
// label can be attached.
template<> void ValueDeque::_M_push_front_aux(DequeValue005C1AFC* const&) __asm__("deque_pushFrontAux_DamageRecord");

template<> void ValueDeque::_M_push_front_aux(DequeValue005C1AFC* const& value)
{
    value_type copy = value;
    _M_reserve_map_at_front();
    *(_M_start._M_node - 1) = _M_allocate_node();
    try {
        _M_start._M_set_node(_M_start._M_node - 1);
        _M_start._M_cur = _M_start._M_last - 1;
        _Construct(_M_start._M_cur, copy);
    } catch (...) {
        ++_M_start;
        _M_deallocate_node(*(_M_start._M_node - 1));
        __throw_exception_again;
    }
}
}
