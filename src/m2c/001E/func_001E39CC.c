#include "text_letter.h"

/* The Japanese version has neither the function nor the member. */
#ifndef VERSION_SCPS_15096
f32 func_001E39CC(TextLetter *self) {
    return self->style.shift;
}
#endif
