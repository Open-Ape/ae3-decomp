extern "C" void free(void *);
struct Buf_004CE0FC { void *p; ~Buf_004CE0FC() { free(p); } };
struct S_004CE0FC : Buf_004CE0FC { ~S_004CE0FC(); };
extern "C" void FontMap_clear(S_004CE0FC *) throw();
S_004CE0FC::~S_004CE0FC() { FontMap_clear(this); }
