// func_00452860 and func_00453C30: destructor of the class whose vtable is at 0x006A3D10 (base-object and
// complete-object copies) (placeholder class names; see tools/cpp_dtors.py)
struct B_0020B628 { virtual void key(); virtual ~B_0020B628(); };
struct C_006A3D10 : B_0020B628 { virtual void key(); virtual ~C_006A3D10(); };
C_006A3D10::~C_006A3D10() {}
