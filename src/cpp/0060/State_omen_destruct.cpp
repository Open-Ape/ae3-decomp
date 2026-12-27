// State_omen_destruct: destructor of the class whose vtable is at 0x006B66D8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_omen : EntityState { virtual void key(); virtual ~State_omen(); };
State_omen::~State_omen() {}
