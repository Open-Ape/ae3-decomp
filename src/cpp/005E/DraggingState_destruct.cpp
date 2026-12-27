// DraggingState_destruct: destructor of the class whose vtable is at 0x006B5C40
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct DraggingState : EntityState { virtual void key(); virtual ~DraggingState(); };
DraggingState::~DraggingState() {}
