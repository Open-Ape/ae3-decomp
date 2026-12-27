// ScopeCamera_destruct_base and ScopeCamera_destruct: destructor of the class whose vtable is at 0x006B1A00 (base-object and
// complete-object copies)
struct Camera { virtual void key(); virtual ~Camera(); };
struct ScopeCamera_base : Camera { virtual void key(); virtual ~ScopeCamera_base(); };
ScopeCamera_base::~ScopeCamera_base() {}
