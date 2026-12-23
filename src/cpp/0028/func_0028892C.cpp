// func_0028892C and func_00288950: destructor of the class whose vtable is at 0x006AF8D8 (base-object and
// complete-object copies) (placeholder class names; see tools/cpp_dtors.py)
struct B_00288910 { virtual void key(); virtual ~B_00288910(); };
struct C_006AF8D8 : B_00288910 { virtual void key(); virtual ~C_006AF8D8(); };
C_006AF8D8::~C_006AF8D8() {}
