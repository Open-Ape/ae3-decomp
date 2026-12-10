/* expat_config.h for a little-endian MIPS target, with expat's default configure options except XML_DTD: the game's
 * expat was built without DTD support (its parser structure is one pointer smaller, XML_N_STATES 3 instead of 4;
 * with XML_DTD left out, 3 more functions are identical to the game's and none is lost), and with XML_MIN_SIZE instead
 * of the default XML_NS (40 more functions identical, none lost; see README.md). */
#define BYTEORDER 1234
#define HAVE_MEMMOVE 1
#define XML_MIN_SIZE 1
#define XML_CONTEXT_BYTES 1024
