// std_money_get_char_destruct: destructor of the class whose vtable is at 0x006B7838
struct LocaleFacet { virtual void key(); virtual ~LocaleFacet(); };
struct std_money_get_char : LocaleFacet { virtual void key(); virtual ~std_money_get_char(); };
std_money_get_char::~std_money_get_char() {}
