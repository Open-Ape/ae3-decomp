#include "common.h"
#include "m2c_macros.h"

/* Called by the expat parser for all parts of the file that have no callback of their own, such as the XML
 * declaration; passes them on to the reader. */
void XmlReader_callDefault(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void *), 0x18)(arg0);
}
