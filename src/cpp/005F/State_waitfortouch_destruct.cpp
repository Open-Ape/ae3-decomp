// State_waitfortouch_destruct: destructor of the class whose vtable is at 0x006B62E8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_waitfortouch : EntityState { virtual void key(); virtual ~State_waitfortouch(); };
State_waitfortouch::~State_waitfortouch() {}
