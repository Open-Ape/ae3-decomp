#include "common.h"
#include "m2c_macros.h"

/* Called by the expat parser at every closing tag; passes the tag name on to the virtual function of the reader. */
void XmlReader_callEndElement(void **arg0, const char *name) {
    M2C_FIELD(*arg0, void (**)(void *, const char *), 0xC)(arg0, name);
}
