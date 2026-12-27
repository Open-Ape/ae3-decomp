// State_dashzone_destruct: destructor of the class whose vtable is at 0x006B6160
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_dashzone : EntityState { virtual void key(); virtual ~State_dashzone(); };
State_dashzone::~State_dashzone() {}
