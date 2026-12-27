#ifndef GAME_MENUS_MEMORY_CARD_MENU_H
#define GAME_MENUS_MEMORY_CARD_MENU_H

#include "game/types.h"

struct CardCursor;
struct CardPanel;

/* 0x560 bytes. Table of virtual functions: MemoryCardMenu_vtable. */
typedef struct MemoryCardMenu {
    const void *vtable;                 /* 0x00 */
    u8 unknown_4;                       /* 0x04 */
    u8 active;                          /* 0x05 */
    u8 unknown_6;                       /* 0x06 */
    u8 pad07[0x8 - 0x7];
    s32 state;                          /* 0x08 */
    b8 entered;                         /* 0x0C */
    u8 pad0D[0x10 - 0xD];
    s32 mode;                           /* 0x10 */
    void *unknown_14;                   /* 0x14 */
    void *unknown_18;                   /* 0x18 */
    s32 unknown_1C;                     /* 0x1C */
    f32 timer;                          /* 0x20 */
    b8 warned;                          /* 0x24 */
    u8 pad25[0x28 - 0x25];
    const char *next;                   /* 0x28 */
    s8 unknown_2C;                      /* 0x2C */
    u8 pad2D[0x30 - 0x2D];
    SimdVector message;                 /* 0x30: also message_place */
    SimdVector message_size;            /* 0x40 */
    char message_styleName[32];         /* 0x50 */
    s32 message_handle;                 /* 0x70 */
    f32 message_opacity;                /* 0x74 */
    b8 message_stays;                   /* 0x78 */
    b8 message_instant;                 /* 0x79 */
    b8 message_fadesIn;                 /* 0x7A */
    b8 message_visible;                 /* 0x7B */
    b8 message_showsNextPage;           /* 0x7C */
    b8 message_centred;                 /* 0x7D */
    u8 pad7E[0x80 - 0x7E];
    SimdVector warning;                 /* 0x80: also warning_place */
    SimdVector warning_size;            /* 0x90 */
    char warning_styleName[32];         /* 0xA0 */
    s32 warning_handle;                 /* 0xC0 */
    f32 warning_opacity;                /* 0xC4 */
    b8 warning_stays;                   /* 0xC8 */
    b8 warning_instant;                 /* 0xC9 */
    b8 warning_fadesIn;                 /* 0xCA */
    b8 warning_visible;                 /* 0xCB */
    b8 warning_showsNextPage;           /* 0xCC */
    b8 warning_centred;                 /* 0xCD */
    u8 padCE[0xD0 - 0xCE];
    u8 choice;                          /* 0xD0 */
    u8 unknown_D1;                      /* 0xD1 */
    u8 unknown_D2;                      /* 0xD2 */
    u8 unknown_D3;                      /* 0xD3 */
    s32 unknown_D4;                     /* 0xD4 */
    s32 unknown_D8;                     /* 0xD8 */
    void *unknown_DC;                   /* 0xDC */
    s32 choice_selected;                /* 0xE0 */
    f32 unknown_E4;                     /* 0xE4 */
    u8 padE8[0xF0 - 0xE8];
    u8 select;                          /* 0xF0: also select_active */
    u8 padF1[0xF4 - 0xF1];
    void *select_card;                  /* 0xF4 */
    struct CardCursor *select_cursor;   /* 0xF8 */
    struct CardPanel *select_base;      /* 0xFC */
    struct CardPanel *select_main;      /* 0x100 */
    struct CardPanel *select_survival;  /* 0x104 */
    u8 pad108[0x110 - 0x108];
    SimdVector select_label;            /* 0x110: also select_label_place */
    SimdVector select_label_size;       /* 0x120 */
    char select_label_styleName[32];    /* 0x130 */
    s32 select_label_handle;            /* 0x150 */
    f32 select_label_opacity;           /* 0x154 */
    b8 select_label_stays;              /* 0x158 */
    b8 select_label_instant;            /* 0x159 */
    b8 select_label_fadesIn;            /* 0x15A */
    b8 select_label_visible;            /* 0x15B */
    b8 select_label_showsNextPage;      /* 0x15C */
    b8 select_label_centred;            /* 0x15D */
    u8 pad15E[0x160 - 0x15E];
    s32 select_index;                   /* 0x160 */
    s32 select_percent;                 /* 0x164 */
    b8 select_isSurvival;               /* 0x168 */
    u8 pad169[0x170 - 0x169];
    s32 loader;                         /* 0x170 */
    s32 loader_task;                    /* 0x174 */
    s32 unknown_178;                    /* 0x178 */
    void *unknown_17C;                  /* 0x17C */
    s32 loader_kind;                    /* 0x180 */
    s8 loader_unk14;                    /* 0x184 */
    u8 pad185[0x188 - 0x185];
    s32 saver;                          /* 0x188: also saver_operation */
    s32 saver_step;                     /* 0x18C */
    s32 saver_unknown08;                /* 0x190 */
    s32 saver_index;                    /* 0x194 */
    void *saver_files;                  /* 0x198 */
    void *saver_chosen;                 /* 0x19C */
    s32 saver_fileCount;                /* 0x1A0 */
    void *saver_iconSys;                /* 0x1A4 */
    s32 saver_iconSysSize;              /* 0x1A8 */
    void *saver_icon;                   /* 0x1AC */
    s32 saver_iconSize;                 /* 0x1B0 */
    void *saver_backup;                 /* 0x1B4 */
    u8 *saver_work;                     /* 0x1B8 */
    b8 *saver_loaded;                   /* 0x1BC */
    b8 *saver_saved;                    /* 0x1C0 */
    u8 saver_resume;                    /* 0x1C4 */
    u8 saver_found;                     /* 0x1C5 */
    u8 saver_hasIcon;                   /* 0x1C6 */
    u8 saver_hasIconSys;                /* 0x1C7 */
    s32 saver_error;                    /* 0x1C8 */
    u8 pad1CC[0x1D0 - 0x1CC];
    s32 saver_slots;                    /* 0x1D0 */
    u8 unknown_1D4;                     /* 0x1D4 */
    u8 pad1D5[0x1D8 - 0x1D5];
    s64 unknown_1D8;                    /* 0x1D8 */
    u8 pad1E0[0x250 - 0x1E0];
    s32 unknown_250;                    /* 0x250 */
    u8 pad254[0x255 - 0x254];
    u8 unknown_255;                     /* 0x255 */
    u8 pad256[0x2B4 - 0x256];
    s8 unknown_2B4;                     /* 0x2B4 */
    u8 pad2B5[0x2E0 - 0x2B5];
    s64 unknown_2E0;                    /* 0x2E0 */
    u8 pad2E8[0x314 - 0x2E8];
    s8 unknown_314;                     /* 0x314 */
    u8 pad315[0x340 - 0x315];
    s64 unknown_340;                    /* 0x340 */
    u8 pad348[0x370 - 0x348];
    s32 unknown_370;                    /* 0x370 */
    u8 pad374[0x375 - 0x374];
    s8 unknown_375;                     /* 0x375 */
    u8 pad376[0x3D0 - 0x376];
    s32 unknown_3D0;                    /* 0x3D0 */
    u8 pad3D4[0x3D5 - 0x3D4];
    s8 unknown_3D5;                     /* 0x3D5 */
    u8 pad3D6[0x434 - 0x3D6];
    s8 unknown_434;                     /* 0x434 */
    u8 pad435[0x494 - 0x435];
    s8 unknown_494;                     /* 0x494 */
    u8 pad495[0x4D0 - 0x495];
    SimdVector cursor;                  /* 0x4D0 */
    u8 pad4E0[0x560 - 0x4E0];
} MemoryCardMenu;

#endif
