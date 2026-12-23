// func_00209B24 and func_00209B48: destructor of the class whose vtable is at 0x006ADB00 (base-object and
// complete-object copies) (placeholder class names; see tools/cpp_dtors.py)
struct B_0020B628 { virtual void key(); virtual ~B_0020B628(); };
struct C_006ADB00 : B_0020B628 { virtual void key(); virtual ~C_006ADB00(); };
C_006ADB00::~C_006ADB00() {}
