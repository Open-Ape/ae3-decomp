// State_rotpanel_destruct: destructor of the class whose vtable is at 0x006B4478
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_rotpanel : EntityState { virtual void key(); virtual ~State_rotpanel(); };
State_rotpanel::~State_rotpanel() {}
