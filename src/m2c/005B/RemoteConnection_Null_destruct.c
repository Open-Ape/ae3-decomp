#include "common.h"
#include "m2c_macros.h"

void _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(void *, void *);
void _ZNSt11_Deque_baseISsSaISsEED2Ev(void *);
void deque_destroyRange_String(void *, void *, s32);
extern char RemoteConnection_vtable[];

/* Destructor of the connection that is used without a development computer; frees the empty queue of lines. */
void RemoteConnection_Null_destruct(void *arg0) {
    u8 workspace[0x40] __attribute__((aligned(16)));

    M2C_FIELD(arg0, void **, 0) = RemoteConnection_vtable;
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(workspace, (u8 *)arg0 + 0x18);
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(workspace + 0x10, (u8 *)arg0 + 0x28);
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(workspace + 0x20, workspace);
    _ZNSt15_Deque_iteratorISsRSsPSsEC1ERKS2_(workspace + 0x30, workspace + 0x10);
    deque_destroyRange_String(workspace + 0x20, workspace + 0x30, 0);
    _ZNSt11_Deque_baseISsSaISsEED2Ev((u8 *)arg0 + 0x10);
}
