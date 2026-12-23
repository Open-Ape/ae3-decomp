// func_002F1280 and func_002F12A4: destructor of the class whose vtable is at 0x006B0980 (base-object and
// complete-object copies) (placeholder class names; see tools/cpp_dtors.py)
struct B_002EB580 { virtual void key(); virtual ~B_002EB580(); };
struct C_006B0980 : B_002EB580 { virtual void key(); virtual ~C_006B0980(); };
C_006B0980::~C_006B0980() {}
