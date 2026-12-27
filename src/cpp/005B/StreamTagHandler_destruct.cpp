// StreamTagHandler_destruct: destructor of the class whose vtable is at 0x006B3EF0
struct TagHandler { virtual void key(); virtual ~TagHandler(); };
struct StreamTagHandler : TagHandler { virtual void key(); virtual ~StreamTagHandler(); };
StreamTagHandler::~StreamTagHandler() {}
