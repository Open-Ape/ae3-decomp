// std_codecvt_char_destruct: destructor of the class whose vtable is at 0x006B7938
struct LocaleFacet { virtual void key(); virtual ~LocaleFacet(); };
struct std_codecvt_char_complete : LocaleFacet { virtual void key(); virtual ~std_codecvt_char_complete(); };
std_codecvt_char_complete::~std_codecvt_char_complete() {}
