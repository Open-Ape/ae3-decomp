// std_money_put_char_destruct: destructor of the class whose vtable is at 0x006B7820
struct LocaleFacet { virtual void key(); virtual ~LocaleFacet(); };
struct std_money_put_char : LocaleFacet { virtual void key(); virtual ~std_money_put_char(); };
std_money_put_char::~std_money_put_char() {}
