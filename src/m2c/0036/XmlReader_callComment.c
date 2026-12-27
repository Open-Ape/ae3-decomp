#include "common.h"
#include "m2c_macros.h"

/* Called by the expat parser for every comment in the file; passes it on to the virtual function of the reader. */
void XmlReader_callComment(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void *), 0x14)(arg0);
}
