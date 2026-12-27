extern "C" void free(void *);
struct Buf_005D95CC { void *p; ~Buf_005D95CC() { free(p); } };
struct S_005D95CC : Buf_005D95CC { ~S_005D95CC(); };
extern "C" void tree_clear_EventFlagList(S_005D95CC *) throw();
S_005D95CC::~S_005D95CC() { tree_clear_EventFlagList(this); }

extern "C" void tree_destruct_EventFlagList(S_005D95CC *) __attribute__((alias("_ZN10S_005D95CCD2Ev")));
