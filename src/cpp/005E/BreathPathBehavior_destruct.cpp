// BreathPathBehavior_destruct: destructor of the class whose vtable is at 0x006B59A0
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct BreathPathBehavior : EntityState { virtual void key(); virtual ~BreathPathBehavior(); };
BreathPathBehavior::~BreathPathBehavior() {}
