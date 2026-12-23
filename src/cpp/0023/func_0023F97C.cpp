// func_0023F97C and func_0023F9A0: destructor of the class whose vtable is at 0x006AEB80 (base-object and
// complete-object copies) (placeholder class names; see tools/cpp_dtors.py)
struct B_0023FB28 { virtual void key(); virtual ~B_0023FB28(); };
struct C_006AEB80 : B_0023FB28 { virtual void key(); virtual ~C_006AEB80(); };
C_006AEB80::~C_006AEB80() {}
