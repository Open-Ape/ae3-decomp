#include "common.h"
#include "m2c_macros.h"

void func_0031C390(s32 *, s32);
void func_00332800(void *);
void func_00332850(void *);
extern s32 D_00697CF0;
extern s32 *D_00697CF8;

static inline u8 Valid(u32 n)
{
    return n < 14;
}

void func_00323A38(void *self, u32 index)
{
    if (Valid(index)) {
        void **items = M2C_FIELD(self, void ***, 0xC);
        u32 old = M2C_FIELD(self, u32 *, 0x10);
        void *next = items[index];
        if (Valid(old)) {
            void *prev = items[old];
            void *state;
            func_0031C390(D_00697CF8, D_00697CF0);
            func_00332850(prev);
            state = M2C_FIELD(M2C_FIELD(self, void **, 4), void **, 0x41C);
            M2C_FIELD(state, s32 *, 0xD8) = 0;
            /* matching device: keep the first reset ahead of the byte flags. */
            asm("" : "+r"(state) : : "memory");
            M2C_FIELD(state, u8 *, 0x89) = 0;
            M2C_FIELD(state, u8 *, 0x88) = 0;
            M2C_FIELD(state, s32 *, 0xE0) = 0;
            M2C_FIELD(state, u8 *, 0x8A) = 1;
        }
        M2C_FIELD(self, u32 *, 0x10) = index;
        func_00332800(next);
    }
}
