// State_included_destruct: destructor of the class whose vtable is at 0x006B6900
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_included : EntityState { virtual void key(); virtual ~State_included(); };
State_included::~State_included() {}
