// VabMonitor_destruct: destructor of the class whose vtable is at 0x006B4018
struct CTask { virtual void key(); virtual ~CTask(); };
struct VabMonitor : CTask { virtual void key(); virtual ~VabMonitor(); };
VabMonitor::~VabMonitor() {}
