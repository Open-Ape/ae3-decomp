// Placeholder class reconstructed from the retail vptr store and owned-buffer release.
extern "C" void _ZdaPv(void *);
struct B_0023DCE8 {
    char unknown[52];
    void *owned_buffer;
    virtual void key();
    virtual ~B_0023DCE8();
};
B_0023DCE8::~B_0023DCE8() { if (owned_buffer) _ZdaPv(owned_buffer); }
extern "C" void func_0023DCE8(B_0023DCE8 *) __attribute__((alias("_ZN10B_0023DCE8D2Ev")));
extern "C" void func_0023DD1C(B_0023DCE8 *) __attribute__((alias("_ZN10B_0023DCE8D1Ev")));
extern "C" void func_0023DD50(B_0023DCE8 *) __attribute__((alias("_ZN10B_0023DCE8D0Ev")));
