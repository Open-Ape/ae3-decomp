// func_002F7B48 and func_002F7B6C: destructor of the class whose vtable is at 0x006B09A8 (base-object and
// complete-object copies) (placeholder class names; see tools/cpp_dtors.py)
struct B_002EB580 { virtual void key(); virtual ~B_002EB580(); };
struct C_006B09A8 : B_002EB580 { virtual void key(); virtual ~C_006B09A8(); };
C_006B09A8::~C_006B09A8() {}
