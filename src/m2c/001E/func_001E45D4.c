#include "text_panel.h"

void func_0038D4FC(void *);
void func_0041A3B0(void *);

/* Deletes the mark for the next page. */
void func_001E45D4(TextLabel *self) {
    TextPanel *panel = self->panel;

    if (panel->nextPage != NULL) {
        void *picture;

        func_0038D4FC(panel->nextPage);
        picture = panel->nextPage;
        if (picture != NULL) {
            func_0038D4FC(picture);
            func_0041A3B0(picture);
        }
        panel->nextPage = NULL;
    }
}
