// DragPath_IdleState_destruct: destructor of the class whose vtable is at 0x006B5AB8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct DragPath_IdleState : EntityState { virtual void key(); virtual ~DragPath_IdleState(); };
DragPath_IdleState::~DragPath_IdleState() {}
