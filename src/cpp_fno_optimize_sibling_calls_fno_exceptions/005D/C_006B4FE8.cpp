#include "common.h"
#include "m2c_macros.h"

/* matching device: -fno-optimize-sibling-calls retains the deleting destructor epilogue. */
struct List;
/* matching device: -fno-exceptions omits the cleanup path for the indirect call. */
extern "C" {
void func_00378B88(void **) throw();
void func_005DBCD8(List *) throw();
void func_005DBF40(u8 *, u8 *, s32) throw();
void func_005DBF84(s32, s32) throw();
void func_005DBFA4(s32, s32) throw();
void func_005DBFC4(s32, s32) throw();
void *memmove(void *, const void *, u32) throw();
extern M2C_UNK D_006A2E98;
}

struct C_006B4FE8 {
    virtual void key();
    virtual ~C_006B4FE8() throw();
    u8 rest[0x114];
};

C_006B4FE8::~C_006B4FE8() throw()
{
    void *arg0 = this;
    void ****sp0; /* matching device: keep iterator in the caller stack frame. */
    s32 temp_s1;
    s32 temp_t7;
    void ****temp_s0_2;
    void ****temp_t6;
    void ****temp_t7_2;
    /* matching device: keep var_t7 in t7 across its uses. */
    register void ****var_t7 asm("t7");
    void ***temp_s0;
    void ***temp_s0_3;
    void **temp_a0;

    temp_s0 = M2C_FIELD(arg0, void ****, 0x108);
    if (temp_s0 != NULL) {
        func_00378B88((void **)temp_s0);
        ::operator delete(temp_s0);
    }
    temp_t6 = M2C_FIELD(arg0, void *****, 0x5C);
    sp0 = temp_t6;
    if (temp_t6 != M2C_FIELD(arg0, void *****, 0x60)) {
        var_t7 = temp_t6;
        do {
            /* matching device: spill the current iterator across operator delete. */
            __asm__ volatile("" : "+m"(sp0));
            ::operator delete(*var_t7);
            var_t7 = sp0 + 1;
            sp0 = var_t7;
        } while (var_t7 != M2C_FIELD(arg0, void *****, 0x60));
    }
    temp_s0_2 = M2C_FIELD(arg0, void *****, 0x5C);
    temp_s1 = M2C_FIELD(arg0, s32 *, 0x60);
    memmove(temp_s0_2, (const void *)temp_s1, 0);
    temp_s0_3 = M2C_FIELD(arg0, void ****, 0x104);
    M2C_FIELD(arg0, s32 *, 0x60) = (s32) (M2C_FIELD(arg0, s32 *, 0x60) - (((s32) ((s32)temp_s1 - (s32)temp_s0_2) >> 2) * 4));
    if (temp_s0_3 != NULL) {
        temp_a0 = *temp_s0_3;
        if (temp_a0 != NULL) {
            M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
        }
        ::operator delete(temp_s0_3);
    }
    func_005DBF40(M2C_FIELD(arg0, u8 **, 0x10C), M2C_FIELD(arg0, u8 **, 0x110), 0);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x10C);
    func_005DBF84(temp_t7, (s32) ((s32)M2C_FIELD(arg0, s32 *, 0x114) - (s32)temp_t7) >> 5);
    func_005DBCD8((List *)((u8 *)arg0 + 0x68));
    func_005DBFA4(M2C_FIELD(arg0, s32 *, 0x68), 1);
    temp_t7_2 = M2C_FIELD(arg0, void *****, 0x5C);
    func_005DBFC4((s32)temp_t7_2, (s32) ((s32)M2C_FIELD(arg0, s32 *, 0x64) - (s32)temp_t7_2) >> 2);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
}
