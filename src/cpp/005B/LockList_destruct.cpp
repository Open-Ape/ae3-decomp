// LockList_destruct: destructor of the class whose vtable is at 0x006B3D68
struct AimList { virtual void key(); virtual ~AimList(); };
struct LockList : AimList { virtual void key(); virtual ~LockList(); };
LockList::~LockList() {}
