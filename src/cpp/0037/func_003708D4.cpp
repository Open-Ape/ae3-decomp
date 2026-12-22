#include "common.h"

extern "C" int snprintf(char *, unsigned int, const char *, ...);
extern "C" char *strcpy(char *, const char *);
extern u8 D_006354D0;

struct B_003708D4 {
    char buffer[8];
    B_003708D4(int, int);
};

B_003708D4::B_003708D4(int a, int b)
{
    if (a && b) {
#ifdef VERSION_SCPS_15096
        /* The older version always shows the numbers in this order. */
        snprintf(buffer, sizeof(buffer), "%d/%d", a, b);
#else
        if (!D_006354D0)
            snprintf(buffer, sizeof(buffer), "%d/%d", a, b);
        else
            snprintf(buffer, sizeof(buffer), "%d/%d", b, a);
#endif
    } else {
        strcpy(buffer, "???");
    }
}
