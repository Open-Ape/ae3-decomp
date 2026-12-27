#include "common.h"
typedef struct { u128 a, b; } Name;
typedef struct { Name name; u8 other[0x50]; } Request;
void luaParam_setNamespace(const char *);
int luaParam_getFlag(Request *);
extern const char D_00714B40[];

/* Tells whether the settings want this sound to start even if it is too far away to be heard. */
int soundFilter_isForced(const Name *key) {
    Request request;
    request.name = *key;
    luaParam_setNamespace(D_00714B40);
    return luaParam_getFlag(&request) != 0;
}
