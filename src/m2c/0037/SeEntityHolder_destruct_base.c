#include "common.h"
#include "m2c_macros.h"

void seEntityHolders_remove(void *);
void deque_destruct_base_SeHandle(void *);
void deque_copyIterator_SeHandle(void *, void *);
void *deque_incrementIterator_SeHandle(void *);
void _ZdlPv(void *);
extern M2C_UNK SeEntityHolder_vtable;

/* Second copy of the destructor of the sound list of an object. */
void SeEntityHolder_destruct_base(void *arg0) {
    u8 workspace[0x40] __attribute__((aligned(16)));
    void *member;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &SeEntityHolder_vtable;
    seEntityHolders_remove(arg0);
    member = M2C_FIELD(arg0, void **, 0x30);
    if (member != NULL) {
        deque_copyIterator_SeHandle(workspace, member + 8);
        deque_copyIterator_SeHandle(workspace + 0x10, member + 0x18);
        deque_copyIterator_SeHandle(workspace + 0x20, workspace);
        deque_copyIterator_SeHandle(workspace + 0x30, workspace + 0x10);
        while (M2C_FIELD(workspace, s32 *, 0x20) != M2C_FIELD(workspace, s32 *, 0x30)) {
            deque_incrementIterator_SeHandle(workspace + 0x20);
        }
        deque_destruct_base_SeHandle(member);
        _ZdlPv(member);
    }
}
