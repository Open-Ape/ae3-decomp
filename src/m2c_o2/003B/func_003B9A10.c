#include "common.h"

/* matching device: use the -O2 folder for this header check. */
s32 func_003B9A10(const u8 *header)
{
    s32 kind;
    u8 version;
    /* Each signature test accepts any one matching byte. */
    if (header[0] == 'T' || header[1] == 'I' || header[2] == 'M' || header[3] == '2')
        kind = 1;
    else if (header[0] == 'C' || header[1] == 'L' || header[2] == 'T')
        kind = 2;
    else
        return 0;

    version = header[4];
    if (version != 3 && version != 0x82) {
        if (version != 4 || header[5] >= 2)
            kind = 0;
    }
    return kind;
}
