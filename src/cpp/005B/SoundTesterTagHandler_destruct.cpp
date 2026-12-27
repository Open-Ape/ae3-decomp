// SoundTesterTagHandler_destruct: destructor of the class whose vtable is at 0x006B3F88
struct TagHandler { virtual void key(); virtual ~TagHandler(); };
struct SoundTesterTagHandler : TagHandler { virtual void key(); virtual ~SoundTesterTagHandler(); };
SoundTesterTagHandler::~SoundTesterTagHandler() {}
