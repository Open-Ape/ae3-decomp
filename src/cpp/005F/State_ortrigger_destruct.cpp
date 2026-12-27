// State_ortrigger_destruct: destructor of the class whose vtable is at 0x006B6208
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_ortrigger : EntityState { virtual void key(); virtual ~State_ortrigger(); };
State_ortrigger::~State_ortrigger() {}
