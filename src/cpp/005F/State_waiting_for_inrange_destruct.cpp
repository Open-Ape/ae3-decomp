// State_waiting_for_inrange_destruct: destructor of the class whose vtable is at 0x006B6400
// (placeholder class names; see tools/cpp_dtors.py)
struct B_00378190 { virtual void key(); virtual ~B_00378190(); };
struct State_waiting_for_inrange : B_00378190 { virtual void key(); virtual ~State_waiting_for_inrange(); };
State_waiting_for_inrange::~State_waiting_for_inrange() {}
