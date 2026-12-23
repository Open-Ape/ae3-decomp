/* Small functions. Most of them were generated and have placeholder names and types; those with a struct or a version
   switch are written by hand. */
#include "text_command.h"

void func_001F0300(void) {
}

void func_001F0308(void) {
}

void func_001F0310(void) {
}

void func_001F0318(void) {
}

void func_001F0320(void) {
}

void func_001F04BC(TextCommand *p, Color v) {
    p->color = v;
}

void func_001F05DC(void) {
}

void func_001F070C(void) {
}

void func_001F0714(void) {
}

void func_001F0768(void) {
}

void func_001F0770(void) {
}

void func_001F0778(void) {
}

void func_001F0780(void) {
}

void func_001F0788(void) {
}

void func_001F0790(void) {
}

void func_001F0798(void) {
}

void func_001F07A0(void) {
}

void func_001F07A8(void) {
}

void func_001F07B0(void) {
}

void func_001F07B8(void) {
}

void func_001F07C0(void) {
}

void func_001F07C8(void) {
}

void func_001F07D0(void) {
}

void func_001F0B98(void) {
}

void func_001F0BA0(void) {
}

void func_001F0BA8(void) {
}

void func_001F0BB0(void) {
}

void func_001F0BB8(void) {
}

void func_001F0BC0(void) {
}

int func_001F0BC8(void) {
    return 0;
}

void func_001F0D50(void) {
}

void func_001F0D58(void) {
}

int func_001F0D60(void) {
    return 0;
}

void func_001F0D88(void) {
}

int func_001F0D90(void) {
    return 0;
}

int func_001F0D98(void) {
    return 0;
}

void func_001F0DA0(void) {
}

void func_001F0DA8(void) {
}

void func_001F0DB0(void) {
}

void func_001F0DB8(void) {
}

void func_001F0DC0(void) {
}

void func_001F0DC8(void) {
}

void func_001F0DD0(void) {
}

void func_001F0DD8(void) {
}

void func_001F0DE0(void) {
}

#ifdef VERSION_SCPS_15096
unsigned long func_003B11D0(int r, int g, int b, int a, float q);
int func_JP_001EC9DC(int x, int y, int w, int h, unsigned long color, int arg5);

void func_001F11C4(char *p) {
    unsigned long color = func_003B11D0(200, 200, 200, 112, 1.0f);
    func_JP_001EC9DC(*(int *)(p + 0x18), *(int *)(p + 0x1C), *(int *)(p + 0x20), *(int *)(p + 0x24), color, 0);
}
#else
void func_001F11C4(void) {
}
#endif

void func_001F11CC(void) {
}

void func_001F14B8(void) {
}

void func_001F14C0(void) {
}

void func_001F15A4(void) {
}

void func_001F1E88(void) {
}

void func_001F1FA8(void) {
}

void func_001F1FF4(void) {
}

void func_001F795C(void) {
}

void func_001F7964(void) {
}
