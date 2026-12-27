// State_jumpzone_destruct: destructor of the class whose vtable is at 0x006B6128
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_jumpzone : EntityState { virtual void key(); virtual ~State_jumpzone(); };
State_jumpzone::~State_jumpzone() {}
