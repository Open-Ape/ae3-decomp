// func_0028E6DC and func_0028E700: destructor of the class whose vtable is at 0x006AF968 (base-object and
// complete-object copies) (placeholder class names; see tools/cpp_dtors.py)
struct B_0028EA44 { virtual void key(); virtual ~B_0028EA44(); };
struct C_006AF968 : B_0028EA44 { virtual void key(); virtual ~C_006AF968(); };
C_006AF968::~C_006AF968() {}
