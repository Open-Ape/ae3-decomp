// State_watching_trigger_destruct: destructor of the class whose vtable is at 0x006B61D0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_watching_trigger : EntityState { virtual void key(); virtual ~State_watching_trigger(); };
State_watching_trigger::~State_watching_trigger() {}
