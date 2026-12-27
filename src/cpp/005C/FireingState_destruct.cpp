// FireingState_destruct: destructor of the class whose vtable is at 0x006B4780
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct FireingState : EntityState { virtual void key(); virtual ~FireingState(); };
FireingState::~FireingState() {}
