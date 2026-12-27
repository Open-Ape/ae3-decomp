// PlayerCaught_destruct: destructor of the class whose vtable is at 0x006B39C0
struct CatchAction { virtual void key(); virtual ~CatchAction(); };
struct PlayerCaught : CatchAction { virtual void key(); virtual ~PlayerCaught(); };
PlayerCaught::~PlayerCaught() {}
