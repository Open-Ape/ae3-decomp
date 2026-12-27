// Seesaw_State_in_destruct: destructor of the class whose vtable is at 0x006B6858
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct Seesaw_State_in : EntityState { virtual void key(); virtual ~Seesaw_State_in(); };
Seesaw_State_in::~Seesaw_State_in() {}
