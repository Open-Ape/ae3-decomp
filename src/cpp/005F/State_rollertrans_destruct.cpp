// State_rollertrans_destruct: destructor of the class whose vtable is at 0x006B60B8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_rollertrans : EntityState { virtual void key(); virtual ~State_rollertrans(); };
State_rollertrans::~State_rollertrans() {}
