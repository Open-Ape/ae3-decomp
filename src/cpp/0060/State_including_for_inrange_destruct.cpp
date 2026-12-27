// State_including_for_inrange_destruct: destructor of the class whose vtable is at 0x006B6780
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_including_for_inrange : EntityState { virtual void key(); virtual ~State_including_for_inrange(); };
State_including_for_inrange::~State_including_for_inrange() {}
