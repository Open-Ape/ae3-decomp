// WaitingForComeInState_destruct: destructor of the class whose vtable is at 0x006B5E98
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct WaitingForComeInState : EntityState { virtual void key(); virtual ~WaitingForComeInState(); };
WaitingForComeInState::~WaitingForComeInState() {}
