// CowboyHat_destruct: destructor of the class whose vtable is at 0x006B1DF0
struct ModelHolder { virtual void key(); virtual ~ModelHolder(); };
struct CowboyHat : ModelHolder { virtual void key(); virtual ~CowboyHat(); };
CowboyHat::~CowboyHat() {}
