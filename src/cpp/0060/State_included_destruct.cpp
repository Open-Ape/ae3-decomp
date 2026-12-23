// State_included_destruct: destructor of the class whose vtable is at 0x006B6900
// (placeholder class names; see tools/cpp_dtors.py)
struct B_00378190 { virtual void key(); virtual ~B_00378190(); };
struct State_included : B_00378190 { virtual void key(); virtual ~State_included(); };
State_included::~State_included() {}
