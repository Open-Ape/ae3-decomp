// State_cooldown_destruct: destructor of the class whose vtable is at 0x006B6890
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_cooldown : EntityState { virtual void key(); virtual ~State_cooldown(); };
State_cooldown::~State_cooldown() {}
