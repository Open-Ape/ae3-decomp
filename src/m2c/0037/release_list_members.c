#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
M2C_UNK seEntityHolders_remove(void *);
M2C_UNK deque_destruct_base_SeHandle(void *);
M2C_UNK deque_copyIterator_SeHandle(void *, void *);
M2C_UNK deque_destroyRange_SeHandle(void *, void *, M2C_UNK);
extern M2C_UNK SeEntityHolder_vtable;

/* Takes the sound list of an object out of the list of all holders and frees its data. */
void SeEntityHolder_destruct(void *arg0) {
    u8 workspace[0x40] __attribute__((aligned(16)));

    void *member;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &SeEntityHolder_vtable;
    seEntityHolders_remove(arg0);
    member = M2C_FIELD(arg0, void **, 0x30);
    if (member != 0) {
        deque_copyIterator_SeHandle(workspace, member + 8);
        deque_copyIterator_SeHandle(workspace + 0x10, member + 0x18);
        deque_copyIterator_SeHandle(workspace + 0x20, workspace);
        deque_copyIterator_SeHandle(workspace + 0x30, workspace + 0x10);
        deque_destroyRange_SeHandle(workspace + 0x20, workspace + 0x30, 0);
        deque_destruct_base_SeHandle(member);
        _ZdlPv(member);
    }
}

/* Destroys the sound list of an object and frees its memory. */
void SeEntityHolder_delete(void *arg0) {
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
        deque_destroyRange_SeHandle(workspace + 0x20, workspace + 0x30, 0);
        deque_destruct_base_SeHandle(member);
        _ZdlPv(member);
    }
    _ZdlPv(arg0);
}
