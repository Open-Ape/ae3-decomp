#include "common.h"

int *__errno(void);

static inline int ioError(void)
{
    *__errno() = 5; /* EIO */
    return -1;
}

int _open(int fd, void *buffer, int count)
{
    return ioError();
}

int newlib_eioStubFirst(void)
{
    return ioError();
}

int newlib_eioStubSecond(void)
{
    return ioError();
}
