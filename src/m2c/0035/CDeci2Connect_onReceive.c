#include "common.h"
#include "m2c_macros.h"
void *deque_decrementIterator_String(void *);
void deque_popBack_String(void *);
char *strcpy(char *, const char *);
extern u8 D_0072BFB4;

/* Copies the last received command line into the buffer of the caller and removes it from the queue; returns 0 if
 * there is none. */
s32 CDeci2Connect_onReceive(void *arg0, char *arg1) {
    u8 sp[0x10] __attribute__((aligned(16)));
    char *var_s0;
    s32 var_v0;
    /* matching device: keep the iterator slot in t4 across both loads. */
    register void **temp_t4 asm("t4");
    void *temp_t7;
    void *var_s1;

    var_v0 = 0;
    var_s0 = arg1;
    temp_t4 = M2C_FIELD(arg0, void ***, 0x28);
    var_s1 = arg0 + 0x10;
    if (temp_t4 != M2C_FIELD(arg0, void ***, 0x18)) {
        M2C_FIELD(sp, void ***, 0x0) = temp_t4;
        M2C_FIELD(sp, s32 *, 0x4) = M2C_FIELD(arg0, s32 *, 0x2C);
        M2C_FIELD(sp, s32 *, 0x8) = M2C_FIELD(arg0, s32 *, 0x30);
        M2C_FIELD(sp, s32 *, 0xC) = M2C_FIELD(arg0, s32 *, 0x34);
        deque_decrementIterator_String(sp);
        temp_t4 = M2C_FIELD(sp, void ***, 0);
        __asm__("" : "+r"(temp_t4));
        temp_t7 = *temp_t4;
        *(u8 *)(temp_t7 + M2C_FIELD(temp_t7, s32 *, -0xC)) = D_0072BFB4;
        strcpy(var_s0, *temp_t4);
        deque_popBack_String(var_s1);
        var_v0 = 1;
    }
    return var_v0;
}
