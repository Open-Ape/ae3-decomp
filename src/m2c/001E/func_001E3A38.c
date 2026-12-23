#include "text_letter.h"

/* Lets the letter fade out; func_001E3270 deletes it then. */
void func_001E3A38(TextLetter *self) {
    self->leaves = 1;
}
