#include "common.h"

typedef struct {
    u8 data[0x20];
} Request;

extern u8 D_006E0AB8[];
void script_getName(Request *, s32, s32, void *, s32);
void *MGSMetalEntity_create(Request *);

void script_new_ent_MGSMetal(s32 id) {
    Request req;
    script_getName(&req, id, 2, D_006E0AB8, 0);
    MGSMetalEntity_create(&req);
}
