#include "common.h"

typedef struct {
    u8 data[0x20];
} Request;

extern u8 D_006E0AB8[];
void func_0020D70C(Request *, s32, s32, void *, s32);
void *func_002C9E3C(Request *);

void func_00213E70(s32 id) {
    Request req;
    func_0020D70C(&req, id, 2, D_006E0AB8, 0);
    func_002C9E3C(&req);
}
