// std_time_get_char_destruct: destructor of the class whose vtable is at 0x006B7770
struct LocaleFacet { virtual void key(); virtual ~LocaleFacet(); };
struct std_time_get_char : LocaleFacet { virtual void key(); virtual ~std_time_get_char(); };
std_time_get_char::~std_time_get_char() {}
