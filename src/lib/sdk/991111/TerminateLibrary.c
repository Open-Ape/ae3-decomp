#include "common.h"

void InitTLB(void);

void TerminateLibrary(void)
{
    InitTLB();
}
