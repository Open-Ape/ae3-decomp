// State_warpout_destruct: destructor of the class whose vtable is at 0x006B67B8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_warpout : EntityState { virtual void key(); virtual ~State_warpout(); };
State_warpout::~State_warpout() {}
