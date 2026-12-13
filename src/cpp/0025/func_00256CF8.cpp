// Placeholder class reconstructed from the retail vptr store and owned-buffer release.
extern "C" void _ZdaPv(void *);
struct B_00256CF8 {
    void *owned_buffer;
    virtual void key();
    virtual ~B_00256CF8();
};
B_00256CF8::~B_00256CF8() { if (owned_buffer) _ZdaPv(owned_buffer); }
extern "C" void func_00256CF8(B_00256CF8 *) __attribute__((alias("_ZN10B_00256CF8D2Ev")));
extern "C" void func_00256D2C(B_00256CF8 *) __attribute__((alias("_ZN10B_00256CF8D1Ev")));
extern "C" void func_00256D60(B_00256CF8 *) __attribute__((alias("_ZN10B_00256CF8D0Ev")));
