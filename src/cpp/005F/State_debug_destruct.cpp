// State_debug_destruct: destructor of the class whose vtable is at 0x006B6390
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_debug : EntityState { virtual void key(); virtual ~State_debug(); };
State_debug::~State_debug() {}
