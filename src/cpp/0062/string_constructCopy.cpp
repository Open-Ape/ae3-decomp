#include "common.h"

/* std::string::basic_string(const string &str) (GCC 3.2 libstdc++ COW copy constructor):
 * _M_dataplus(__str._M_rep()->_M_grab(_Alloc(), __str.get_allocator()), __str.get_allocator())
 * The last 8 of its 132 bytes, after the epilogue, are the EH landing pad (jal _Unwind_Resume; nop)
 * for the cleanup of the temporaries around _M_grab.
 * get_allocator and the _Alloc_hider constructor are throw(): with _Alloc_hider throw(), the
 * call-result pseudo is no longer forced across an EH block boundary and local-alloc gives it v0,
 * which puts 'move a0,s3' before 'move a1,v0' like retail. */

struct allocator {
    allocator() {}
    allocator(const allocator &) {}
    ~allocator() {}
};
struct Rep { s32 len; s32 cap; s32 ref; };
struct String;

extern "C" {
allocator string_get_allocator(const String *s) throw();                    /* get_allocator */
char *string_Rep_M_grab(Rep *rep, const allocator &a, const allocator &b); /* _Rep::_M_grab */
s32 string_Alloc_hider_construct(void *s, char *p, const allocator &a) throw();             /* _Alloc_hider */
}

struct Hider : allocator { char *p; };
struct String {
    Hider h;
    char *data() const { return h.p; }
    Rep *rep() const { return &((Rep *)data())[-1]; }
    allocator get_allocator() const { return string_get_allocator(this); }
};

/* Constructs a string from another string, sharing its character storage when possible and copying the characters
 * otherwise. */
extern "C" void string_constructCopy(String *self, const String &str) {
    string_Alloc_hider_construct(&self->h, string_Rep_M_grab(str.rep(), allocator(), str.get_allocator()), str.get_allocator());
}
