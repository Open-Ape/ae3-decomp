// SoundTester_destruct: destructor of the class whose vtable is at 0x006B4050
struct CTask { virtual void key(); virtual ~CTask(); };
struct SoundTester : CTask { virtual void key(); virtual ~SoundTester(); };
SoundTester::~SoundTester() {}
