#include "common.h"

unsigned char *D_0072C618;
void func_003FB818(void);
void func_003FBC70(void);

void func_003FAA98(void) {
    switch (D_0072C618[1]) {
    case 0:
        func_003FB818();
        break;
    case 0x7E:
        break;
    case 0x7F:
        func_003FBC70();
        break;
    }
}
