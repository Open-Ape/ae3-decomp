// State_expand_destruct: destructor of the class whose vtable is at 0x006B6278
// (placeholder class names; see tools/cpp_dtors.py)
struct B_00378190 { virtual void key(); virtual ~B_00378190(); };
struct State_expand : B_00378190 { virtual void key(); virtual ~State_expand(); };
State_expand::~State_expand() {}
