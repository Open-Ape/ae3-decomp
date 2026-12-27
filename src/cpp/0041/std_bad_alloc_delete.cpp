// std_bad_alloc_delete: destructor of a class whose vtable is at 0x006B7E60
extern "C" int std_exception_destruct_base(void *) throw();
struct OperatorDelete { virtual void key(); virtual ~OperatorDelete(); };
struct std_bad_alloc_deleting : OperatorDelete { virtual void key(); virtual ~std_bad_alloc_deleting(); };
std_bad_alloc_deleting::~std_bad_alloc_deleting() { std_exception_destruct_base(this); }
