// PlayerClimbCamera_destruct: destructor of the class whose vtable is at 0x006B3748
struct CameraRequest { virtual void key(); virtual ~CameraRequest(); };
struct PlayerClimbCamera : CameraRequest { virtual void key(); virtual ~PlayerClimbCamera(); };
PlayerClimbCamera::~PlayerClimbCamera() {}
