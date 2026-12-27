// State_spawn_item_destruct: destructor of the class whose vtable is at 0x006B6618
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_spawn_item : EntityState { virtual void key(); virtual ~State_spawn_item(); };
State_spawn_item::~State_spawn_item() {}
