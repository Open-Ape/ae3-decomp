#include "common.h"
#include "m2c_macros.h"

/* Called by the expat parser at every opening tag; passes the tag name and attributes on to the virtual function of
 * the reader. */
void XmlReader_callStartElement(void **arg0, const char *name, const char **attributes) {
    M2C_FIELD(*arg0, void (**)(void *, const char *, const char **), 8)(arg0, name, attributes);
}
