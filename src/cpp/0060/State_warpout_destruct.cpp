// State_warpout_destruct: destructor of the class whose vtable is at 0x006B67B8
// (placeholder class names; see tools/cpp_dtors.py)
struct B_00378190 { virtual void key(); virtual ~B_00378190(); };
struct State_warpout : B_00378190 { virtual void key(); virtual ~State_warpout(); };
State_warpout::~State_warpout() {}
