/* matching device: -fno-exceptions -fforce-addr -finline-limit=200. The lower limit keeps the pair's copy
   constructor out of line, as in the retail tree code; the pair has no division, so -mno-check-zero-division
   changes nothing here. */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <string>
#include <utility>
#include <bits/stl_construct.h>

namespace std {
typedef pair<const unsigned, string> NameEntry;

// The implicit copy constructor cannot be instantiated by itself; this small helper refers to it.
template void _Construct(NameEntry*, const NameEntry&);
}
