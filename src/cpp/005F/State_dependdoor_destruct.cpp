// State_dependdoor_destruct: destructor of the class whose vtable is at 0x006B60F0
// (placeholder class names; see tools/cpp_dtors.py)
struct B_00378190 { virtual void key(); virtual ~B_00378190(); };
struct State_dependdoor : B_00378190 { virtual void key(); virtual ~State_dependdoor(); };
State_dependdoor::~State_dependdoor() {}
