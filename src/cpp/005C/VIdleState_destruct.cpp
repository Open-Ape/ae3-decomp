// VIdleState_destruct: destructor of the class whose vtable is at 0x006B4538
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VIdleState : EntityState { virtual void key(); virtual ~VIdleState(); };
VIdleState::~VIdleState() {}
