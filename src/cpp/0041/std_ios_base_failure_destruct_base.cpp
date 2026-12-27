// std_ios_base_failure_destruct_base and std_ios_base_failure_destruct: destructor of the class whose vtable is at 0x006B7460 (base-object and
// complete-object copies)
struct StdException { virtual void key(); virtual ~StdException(); };
struct std_ios_base_failure : StdException { virtual void key(); virtual ~std_ios_base_failure(); };
std_ios_base_failure::~std_ios_base_failure() {}
