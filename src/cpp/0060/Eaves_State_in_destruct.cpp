// Eaves_State_in_destruct: destructor of the class whose vtable is at 0x006B6710
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct Eaves_State_in : EntityState { virtual void key(); virtual ~Eaves_State_in(); };
Eaves_State_in::~Eaves_State_in() {}
