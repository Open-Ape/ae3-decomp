// std_ios_base_failure_delete: destructor of a class whose vtable is at 0x006B7460
extern "C" int std_exception_destruct_base(void *) throw();
struct OperatorDelete { virtual void key(); virtual ~OperatorDelete(); };
struct std_ios_base_failure_deleting : OperatorDelete { virtual void key(); virtual ~std_ios_base_failure_deleting(); };
std_ios_base_failure_deleting::~std_ios_base_failure_deleting() { std_exception_destruct_base(this); }
