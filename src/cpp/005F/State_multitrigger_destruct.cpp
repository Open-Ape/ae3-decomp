// State_multitrigger_destruct: destructor of the class whose vtable is at 0x006B6240
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_multitrigger : EntityState { virtual void key(); virtual ~State_multitrigger(); };
State_multitrigger::~State_multitrigger() {}
