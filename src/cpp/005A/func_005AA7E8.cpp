// func_005AA7E8: destructor of the class whose vtable is at 0x006B3610
// (placeholder class names; see tools/cpp_dtors.py)
#ifdef VERSION_SCPS_15096
struct B_00351358 { virtual void key(); virtual ~B_00351358(); };
struct C_006B3610 : B_00351358 { virtual void key(); virtual ~C_006B3610(); };
#else
struct B_003214CC { virtual void key(); virtual ~B_003214CC(); };
struct C_006B3610 : B_003214CC { virtual void key(); virtual ~C_006B3610(); };
#endif
C_006B3610::~C_006B3610() {}
