// VReleaseJumping_destruct: destructor of the class whose vtable is at 0x006B6B90
// (placeholder class names; see tools/cpp_dtors.py)
struct B_00378190 { virtual void key(); virtual ~B_00378190(); };
struct VReleaseJumping : B_00378190 { virtual void key(); virtual ~VReleaseJumping(); };
VReleaseJumping::~VReleaseJumping() {}
