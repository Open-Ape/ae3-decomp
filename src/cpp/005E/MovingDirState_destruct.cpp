// MovingDirState_destruct: destructor of the class whose vtable is at 0x006B5370
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct MovingDirState : EntityState { virtual void key(); virtual ~MovingDirState(); };
MovingDirState::~MovingDirState() {}
