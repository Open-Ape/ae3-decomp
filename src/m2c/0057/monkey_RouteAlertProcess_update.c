#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
int monkey_RouteAlertProcess_updateStep(void *arg0, void *arg1, s32 *arg2, s32 arg3);

/* Runs the current step of the route action !alert. */
int monkey_RouteAlertProcess_update(void *arg0, s32 arg1) {
    return monkey_RouteAlertProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);
}
