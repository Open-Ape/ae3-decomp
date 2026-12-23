// func_00169E84 and func_00169EA8: destructor of the class whose vtable is at 0x006A6058 (base-object and
// complete-object copies) (placeholder class names; see tools/cpp_dtors.py)
struct B_0016295C { virtual void key(); virtual ~B_0016295C(); };
struct C_006A6058 : B_0016295C { virtual void key(); virtual ~C_006A6058(); };
C_006A6058::~C_006A6058() {}
