// State_stg_sts_destruct: destructor of the class whose vtable is at 0x006B6470
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_stg_sts : EntityState { virtual void key(); virtual ~State_stg_sts(); };
State_stg_sts::~State_stg_sts() {}
