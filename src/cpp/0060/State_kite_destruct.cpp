// State_kite_destruct: destructor of the class whose vtable is at 0x006B6748
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_kite : EntityState { virtual void key(); virtual ~State_kite(); };
State_kite::~State_kite() {}
