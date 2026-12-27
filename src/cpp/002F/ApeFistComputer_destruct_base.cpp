// ApeFistComputer_destruct_base and ApeFistComputer_destruct: destructor of the class whose vtable is at 0x006B0980 (base-object and
// complete-object copies)
struct ApeFistChar { virtual void key(); virtual ~ApeFistChar(); };
struct ApeFistComputer : ApeFistChar { virtual void key(); virtual ~ApeFistComputer(); };
ApeFistComputer::~ApeFistComputer() {}
