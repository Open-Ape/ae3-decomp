// HandUpState_destruct: destructor of the class whose vtable is at 0x006B5450
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct HandUpState : EntityState { virtual void key(); virtual ~HandUpState(); };
HandUpState::~HandUpState() {}
