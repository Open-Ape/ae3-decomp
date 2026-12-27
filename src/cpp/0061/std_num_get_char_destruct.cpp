// std_num_get_char_destruct: destructor of the class whose vtable is at 0x006B77E0
struct LocaleFacet { virtual void key(); virtual ~LocaleFacet(); };
struct std_num_get_char : LocaleFacet { virtual void key(); virtual ~std_num_get_char(); };
std_num_get_char::~std_num_get_char() {}
