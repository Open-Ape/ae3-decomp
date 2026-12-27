// VReleaseJumping_destruct: destructor of the class whose vtable is at 0x006B6B90
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VReleaseJumping : EntityState { virtual void key(); virtual ~VReleaseJumping(); };
VReleaseJumping::~VReleaseJumping() {}
