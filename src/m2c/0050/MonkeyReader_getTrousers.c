#include "common.h"

int strcmp(const char *, const char *);
extern const char D_006EBB38[];
extern const char D_006EBB40[];
extern const char D_006EBB48[];
extern const char D_006EBB50[];
extern const char D_006EBB58[];
extern const char D_006EBB60[];
extern const char D_006EBB68[];

int MonkeyReader_getTrousers(void *owner, const char *key)
{
    if (!strcmp(key, D_006EBB38))
        return 0;
    if (!strcmp(key, D_006EBB40))
        return 1;
    if (!strcmp(key, D_006EBB48))
        return 2;
    if (!strcmp(key, D_006EBB50))
        return 3;
    if (!strcmp(key, D_006EBB58))
        return 4;
    if (!strcmp(key, D_006EBB60))
        return 5;
    if (!strcmp(key, D_006EBB68))
        return 6;
    return 7;
}
