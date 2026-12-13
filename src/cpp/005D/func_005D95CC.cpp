extern "C" void free(void *);
struct Buf_005D95CC { void *p; ~Buf_005D95CC() { free(p); } };
struct S_005D95CC : Buf_005D95CC { ~S_005D95CC(); };
extern "C" void func_005D95F8(S_005D95CC *) throw();
S_005D95CC::~S_005D95CC() { func_005D95F8(this); }

extern "C" void func_005D95CC(S_005D95CC *) __attribute__((alias("_ZN10S_005D95CCD2Ev")));
