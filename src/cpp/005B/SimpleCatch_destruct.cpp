// SimpleCatch_destruct: destructor of the class whose vtable is at 0x006B3A10
struct CatchAction { virtual void key(); virtual ~CatchAction(); };
struct SimpleCatch : CatchAction { virtual void key(); virtual ~SimpleCatch(); };
SimpleCatch::~SimpleCatch() {}
