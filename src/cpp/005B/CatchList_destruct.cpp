// CatchList_destruct: destructor of the class whose vtable is at 0x006B3AD8
struct AimList { virtual void key(); virtual ~AimList(); };
struct CatchList : AimList { virtual void key(); virtual ~CatchList(); };
CatchList::~CatchList() {}
