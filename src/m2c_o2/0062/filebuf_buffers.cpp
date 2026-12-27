#include "common.h"

/* Buffer allocation of std::basic_filebuf<char> (GCC 3.2 libstdc++). Member names follow libstdc++; the name of the
   second buffer (0x38, 0x3C) is inferred. Each function ends with the landing pad of its catch block. */

struct Filebuf {
    void *vtable;
    char *_M_buf;          /* 0x04 */
    s32 _M_buf_size;       /* 0x08 */
    s32 _M_buf_size_opt;   /* 0x0C */
    u8 unk10[0x28];
    s32 _M_pback_size;     /* 0x38 */
    char *_M_pback;        /* 0x3C */
    u8 unk40[0x44];
    bool _M_buf_allocated; /* 0x84 */
};

/* Allocates the file stream's main character buffer if a size is configured and no buffer has been supplied. */
/* _M_allocate_internal_buffer() */
extern "C" void std_basic_filebuf_char_M_allocate_internal_buffer(Filebuf *self)
{
    if (!self->_M_buf && self->_M_buf_size_opt) {
        self->_M_buf_size = self->_M_buf_size_opt;
        try {
            self->_M_buf = new char[self->_M_buf_size];
        } catch (...) {
            delete[] self->_M_buf;
            throw;
        }
        self->_M_buf_allocated = true;
    }
}

/* the same for the second buffer */
extern "C" void std_basic_filebuf_char_M_allocate_pback_buffer(Filebuf *self)
{
    if (!self->_M_pback && self->_M_pback_size) {
        try {
            self->_M_pback = new char[self->_M_pback_size];
        } catch (...) {
            delete[] self->_M_pback;
            throw;
        }
    }
}
