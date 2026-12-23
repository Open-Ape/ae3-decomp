// BrokenState_destruct: destructor of the class whose vtable is at 0x006B5548
// (placeholder class names; see tools/cpp_dtors.py)
struct B_00378190 { virtual void key(); virtual ~B_00378190(); };
struct BrokenState : B_00378190 { virtual void key(); virtual ~BrokenState(); };
BrokenState::~BrokenState() {}
