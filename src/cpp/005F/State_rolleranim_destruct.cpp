// State_rolleranim_destruct: destructor of the class whose vtable is at 0x006B6080
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_rolleranim : EntityState { virtual void key(); virtual ~State_rolleranim(); };
State_rolleranim::~State_rolleranim() {}
