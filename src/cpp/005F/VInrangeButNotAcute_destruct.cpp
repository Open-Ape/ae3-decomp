// VInrangeButNotAcute_destruct: destructor of the class whose vtable is at 0x006B5F30
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct VInrangeButNotAcute : EntityState { virtual void key(); virtual ~VInrangeButNotAcute(); };
VInrangeButNotAcute::~VInrangeButNotAcute() {}
