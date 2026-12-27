// std_ctype_abstract_base_char_destruct: destructor of the class whose vtable is at 0x006B7968
struct LocaleFacet { virtual void key(); virtual ~LocaleFacet(); };
struct std_ctype_abstract_base_char : LocaleFacet { virtual void key(); virtual ~std_ctype_abstract_base_char(); };
std_ctype_abstract_base_char::~std_ctype_abstract_base_char() {}
