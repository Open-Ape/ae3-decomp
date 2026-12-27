/*
 * The menu with the switches of the developers. It stands alone because it matches only with -fno-gcse.
 */
#include "game/system/debug_menu_window.h"
#include "game/system/preference.h"

/* Entries for any menu; their functions stand where they were used first. */

struct LabelledItem : DebugMenuItem {
    LabelledItem(const char *text) { label = text; }
};

/* A line between the entries; the cursor passes over it. */
struct DebugMenuHeadline : LabelledItem {
    DebugMenuHeadline(const char *text) : LabelledItem(text) {}
    virtual DebugMenuItem *clone();
    virtual s32 isEnabled();
};

/* Shows a variable as on or off; LEFT and RIGHT change it. */
struct DebugMenuSwitch : LabelledItem {
    bool *const variable;       /* 0x8 */

    DebugMenuSwitch(const char *text, bool *variable) : LabelledItem(text), variable(variable) {}
    virtual DebugMenuItem *clone();
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *buffer);
};

extern bool preference_menuClosed;

struct PreferenceMenuClosed : DebugMenuAction {
    s32 unused;

    virtual DebugMenuAction *clone() { return new PreferenceMenuClosed; }
    virtual void run() { preference_menuClosed = true; }
};

/* matching device: DebugMenuItems with its constructor and destructor called from inline functions. */
extern "C" void _ZN14DebugMenuItemsC1Ev(DebugMenuItems *self);
extern "C" void _ZN14DebugMenuItemsD1Ev(DebugMenuItems *self);

struct ItemList {
    struct OwnedItems *items;

    ItemList() { _ZN14DebugMenuItemsC1Ev((DebugMenuItems *)this); }
    ~ItemList() { _ZN14DebugMenuItemsD1Ev((DebugMenuItems *)this); }
};

static inline void add(ItemList &items, const DebugMenuItem &item)
{
    DebugMenuItems_add((DebugMenuItems *)&items, (DebugMenuItem *)&item);
}

static inline void onClose(DebugMenu *menu, const DebugMenuAction &action)
{
    DebugMenu_onWindowClose(menu, (DebugMenuAction *)&action);
}

#define TITLE(text) add(items, DebugMenuHeadline(text))
#define SWITCH(text, variable) add(items, DebugMenuSwitch(text, &variable))

extern "C" void preference_openMenu()
{
    ItemList items;
    TITLE("-- システム情報表示 -----------------");               /* system */
    SWITCH("パフォーマンス", preference_show_pa);
    SWITCH("パフォーマンス詳細", preference_detailed_pa);
    SWITCH("遮蔽面", preference_show_occlusion);
    SWITCH("リージョン状態", preference_show_region);
    TITLE("-- ゲーム情報表示 -------------------");               /* game */
    SWITCH("ナビゲーション", preference_show_navigation);
    SWITCH("サルデバッグ", preference_monkey_debug);
    SWITCH("サルデバッグ（詳細）", preference_detailed_monkey);
    SWITCH("エネミーデバッグ", preference_enemy_debug);
    SWITCH("ボスデバッグ", preference_boss_debug);
    SWITCH("仕掛けデバッグ", preference_trap_debug);
    TITLE("-- コリジョン表示 -------------------");               /* collision */
    SWITCH("Wall(地形)", preference_show_wall);
    SWITCH("Sensor(接触)", preference_show_sensor);
    SWITCH("詳細表示", preference_detailed_collision);
    TITLE("-- コンソール表示 -------------------");               /* consoles */
    SWITCH("左画面", preference_temporal_console);
    SWITCH("右画面", preference_message_console);
    SWITCH("自動OFF", preference_hide_message);
    SWITCH("ステータス", preference_status_console);
    SWITCH("スクロール", preference_scroll_console);
    SWITCH("詳細情報", preference_verbose_message);
    SWITCH("背景を暗く", preference_darken_screen);
    TITLE("-- その他 ---------------------------");               /* others */
    SWITCH("コックピットを隠す", preference_hide_cockpit);
    SWITCH("写真撮影モード", preference_photo_mode);
    SWITCH("ナビゲーションチェック", preference_check_navigation);
    if (DebugMenu_isOpen(debugMenu_get())) {
        /* matching device: reserve s4. The value is not used. */
        register int scratch asm("s4");
        asm volatile("" : "=r"(scratch));
        DebugMenu_push(debugMenu_get(), 24, 20, 300, 412, (DebugMenuItems *)&items);
    } else {
        DebugMenu_open(debugMenu_get(), 24, 20, 300, 412, (DebugMenuItems *)&items);
    }
    DebugMenu_setTitle(debugMenu_get(), "プレファレンス");             /* preferences */
    preference_menuClosed = false;
    onClose(debugMenu_get(), PreferenceMenuClosed());
}
