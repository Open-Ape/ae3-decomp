// State_falling_destruct: destructor of the class whose vtable is at 0x006B68C8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_falling : EntityState { virtual void key(); virtual ~State_falling(); };
State_falling::~State_falling() {}
