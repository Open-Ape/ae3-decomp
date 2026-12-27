// Seesaw_State_out_destruct: destructor of the class whose vtable is at 0x006B6570
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct Seesaw_State_out : EntityState { virtual void key(); virtual ~Seesaw_State_out(); };
Seesaw_State_out::~Seesaw_State_out() {}
