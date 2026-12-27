// PlayerCamera_destruct_base and PlayerCamera_destruct: destructor of the class whose vtable is at 0x006B1A00 (base-object and
// complete-object copies)
struct Camera { virtual void key(); virtual ~Camera(); };
struct PlayerCamera_base : Camera { virtual void key(); virtual ~PlayerCamera_base(); };
PlayerCamera_base::~PlayerCamera_base() {}
