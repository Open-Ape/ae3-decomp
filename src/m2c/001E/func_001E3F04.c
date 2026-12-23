#include "text_panel.h"

unsigned long func_003B11D0(int r, int g, int b, int a, float q);

/* Sets the plain color. */
void func_001E3F04(TextStyle *style) {
    Color color = func_003B11D0(128, 128, 128, 128, 1.0f);
    style->field124 = color;
    style->color = color;
    style->savedColor = color;
}
