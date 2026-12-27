// std_bad_alloc_destruct_base and std_bad_alloc_destruct: destructor of the class whose vtable is at 0x006B7E60 (base-object and
// complete-object copies)
struct StdException { virtual void key(); virtual ~StdException(); };
struct std_bad_alloc : StdException { virtual void key(); virtual ~std_bad_alloc(); };
std_bad_alloc::~std_bad_alloc() {}
