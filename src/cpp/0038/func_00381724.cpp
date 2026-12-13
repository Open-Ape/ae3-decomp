// Placeholder class reconstructed from the retail vptr store and owned-buffer release.
extern "C" void _ZdlPv(void *);
struct B_00381724 {
    void *owned_buffer;
    virtual void key();
    virtual ~B_00381724();
};
B_00381724::~B_00381724() { if (owned_buffer) _ZdlPv(owned_buffer); }
extern "C" void func_00381724(B_00381724 *) __attribute__((alias("_ZN10B_00381724D2Ev")));
extern "C" void func_00381758(B_00381724 *) __attribute__((alias("_ZN10B_00381724D1Ev")));
extern "C" void func_0038178C(B_00381724 *) __attribute__((alias("_ZN10B_00381724D0Ev")));
