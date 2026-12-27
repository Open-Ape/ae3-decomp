// DropState_destruct: destructor of the class whose vtable is at 0x006B5510
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct DropState : EntityState { virtual void key(); virtual ~DropState(); };
DropState::~DropState() {}
