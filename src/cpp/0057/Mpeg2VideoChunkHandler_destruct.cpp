// Mpeg2VideoChunkHandler_destruct: destructor of the class whose vtable is at 0x006B1908
struct DemoChunkHandler { virtual void key(); virtual ~DemoChunkHandler(); };
struct Mpeg2VideoChunkHandler : DemoChunkHandler { virtual void key(); virtual ~Mpeg2VideoChunkHandler(); };
Mpeg2VideoChunkHandler::~Mpeg2VideoChunkHandler() {}
