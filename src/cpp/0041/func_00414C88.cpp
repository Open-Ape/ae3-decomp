// func_00414C88 and func_00414CB0: destructor of the class whose vtable is at 0x006B7460 (base-object and
// complete-object copies) (placeholder class names; see tools/cpp_dtors.py)
struct B_0041A690 { virtual void key(); virtual ~B_0041A690(); };
struct C_006B7460 : B_0041A690 { virtual void key(); virtual ~C_006B7460(); };
C_006B7460::~C_006B7460() {}
