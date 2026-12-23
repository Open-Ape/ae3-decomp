// VDragging_destruct: destructor of the class whose vtable is at 0x006B4D68
// (placeholder class names; see tools/cpp_dtors.py)
struct B_00378190 { virtual void key(); virtual ~B_00378190(); };
struct VDragging : B_00378190 { virtual void key(); virtual ~VDragging(); };
VDragging::~VDragging() {}
