// State_dependdoor_destruct: destructor of the class whose vtable is at 0x006B60F0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_dependdoor : EntityState { virtual void key(); virtual ~State_dependdoor(); };
State_dependdoor::~State_dependdoor() {}
