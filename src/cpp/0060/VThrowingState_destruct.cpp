// VThrowingState_destruct: destructor of the class whose vtable is at 0x006B6A98
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VThrowingState : EntityState { virtual void key(); virtual ~VThrowingState(); };
VThrowingState::~VThrowingState() {}
