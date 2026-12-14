#include "common.h"
typedef struct { u128 a, b; } Name;
typedef struct { Name name; u8 other[0x50]; } Request;
void func_0037C0D8(const char *);
int func_0037BBAC(Request *);
extern const char D_00714B40[];

int func_00366BB8(const Name *key) {
    Request request;
    request.name = *key;
    func_0037C0D8(D_00714B40);
    return func_0037BBAC(&request) != 0;
}
