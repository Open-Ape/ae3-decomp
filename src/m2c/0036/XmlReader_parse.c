#include "common.h"

s32 XML_Parse(s32, u8 *, s32, s32);

/* Chunked write: sends the buffer in 0x3000-byte pieces through XML_Parse(obj->fd, ...),
 * stopping on the first result that is not 1; the remainder is sent with the caller's mode.
 * The size is copied to a local (declared after the parameters) so that it is allocated
 * before the buffer pointer (s0 = size, s1 = buffer) as in retail. */
s32 XmlReader_parse(s32 *arg0, u8 *arg1, s32 arg2, s32 arg3)
{
    s32 size = arg2;
    s32 ret;

loop:
    if (size > 0x3000) {
        ret = XML_Parse(arg0[1], arg1, 0x3000, 0);
        arg1 += 0x3000;
        size -= 0x3000;
        if (ret == 1)
            goto loop;
        return ret;
    }
    return XML_Parse(arg0[1], arg1, size, arg3);
}
