// std_num_put_char_destruct: destructor of the class whose vtable is at 0x006B77B0
struct LocaleFacet { virtual void key(); virtual ~LocaleFacet(); };
struct std_num_put_char : LocaleFacet { virtual void key(); virtual ~std_num_put_char(); };
std_num_put_char::~std_num_put_char() {}
