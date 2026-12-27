// Breakable_State_none_destruct: destructor of the class whose vtable is at 0x006B44B0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct Breakable_State_none : EntityState { virtual void key(); virtual ~Breakable_State_none(); };
Breakable_State_none::~Breakable_State_none() {}
