// State_turnfloor_destruct: destructor of the class whose vtable is at 0x006B6048
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_turnfloor : EntityState { virtual void key(); virtual ~State_turnfloor(); };
State_turnfloor::~State_turnfloor() {}
