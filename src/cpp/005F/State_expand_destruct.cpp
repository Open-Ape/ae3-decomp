// State_expand_destruct: destructor of the class whose vtable is at 0x006B6278
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_expand : EntityState { virtual void key(); virtual ~State_expand(); };
State_expand::~State_expand() {}
