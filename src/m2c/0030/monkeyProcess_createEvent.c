#include "common.h"

struct Name;
void *monkeyProcess_createAction(void *, const struct Name *, const struct Name *);
char *monkeyEvent_getType(char *);
char *monkeyEvent_getConfig(char *);

void *monkeyProcess_createEvent(void *arg0, void *arg1) {
    char *temp_s1;

    temp_s1 = monkeyEvent_getType(arg1);
    return monkeyProcess_createAction(arg0, (const struct Name *)temp_s1, (const struct Name *)monkeyEvent_getConfig(arg1));
}
