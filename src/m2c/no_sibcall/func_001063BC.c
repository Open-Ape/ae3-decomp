#include "common.h"

typedef struct {
    u8 pad[0x30];
    s128 value;
} Info;

Info *func_00221644(void);
void func_001063EC(s128, s128);

void func_001063BC(s128 a) {
    func_001063EC(a, func_00221644()->value);
}
