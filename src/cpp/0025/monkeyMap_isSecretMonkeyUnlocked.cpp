#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si v[2];
    Name(const char *);
};

extern char D_006EBBD0[];
extern "C" s32 sprintf(char *, const char *, ...);
extern "C" void *getGameValues(void);
extern "C" s32 Variables_getNumber(void *, const Name &);

/* Says whether a password has made the secret monkey with this number appear. */
extern "C" u8 monkeyMap_isSecretMonkeyUnlocked(s32 id)
{
    char buf[0x20];
    sprintf(buf, D_006EBBD0, id);
    void *p = getGameValues();
    return Variables_getNumber(p, Name(buf));
}
