// ChopCamera_destruct: destructor of the class whose vtable is at 0x006B4878
struct Camera { virtual void key(); virtual ~Camera(); };
struct ChopCamera : Camera { virtual void key(); virtual ~ChopCamera(); };
ChopCamera::~ChopCamera() {}
