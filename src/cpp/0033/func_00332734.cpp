// func_00332734 and func_00332758: destructor of the class whose vtable is at 0x006B2A80 (base-object and
// complete-object copies) (placeholder class names; see tools/cpp_dtors.py)
struct B_0033C0E8 { virtual void key(); virtual ~B_0033C0E8(); };
struct C_006B2A80 : B_0033C0E8 { virtual void key(); virtual ~C_006B2A80(); };
C_006B2A80::~C_006B2A80() {}
