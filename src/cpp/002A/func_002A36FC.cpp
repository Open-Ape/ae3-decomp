#include "m2c_ee_packed.h"
#include "quadword_pair.h"

/* Inferred from the group name and the three message tables. */
struct MessageMonitor {
    s32 unk0, handle;
    u8 pad8[0x180];
    s32 group, message;
};

extern "C" {
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(void *);
s32 func_001E8BE8(const char *, const char *, QuadwordPair);
void func_001E744C(void *, s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, m2c_ee_v4si);
#else
void func_001E7614(void *, m2c_ee_v4si, u8);
#endif
extern char D_006F4D60[], D_006F4D68[], D_006F4D78[], D_006F4D88[];
extern char D_006F4D98[], D_006F4DA8[], D_006F4DB8[], D_006F4DC8[];
extern char D_006F4DD8[], D_006F4DE8[], D_006F4DF8[], D_006F4E08[];
extern char D_006F4E18[], D_006F4E28[], D_006F4E38[], D_006F4E48[];
extern char D_006F4E58[];
extern QuadwordPair D_006F4AE0, D_006F4B00, D_006F4B20, D_006F4B40;
extern QuadwordPair D_006F4B60, D_006F4B80, D_006F4BA0, D_006F4BC0;
extern QuadwordPair D_006F4BE0, D_006F4C00, D_006F4C20, D_006F4C40;
extern QuadwordPair D_006F4C60, D_006F4C80, D_006F4CA0, D_006F4CC0;
extern QuadwordPair D_006F4CE0, D_006F4D00, D_006F4D20, D_006F4D40;
}

extern "C" void func_002A36FC(MessageMonitor *monitor, u8 clear)
{
    QuadwordPair style;

    if ((u8)func_0037052C(monitor->handle))
        func_001F0268((void *)func_003704E8(monitor->handle));
    if (clear)
        return;

#define MESSAGE(number, name, source) \
    case number: \
        style = source; \
        monitor->handle = func_001E8BE8(D_006F4D60, name, style); \
        break

    if ((u32)monitor->group < 2) {
        switch (monitor->message) {
        MESSAGE(0, D_006F4D68, D_006F4AE0);
        MESSAGE(1, D_006F4D78, D_006F4B00);
        MESSAGE(2, D_006F4D88, D_006F4B20);
        MESSAGE(3, D_006F4D98, D_006F4B40);
        MESSAGE(4, D_006F4DA8, D_006F4B60);
        MESSAGE(5, D_006F4DB8, D_006F4B80);
        MESSAGE(6, D_006F4DC8, D_006F4BA0);
        }
    } else if (monitor->group == 2) {
        switch (monitor->message) {
        MESSAGE(0, D_006F4DD8, D_006F4BC0);
        MESSAGE(1, D_006F4DE8, D_006F4BE0);
        MESSAGE(2, D_006F4DF8, D_006F4C00);
        MESSAGE(3, D_006F4E08, D_006F4C20);
        MESSAGE(4, D_006F4DB8, D_006F4C40);
        MESSAGE(5, D_006F4DC8, D_006F4C60);
        }
    } else if (monitor->group == 3) {
        switch (monitor->message) {
        MESSAGE(0, D_006F4E18, D_006F4C80);
        MESSAGE(1, D_006F4E28, D_006F4CA0);
        MESSAGE(2, D_006F4E38, D_006F4CC0);
        MESSAGE(3, D_006F4E48, D_006F4CE0);
        MESSAGE(4, D_006F4DB8, D_006F4D00);
        MESSAGE(5, D_006F4DC8, D_006F4D20);
        }
    } else if (monitor->group == 7) {
        style = D_006F4D40;
        monitor->handle = func_001E8BE8(D_006F4D60, D_006F4E58, style);
    }
#undef MESSAGE

    if ((u8)func_0037052C(monitor->handle)) {
        func_001E744C((void *)func_003704E8(monitor->handle), 1);
#ifdef VERSION_SCPS_15096
        func_001E7614((void *)func_003704E8(monitor->handle),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(72, 298, 1, 0));
#else
        func_001E7614((void *)func_003704E8(monitor->handle),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(72, 298, 1, 0), 0);
#endif
    }
}
