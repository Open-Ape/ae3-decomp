#include "common.h"

struct Name;
void *func_0030E1DC(void *, const struct Name *, const struct Name *);               /* extern */
char *func_003112A8(char *);                             /* extern */
char *func_003112B4(char *);                             /* extern */

void *func_0030E188(void *arg0, void *arg1) {
    char *temp_s1;

    temp_s1 = func_003112A8(arg1);
    return func_0030E1DC(arg0, (const struct Name *)temp_s1, (const struct Name *)func_003112B4(arg1));
}
