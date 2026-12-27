#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_Alloc_hider_destruct(void *);
M2C_UNK _ZNSt6vectorISsSaISsEED1Ev(void *);
M2C_UNK allocator_destruct_Char(void *);
M2C_UNK string_Rep_M_dispose(void *, void *);
M2C_UNK string_destruct(void *);
extern M2C_UNK RemoteCommand_vtable;
void _ZdlPv(void *);

static inline __attribute__((always_inline)) void release_object(void *object) {
    u8 scratch[0x10];
    void *self;
    void *member;

    self = object;
    M2C_FIELD(self, M2C_UNK **, 0) = &RemoteCommand_vtable;
    member = self + 4;
    string_destruct(object + 0x18);
    string_destruct(self + 0x14);
    _ZNSt6vectorISsSaISsEED1Ev(self + 8);
    string_Rep_M_dispose(M2C_FIELD(self, u8 **, 4) - 0xC, scratch);
    allocator_destruct_Char(scratch);
    string_Alloc_hider_destruct(member);
    _ZdlPv(object);
}

/* Destructor of the console command help that also gives its memory back. */
void RemoteCommand_Help_delete(void *object)
{
    release_object(object);
}

/* Destructor of the console command reset that also gives its memory back. */
void RemoteCommand_Reset_delete(void *object)
{
    release_object(object);
}

/* Destructor of the console command texdb that also gives its memory back. */
void RemoteCommand_TexDb_delete(void *object)
{
    release_object(object);
}

/* Destructor of the console command ls that also gives its memory back. */
void RemoteCommand_List_delete(void *object)
{
    release_object(object);
}

/* Destructor of the console command for wrong input that also gives its memory back. */
void RemoteCommand_UnknownCommand_delete(void *object)
{
    release_object(object);
}
