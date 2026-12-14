#include "common.h"
typedef struct { int data; u8 flag; } State;
extern State D_00647B98;
void func_0038BE60(void *, int);
static inline State *get_state(void) {
    if (!D_00647B98.flag) D_00647B98.flag = 1;
    return &D_00647B98;
}
void func_0021FC98(void);
void func_0021F9F4(float);
void func_0021FD3C(void) {
    func_0038BE60(get_state(), (int)func_0021FC98);
    func_0021F9F4(0.0f);
}
