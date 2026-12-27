#include "common.h"
#include "m2c_macros.h"

void *malloc_alloc_oom_malloc(s32);
void _ZNSt5dequeISsSaISsEE17_M_reallocate_mapEjb();
void allocator_destruct_base_Char();
void allocator_destruct_Char();
void string_Rep_M_dispose();
void string_constructCopy(void *, const void *);
void *malloc(u32);

/* Allocates a new front block for an outgoing line when there is no room before the first queued string. */
void deque_pushFrontAux_String(void *arg0, const void *value)
{
    u8 sp[0x20] __attribute__((aligned(16)));
    u8 *temp_t5;
    void *var_v0;
    void *temp_s1;
    void *temp_t6;
    void *temp_t7;

    string_constructCopy(sp, value);
    if (((s32) (M2C_FIELD(arg0, void **, 0x14) - M2C_FIELD(arg0, void **, 0)) >> 2) == 0) {
        _ZNSt5dequeISsSaISsEE17_M_reallocate_mapEjb(arg0, 1, 1);
    }
    temp_s1 = M2C_FIELD(arg0, void **, 0x14);
    var_v0 = malloc(0x200);
    if (var_v0 == 0) {
        var_v0 = malloc_alloc_oom_malloc(0x200);
    }
    temp_t7 = M2C_FIELD(arg0, void **, 0x14);
    M2C_FIELD(temp_s1, u8 **, -4) = var_v0;
    {
        /* matching device: stage the value before releasing t5. */
        register u8 *staged asm("t5") = M2C_FIELD(temp_t7, u8 **, -4);
        temp_t5 = staged;
    }
    M2C_FIELD(arg0, void **, 0x14) = (void *) (temp_t7 - 4);
    M2C_FIELD(arg0, u8 **, 0xC) = temp_t5;
    M2C_FIELD(arg0, u8 **, 0x10) = temp_t5 + 0x200;
    temp_t6 = (void *)(temp_t5 + 0x1FC);
    M2C_FIELD(arg0, void **, 8) = temp_t6;
    if (temp_t6 != NULL) {
        string_constructCopy(temp_t6, sp);
    }
    string_Rep_M_dispose(M2C_FIELD(sp, s32 *, 0x0) - 0xC, (sp + 0x10));
    allocator_destruct_Char((sp + 0x10));
    allocator_destruct_base_Char(sp);
}
