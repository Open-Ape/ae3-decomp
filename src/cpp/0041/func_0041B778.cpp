// func_0041B778 and func_0041B7A0: destructor of the class whose vtable is at 0x006B7E60 (base-object and
// complete-object copies) (placeholder class names; see tools/cpp_dtors.py)
struct B_0041A690 { virtual void key(); virtual ~B_0041A690(); };
struct C_006B7E60 : B_0041A690 { virtual void key(); virtual ~C_006B7E60(); };
C_006B7E60::~C_006B7E60() {}
