#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZNSt15_Deque_iteratorISsRSsPSsEC1Ev(void *);
M2C_UNK _ZNSt11_Deque_baseISsSaISsEE17_M_initialize_mapEj(void *, M2C_UNK);

/* Makes an empty queue of strings; used for the texts that the connection has to send. */
void deque_construct_String(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    _ZNSt15_Deque_iteratorISsRSsPSsEC1Ev(arg0 + 8);
    _ZNSt15_Deque_iteratorISsRSsPSsEC1Ev(arg0 + 0x18);
    _ZNSt11_Deque_baseISsSaISsEE17_M_initialize_mapEj(arg0, 0);
}
