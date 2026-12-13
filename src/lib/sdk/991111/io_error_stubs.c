#include "common.h"

int *__errno(void);

static inline int ioError(void)
{
    *__errno() = 5; /* EIO */
    return -1;
}

int func_004361A0(int fd, void *buffer, int count)
{
    return ioError();
}

int func_004362E0(void)
{
    return ioError();
}

int func_00436308(void)
{
    return ioError();
}
