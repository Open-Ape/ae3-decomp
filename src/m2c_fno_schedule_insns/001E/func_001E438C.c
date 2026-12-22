/* matching device: -fno-schedule-insns keeps the two string assignments in order. */
#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_001E5FCC(void *, s32, f32);
s32 func_001E7B80();
u32 func_001E7C40();
s32 func_001E7C60();
void func_001EE694(void);
void func_001EF084();
s32 **func_003704E8();
void func_00370560();
int func_003705AC(void);
s32 func_004CA8B0();
void func_004CAF28(void *, void *, void *);
void func_00626C68(void *);
void func_00626C70(void *);
void func_00626D48(void *, void *);
void func_00627128(void *, const char *, void *);
void *func_00627718();
void *func_00627C48();
extern s32 D_006AD5E0;
extern s32 D_006DB830;

#ifdef VERSION_SCPS_15096
void func_001E438C(void *arg0, const char *arg1, const char *arg2, void *arg3) {
    /* matching device: give the string and each allocator their own quadword. */
    u8 sp[16] __attribute__((aligned(16)));
    s32 *a[4] __attribute__((aligned(16)));
    s32 *b[4] __attribute__((aligned(16)));
    s32 **allocation;
    /* matching device: keep the current pointer in s0 across both assignments. */
    register s32 **current asm("s0");
    s32 **stringField;
    s32 **scratch;
    s32 **allocator;
    const char *firstName;
    /* matching device: hold the context in s6 for both model calls. */
    register void *context asm("s6");
    const char *secondName;
    void *self;

    firstName = arg1;
    context = arg3;
    secondName = arg2;
    self = arg0;
    scratch = b;
    allocator = a;
    func_001EF084(self, func_003705AC());
    M2C_FIELD(self, s32 *, 0x14) = 0;
    M2C_FIELD(self, s32 **, 0) = &D_006AD5E0;
    allocation = _Znwj(0x290);
    current = allocation;
    /* matching device: preserve argument setup in the delay slot. */
    asm("" : "+r"(allocation), "+r"(context) : "r"(current));
    func_004CAF28(allocation, self, context);
    stringField = current + 1;
    M2C_FIELD(self, s32 ***, 0x18) = current;
    {
        /* matching device: set up the allocator and name before the stack address. */
        register void *alloc asm("a2") = allocator;
        register const char *name asm("a1") = firstName;
        register void *dst asm("a0") = sp;
        asm("" : "+r"(alloc), "+r"(name), "+r"(dst));
        func_00627128(dst, name, alloc);
    }
    func_00627718(stringField, sp);
    func_00626D48(M2C_FIELD(sp, u8 **, 0) - 0xC, scratch);
    func_00626C70(scratch);
    func_00626C68(sp);
    current = M2C_FIELD(self, s32 ***, 0x18);
    {
        /* matching device: set up the allocator and name before the stack address. */
        register void *alloc asm("a2") = scratch;
        register const char *name asm("a1") = secondName;
        register void *dst asm("a0") = sp;
        asm("" : "+r"(alloc), "+r"(name), "+r"(dst));
        func_00627128(dst, name, alloc);
    }
    /* matching device: compute the second field address after construction. */
    asm volatile("" ::: "memory");
    current += 2;
    asm("" : "+r"(current));
    {
        /* matching device: pass the field address before the local string. */
        register s32 **dst asm("a0") = current;
        asm volatile("" : "+r"(dst));
        register void *text asm("a1") = sp;
        asm("" : "+r"(dst), "+r"(text));
        func_00627718(dst, text);
    }
    func_00626D48(M2C_FIELD(sp, u8 **, 0) - 0xC, allocator);
    func_00626C70(allocator);
    func_00626C68(sp);
    func_004CA8B0(M2C_FIELD(self, s32 ***, 0x18) + 0x38, context);
    s32 **model = M2C_FIELD(self, s32 ***, 0x18);
    if (M2C_FIELD(model, s32 *, 0x144) == 3) {
        s32 **field = model + 2;
        func_00370560(M2C_FIELD(model, s32 ***, 0x148), &D_006DB830);
        current = func_003704E8(M2C_FIELD(model, s32 ***, 0x148));
        M2C_FIELD(model, s32 *, 0xB8) = func_001E7B80(current, func_00627C48(field));
        current = func_003704E8(M2C_FIELD(model, s32 ***, 0x148));
        M2C_FIELD(model, s32 *, 0xBC) = func_001E7C60(current, func_00627C48(field), 0);
        current = func_003704E8(M2C_FIELD(model, s32 ***, 0x148));
        M2C_FIELD(model, s32 *, 0xC0) = func_001E7C40(current, func_00627C48(field));
    }
    func_001EE694();
}
#else
void func_001E438C(void *arg0, const char *arg1, const char *arg2, void *arg3) {
    u8 sp[0x30] __attribute__((aligned(16)));
    s32 **allocation;
    /* matching device: keep this pointer in s0 across calls. */
    register s32 **current asm("s0");
    /* matching device: keep this pointer in s1 across calls. */
    register s32 **stringField asm("s1");
    /* matching device: keep this pointer in s2 across calls. */
    register s32 **scratch asm("s2");
    s32 **allocator;
    const char *firstName;
    /* matching device: keep this pointer in s5 across calls. */
    register void *context asm("s5");
    const char *secondName;
    void *self;

    firstName = arg1;
    context = arg3;
    secondName = arg2;
    self = arg0;
    scratch = (s32 **)(sp + 0x20);
    allocator = (s32 **)(sp + 0x10);
    func_001EF084(self, func_003705AC());
    M2C_FIELD(self, s32 *, 0x14) = 0;
    M2C_FIELD(self, s32 **, 0) = &D_006AD5E0;
    allocation = _Znwj(0x2B0);
    current = allocation;
    /* matching device: pass the saved allocation directly and put the context move in the call slot. */
    asm("" : "+r"(allocation), "+r"(context) : "r"(current));
    func_004CAF28(allocation, self, context);
    stringField = current + 1;
    M2C_FIELD(self, s32 ***, 0x18) = current;
    func_00627128(sp, firstName, allocator);
    func_00627718(stringField, sp);
    func_00626D48(M2C_FIELD(sp, u8 **, 0) - 0xC, scratch);
    func_00626C70(scratch);
    func_00626C68(sp);
    current = M2C_FIELD(self, s32 ***, 0x18);
    func_00627128(sp, secondName, scratch);
    current += 2;
    /* matching device: advance the second string address after construction. */
    asm("" : "+r"(current));
    func_00627718(current, sp);
    func_00626D48(M2C_FIELD(sp, u8 **, 0) - 0xC, allocator);
    func_00626C70(allocator);
    /* matching device: keep the string cleanup calls separate. */
    while (0) {}
    func_00626C68(sp);
    func_004CA8B0(M2C_FIELD(self, s32 ***, 0x18) + 0x3C, context);
    scratch = M2C_FIELD(self, s32 ***, 0x18);
    if (M2C_FIELD(scratch, s32 *, 0x144) == 3) {
        stringField = scratch + 2;
        func_00370560(M2C_FIELD(scratch, s32 ***, 0x148), &D_006DB830);
        current = func_003704E8(M2C_FIELD(scratch, s32 ***, 0x148));
        M2C_FIELD(scratch, s32 *, 0xC4) = func_001E7B80(current, func_00627C48(stringField));
        current = func_003704E8(M2C_FIELD(scratch, s32 ***, 0x148));
        M2C_FIELD(scratch, s32 *, 0xC8) = func_001E7C60(current, func_00627C48(stringField), 0);
        current = func_003704E8(M2C_FIELD(scratch, s32 ***, 0x148));
        M2C_FIELD(scratch, s32 *, 0xCC) = func_001E7C40(current, func_00627C48(stringField));
    }
    func_001EE694();
    func_001E5FCC(self, 0x20, 0.3f);
}
#endif
