// RangeSwitch_State_none_destruct: destructor of the class whose vtable is at 0x006B64E0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct RangeSwitch_State_none : EntityState { virtual void key(); virtual ~RangeSwitch_State_none(); };
RangeSwitch_State_none::~RangeSwitch_State_none() {}
