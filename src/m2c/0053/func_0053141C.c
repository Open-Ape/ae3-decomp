#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

void func_001E744C(s32, s32);
/* The later versions have a third argument: 0 for a place in pixels, which is then fitted to a European screen. */
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, s128);
#define PLACE_LABEL(label, position) func_001E7614(label, position)
#else
void func_001E7614(s32, s128, s32);
#define PLACE_LABEL(label, position) func_001E7614(label, position, 0)
#endif
void func_001E7708(s32, s128);
s32 func_00252B3C(s32, const char *, s32, s32);
s32 func_00252C18(s32);
s32 func_00252E1C(void);
void func_00255B34(void);
void func_002565D8(void *);
void func_00256620(void *);
void func_002569E0(void *, s32);
void func_0026CD6C(f32);
void func_0026DD4C(void *, s32);
void func_0026DDC8(void *);
void func_0026DF50(void *);
s32 func_0028843C(s32);
void func_00288498(s32, s32, s32);
/* The card file name. The later versions choose it by the language. */
#ifdef VERSION_SCPS_15096
extern s32 D_006923B0;
#define CARD_FILE_NAME D_006923B0
#else
s32 func_0029BC38(void);
#define CARD_FILE_NAME func_0029BC38()
#endif
void func_002ABCA0(s32, f32, f32);
void func_002B43A0(void *, const char *, const char *, s32);
void func_002B44C4(void *, const char *);
void func_002B4EC4(void *, const char *, f32, f32, f32);
void func_002B5588(void *);
void func_002B574C(void *, const char *);
void func_002B5AB0(void *);
void func_002B5AFC(void *, s32);
void func_002B8354(s32, f32, f32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
/* The later versions name the folder and the file of the pictures. */
#ifdef VERSION_SCPS_15096
void func_0038C1A0(void *, s32);
static inline void loadStatic(void *group, s32 bank) { func_0038C1A0(group, bank); }
#else
void func_0038C1A0(void *, s32, const char *, const char *);
static inline void loadStatic(void *group, s32 bank) { func_0038C1A0(group, bank, "/static", "ui_static"); }
#endif
void func_0038C444(void *, s32);
void func_0038C44C(void *, f32, f32, f32);
void func_0038C618(void *, f32, f32);
void func_00530E54(void *, s32);
void func_00530F64(void *, s32);
void func_00531A54(void *);
void func_00532014(void *, void *, void *, void *, void *, void *);
void func_0053217C(void *, void *, void *, s32, s32, s32);
extern s32 D_006A3318;
extern s32 D_006A331C;
extern s8 D_0072C798;
extern s32 D_00771530;

struct CardWidget {
    char pad[0x24];
    _Bool enabled;
};
struct CardWidgetLinks {
    char pad[0x100];
    struct CardWidget *first, *second;
};
/* Set up the US memory-card screen and attach its controls on the first update. */
void func_0053141C(u8 *screen)
{
    void *resource;
    s128 scale, position;
    s32 resourceManager;
    void *face;
    void *base;
    void *baseGroup;
    void *staticGroup;
    void *lowerDisplay;
    void *upperDisplay;
    void *menu;

    if (M2C_FIELD(screen, u8 *, 6) == 0) {
        M2C_FIELD(screen, s32 *, 0x1C) = 0;
        M2C_FIELD(screen, s8 *, 0xC) = 1;
        M2C_FIELD(screen, s32 *, 8) = 0;
        if (M2C_FIELD(screen, s32 *, 0x10) == 0) {
            if (D_006A3318 != 0) {
                func_002ABCA0(D_006A3318, 0.0f, 0.03f);
            }
            if (D_006A331C != 0) {
                func_002B8354(D_006A331C, 0.0f, 0.03f);
            }
        }
        func_00255B34();
        resourceManager = func_00252E1C();
        func_0026DD4C(&resource, func_00252B3C(resourceManager, "/etc/memorycard/ui.pck.sz",
                                               func_00252C18(resourceManager), 0));
        func_0026DF50(&resource);
        func_0026DDC8(&resource);
        if (func_0028843C(1) != 0) {
            M2C_FIELD(screen, s8 *, 0x2C) = 0;
        } else {
            func_00288498(1, 0x40, 0x40);
            M2C_FIELD(screen, s8 *, 0x2C) = 1;
        }
        func_00288498(0x1D, 0x40, 0x40);
        lowerDisplay = screen + 0x30;
        func_00288498(0x1E, 0x40, 0x40);

        position = m2c_ee_vec4_bits(48.0f, 290.0f, 1.0f, 1.0f);

        M2C_FIELD(screen, s128 *, 0x30) = position;
        if (func_0037052C(M2C_FIELD(screen, s32 *, 0x70)) & 0xFF) {
            PLACE_LABEL(func_003704E8(M2C_FIELD(screen, s32 *, 0x70)), position);
        }

        scale = m2c_ee_vec4_bits(0.75f, 0.75f, 1.0f, 1.0f);
        M2C_FIELD(screen, s128 *, 0x40) = scale;
        if (func_0037052C(M2C_FIELD(screen, s32 *, 0x70)) & 0xFF) {
            func_001E7708(func_003704E8(M2C_FIELD(screen, s32 *, 0x70)), scale);
        }
        func_002B574C(lowerDisplay, "memorycard");
        M2C_FIELD(screen, s8 *, 0x78) = 0;
        if (func_0037052C(M2C_FIELD(screen, s32 *, 0x70)) & 0xFF) {
            func_001E744C(func_003704E8(M2C_FIELD(screen, s32 *, 0x70)), 0);
        }
        {
            register int visible asm("t6") = 1;
            M2C_FIELD(screen, s8 *, 0x7C) = visible;
        }
        upperDisplay = screen + 0x80;
        func_002B5AFC(lowerDisplay, 0);

        position = m2c_ee_vec4_bits(48.0f, 80.0f, 1.0f, 1.0f);
        M2C_FIELD(screen, s128 *, 0x80) = position;
        if (func_0037052C(M2C_FIELD(screen, s32 *, 0xC0)) & 0xFF) {
            PLACE_LABEL(func_003704E8(M2C_FIELD(screen, s32 *, 0xC0)), position);
        }
        M2C_FIELD(screen, s128 *, 0x90) = scale;
        if (func_0037052C(M2C_FIELD(screen, s32 *, 0xC0)) & 0xFF) {
            func_001E7708(func_003704E8(M2C_FIELD(screen, s32 *, 0xC0)), scale);
        }
        func_002B574C(upperDisplay, "memorycard");
        func_002B5AFC(upperDisplay, 0);
        if (M2C_FIELD(screen, s32 *, 0x10) != 1) {
            baseGroup = screen + 0x230;
            func_002B43A0(baseGroup, "etc/memorycard", "ui_memcard_base", 0x1E);
            func_002B43A0(screen + 0x290, "etc/memorycard", "ui_memcard_main", 0x1E);
            func_002B43A0(screen + 0x2F0, "etc/memorycard", "ui_memcard_survival", 0x1E);
            func_002B43A0(screen + 0x3B0, "etc/memorycard", "ui_memcard_help", 0x1E);
            func_002B43A0(screen + 0x470, "etc/memorycard", "ui_memcard_retsave", 0x1E);
            func_002B44C4(baseGroup, "face");
        }
        func_002B43A0(screen + 0x350, "etc/memorycard", "ui_memcard_window", 0x1E);
        func_002B43A0(screen + 0x410, "etc/memorycard", "ui_memcard_yesno", 0x1E);
        staticGroup = screen + 0x4D0;
        loadStatic(staticGroup, 0x1E);
        func_0038C444(staticGroup, 0);
        menu = screen + 0xD0;
        base = screen + 0x230;
        func_0038C618(staticGroup, 1.0f, 0.2f);
        func_0038C44C(staticGroup, 0.5f, 0.5f, 0.0f);
        func_002B5588(screen + 0x290);
        func_002B5588(screen + 0x2F0);
        M2C_FIELD(screen, s8 *, 0x2B4) = 0;
        M2C_FIELD(screen, s64 *, 0x2E0) |= 4;
        M2C_FIELD(screen, s64 *, 0x340) |= 4;
        M2C_FIELD(screen, s8 *, 0x314) = 0;
        M2C_FIELD(screen, s32 *, 0x370) = 1;
        M2C_FIELD(screen, s32 *, 0x3D0) = 1;
        M2C_FIELD(screen, s8 *, 0x375) = 0;
        M2C_FIELD(screen, s8 *, 0x3D5) = 0;
        M2C_FIELD(screen, s8 *, 0x434) = 0;
        M2C_FIELD(screen, s8 *, 0x494) = 0;
        func_00531A54(screen + 0x188);
        func_0053217C(menu, staticGroup, base, M2C_FIELD(screen, s32 *, 0x10) != 2,
                      M2C_FIELD(screen, s32 *, 0x10) != 3, M2C_FIELD(screen, s32 *, 0x10) != 2);
        func_00532014(screen + 0xF0, screen + 0x188, staticGroup, base, screen + 0x290, screen + 0x2F0);
        func_00530F64(menu, 0);
        func_00530E54(screen + 0xF0, 0);
        face = M2C_FIELD(screen, void **, 0xFC);
        M2C_FIELD(face, s64 *, 0x40) = 0;
        func_002B44C4(face, "face");
        func_002B4EC4(M2C_FIELD(screen, void **, 0xFC), "w", 0.5f, 0.5f, 0.5f);
        ((struct CardWidgetLinks *)screen)->first->enabled = 0;
        ((struct CardWidgetLinks *)screen)->second->enabled = 0;
        func_002B5AB0(screen + 0x110);
        if (D_0072C798 == 0) {
            func_002565D8(&D_00771530);
            D_0072C798 = 1;
        }
        {
            void *manager = &D_00771530;
            func_002569E0(manager, CARD_FILE_NAME);
        }
        if (D_0072C798 == 0) {
            func_002565D8(&D_00771530);
            D_0072C798 = 1;
        }
        func_00256620(&D_00771530);
        if (M2C_FIELD(screen, s32 *, 0x10) != 0) {
            func_0026CD6C(0.5f);
        }
        M2C_FIELD(screen, u8 *, 6) = 1U;
    }
}
