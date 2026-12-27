// PrepareState_destruct: destructor of the class whose vtable is at 0x006B54D8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct PrepareState : EntityState { virtual void key(); virtual ~PrepareState(); };
PrepareState::~PrepareState() {}
