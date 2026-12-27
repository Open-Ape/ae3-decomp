#include "common.h"
#include "m2c_macros.h"

void NameMap_destruct();
M2C_UNK NameMap_clear();
M2C_UNK NameMap_forEachWithDestroyer();
M2C_UNK MonkeyMapDestroyer_construct();
M2C_UNK MonkeyMapDestroyer_destruct();
extern M2C_UNK D_0072D458;

/* Frees the map of monkeys and stages when the program ends. */
void monkeyMap_destroyMap(void) {
    u8 sp[0x10];
    MonkeyMapDestroyer_construct(sp);
    NameMap_forEachWithDestroyer(&D_0072D458, sp);
    MonkeyMapDestroyer_destruct(sp);
    NameMap_clear(&D_0072D458);
    NameMap_destruct(&D_0072D458);
}
