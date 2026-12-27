// Eaves_State_out_destruct: destructor of the class whose vtable is at 0x006B6358
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct Eaves_State_out : EntityState { virtual void key(); virtual ~Eaves_State_out(); };
Eaves_State_out::~Eaves_State_out() {}
