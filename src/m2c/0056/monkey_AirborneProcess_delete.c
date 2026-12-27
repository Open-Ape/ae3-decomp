#include "common.h"
#include "m2c_macros.h"

s32 EntityHandle_isValid(void *);
int EntityHandle_get(void *);
void _ZdlPv(void *);
void EntityHandle_destruct(void *);
extern char monkey_AirborneProcess_vtable[];
extern char monkey_Process_vtable[];

static inline u8 IsIdle(void *h) {
    return M2C_FIELD((void *)EntityHandle_get(h), u32 *, 0x4C) < 2;
}

/* Destroys the behaviour of a monkey that arrives in the air and frees the memory. */
void monkey_AirborneProcess_delete(void *arg0) {
    void **temp_t7;
    void *temp_s0;

    M2C_FIELD(arg0, void **, 0) = monkey_AirborneProcess_vtable;
    temp_s0 = (u8 *)arg0 + 0x30;
    if (EntityHandle_isValid(temp_s0) != 0 && IsIdle(temp_s0)) {
        temp_t7 = M2C_FIELD(arg0, void ***, 0x38);
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    EntityHandle_destruct(temp_s0);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, void **, 0) = monkey_Process_vtable;
    _ZdlPv(arg0);
}
