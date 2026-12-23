// State_including_for_inrange_destruct: destructor of the class whose vtable is at 0x006B6780
// (placeholder class names; see tools/cpp_dtors.py)
struct B_00378190 { virtual void key(); virtual ~B_00378190(); };
struct State_including_for_inrange : B_00378190 { virtual void key(); virtual ~State_including_for_inrange(); };
State_including_for_inrange::~State_including_for_inrange() {}
