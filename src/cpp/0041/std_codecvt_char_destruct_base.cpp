// std_codecvt_char_destruct_base: destructor of the class whose vtable is at 0x006B7938
struct LocaleFacet { virtual void key(); virtual ~LocaleFacet(); };
struct std_codecvt_char_base : LocaleFacet { virtual void key(); virtual ~std_codecvt_char_base(); };
std_codecvt_char_base::~std_codecvt_char_base() {}
