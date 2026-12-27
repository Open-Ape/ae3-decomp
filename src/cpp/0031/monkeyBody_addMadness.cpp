#include "common.h"

struct T_310624 { u8 pad[0x354]; f32 f354; };
struct S_310624 { u8 pad[8]; T_310624 *f8; u8 pad2[0x40]; f32 f4C; };

extern "C" f32 monkeyBody_addMadness(S_310624 *p, f32 t) {
    return p->f4C = (p->f4C + t) <? (p->f8->f354 * 3.0f);
}
