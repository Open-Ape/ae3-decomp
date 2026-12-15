#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si v[2];
    Name(const char *);
};

extern char D_006EBBD0[];
extern "C" s32 sprintf(char *, const char *, ...);
extern "C" void *func_002716BC(void);
extern "C" s32 func_003713F8(void *, const Name &);

extern "C" u8 func_0025C450(s32 id)
{
    char buf[0x20];
    sprintf(buf, D_006EBBD0, id);
    void *p = func_002716BC();
    return func_003713F8(p, Name(buf));
}
