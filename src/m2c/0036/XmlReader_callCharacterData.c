#include "common.h"
#include "m2c_macros.h"

/* Called by the expat parser for text between tags; passes the piece of text and its length on to the virtual function
 * of the reader. */
void XmlReader_callCharacterData(void **arg0, const char *text, s32 length) {
    M2C_FIELD(*arg0, void (**)(void *, const char *, s32), 0x10)(arg0, text, length);
}
