// EndState_destruct: destructor of the class whose vtable is at 0x006B5CB0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct EndState : EntityState { virtual void key(); virtual ~EndState(); };
EndState::~EndState() {}
