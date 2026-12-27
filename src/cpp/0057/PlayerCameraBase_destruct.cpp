// PlayerCameraBase_destruct: destructor of the class whose vtable is at 0x006B1A00
struct Camera { virtual void key(); virtual ~Camera(); };
struct PlayerCameraBase : Camera { virtual void key(); virtual ~PlayerCameraBase(); };
PlayerCameraBase::~PlayerCameraBase() {}
