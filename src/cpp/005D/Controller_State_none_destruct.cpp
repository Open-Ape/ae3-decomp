// Controller_State_none_destruct: destructor of the class whose vtable is at 0x006B4940
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct Controller_State_none : EntityState { virtual void key(); virtual ~Controller_State_none(); };
Controller_State_none::~Controller_State_none() {}
