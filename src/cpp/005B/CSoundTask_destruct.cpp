// CSoundTask_destruct: destructor of the class whose vtable is at 0x006B3F18
struct CTask { virtual void key(); virtual ~CTask(); };
struct CSoundTask : CTask { virtual void key(); virtual ~CSoundTask(); };
CSoundTask::~CSoundTask() {}
