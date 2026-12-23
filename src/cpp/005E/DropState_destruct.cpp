// DropState_destruct: destructor of the class whose vtable is at 0x006B5510
// (placeholder class names; see tools/cpp_dtors.py)
struct B_00378190 { virtual void key(); virtual ~B_00378190(); };
struct DropState : B_00378190 { virtual void key(); virtual ~DropState(); };
DropState::~DropState() {}
