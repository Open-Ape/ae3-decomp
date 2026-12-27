/*
 * The switches of the developers (see the header): their file, their menu, and the button that shows or hides all displays.
 */
#include "game/system/preference.h"
#include "game/files/file_system.h"
#include "game/system/memory_manager.h"
#include "game/system/pad_input.h"
#include "game/system/region.h"
#include "game/system/xml_reader.h"

extern "C" {
extern PadInputs pads_states;
extern u8 preference_menuClosed;
extern const char *D_0063526C;      /* the first argument of the program: the name of the developer */

int sprintf(char *out, const char *format, ...);
int strcmp(const char *a, const char *b);
void *memcpy(void *to, const void *from, u32 bytes);
void FlushCache(s32 operation);
simd::Octaword Octaword_fromText(const char *text);
}

/* Reads the file: collects the text of each element and sets a switch at its end. */
struct PreferenceReader : XmlReader {
    char text[0x400];           /* 0x008: of the present element */
    u32 length;                 /* 0x408 */

    PreferenceReader()
    {
        text[0] = 0;
        length = 0;
    }
    virtual ~PreferenceReader() {}
    virtual void onElementBegin(const char *name, const char **attributes);
    virtual void onElementEnd(const char *name);
    virtual void onText(const char *text, s32 length);
    virtual void onComment(const char *) {}
    virtual void onProcessingInstruction(const char *, const char *) {}
};

/* Waits for a request and gives it up. Returns its result, -1 for an error. */
#define FINISH(files, request, result, started) \
    if (!(started) || !FileSystem_wait(files, request, true, 0) || !getResult(files, request, &result)) \
        result = -1; \
    FileSystem_release(files, request);

static inline bool getResult(FileSystem *files, s32 request, s32 *result)
{
    return FileSystem_getResult(files, request, result);
}

void Preference::initialize()
{
    char path[0x80];
    FileInfo info;
    s32 number;
    s32 result;

    if (game_buildKind != BUILD_DEVELOPMENT)
        return;
    preference_setDefaults();
    sprintf(path, "preference/%s.xml", D_0063526C);
    FileSystem *files = fileSystem();
    s32 *request = &number;
    FlushCache(0);
    FINISH(files, number, result, FileSystem_getInfo(files, request, path, &info))
    if (result < 0)
        return;
    void *file = MemoryManager_allocate(info.size, "preference file", __PRETTY_FUNCTION__);
    FlushCache(0);
#ifdef VERSION_SCPS_15096
    FINISH(files, number, result, FileSystem_readFile(files, request, path, file, 0, info.size))
#else
    FINISH(files, number, result, FileSystem_readFile(files, request, path, file, 0, info.size, false))
#endif
    if (result >= 0) {
        PreferenceReader reader;
        XmlReader_parse(&reader, (const char *)file, info.size, true);
    }
    MemoryManager_free(file);
}

extern "C" {

void preference_setDefaults()
{
    preference_show_pa = true;
    preference_temporal_console = true;
    preference_message_console = true;
    preference_hide_message = true;
    preference_status_console = true;
}
}

void PreferenceReader::onElementBegin(const char *, const char **)
{
    text[0] = 0;
    length = 0;
}

#define SWITCH(element, variable) \
    else if (strcmp(name, element) == 0) \
        variable = strcmp(text, "true") == 0;

void PreferenceReader::onElementEnd(const char *name)
{
    if (strcmp(name, "my:show_pa") == 0)
        preference_show_pa = strcmp(text, "true") == 0;
    SWITCH("my:detailed_pa", preference_detailed_pa)
    SWITCH("my:show_occlusion", preference_show_occlusion)
    SWITCH("my:show_region", preference_show_region)
    SWITCH("my:show_navigation", preference_show_navigation)
    SWITCH("my:monkey_debug", preference_monkey_debug)
    SWITCH("my:detailed_monkey", preference_detailed_monkey)
    SWITCH("my:enemy_debug", preference_enemy_debug)
    SWITCH("my:boss_debug", preference_boss_debug)
    SWITCH("my:trap_debug", preference_trap_debug)
    SWITCH("my:show_wall", preference_show_wall)
    SWITCH("my:show_sensor", preference_show_sensor)
    SWITCH("my:detailed_collision", preference_detailed_collision)
    SWITCH("my:temporal_console", preference_temporal_console)
    SWITCH("my:message_console", preference_message_console)
    SWITCH("my:hide_message", preference_hide_message)
    SWITCH("my:status_console", preference_status_console)
    SWITCH("my:scroll_console", preference_scroll_console)
    SWITCH("my:verbose_message", preference_verbose_message)
    SWITCH("my:darken_screen", preference_darken_screen)
    SWITCH("my:hide_cockpit", preference_hide_cockpit)
    SWITCH("my:photo_mode", preference_photo_mode)
    SWITCH("my:check_navigation", preference_check_navigation)
    SWITCH("my:prefer_female", preference_prefer_female)
    SWITCH("my:disable_se", preference_disable_se)
    SWITCH("my:disable_bgm", preference_disable_bgm)
    SWITCH("my:disable_preload", preference_disable_preload)
    SWITCH("my:prefer_wide", preference_prefer_wide)
    SWITCH("my:pseudo_wide", preference_pseudo_wide)
    SWITCH("my:use_dtv", preference_use_dtv)
    SWITCH("my:overscan_dtv", preference_overscan_dtv)
    else if (strcmp(name, "my:favorite_area") == 0)
        preference_favorite_area = Octaword_fromText(text);
    else if (strcmp(name, "my:terminal_filter") == 0)
        return;
    SWITCH("my:inf_dress", preference_inf_dress)
}

/* Text that does not fit is left out. */
void PreferenceReader::onText(const char *more, s32 count)
{
    if (length + count < sizeof(text) - 1) {
        memcpy(text + length, more, count);
        length += count;
        text[length] = 0;
    }
}

extern "C" {

void preference_update()
{
    if (game_buildKind == BUILD_DEVELOPMENT) {
        bool on = true;
        s32 pressed = pads_states.first.pressed & PAD_SELECT;
        if (pressed) {
            s32 held = pads_states.first.held & PAD_L1;
            if (!held) {
                if (preference_hideAll) {
                    preference_hideAll = false;
                } else if (preference_showAll) {
                    preference_showAll = false;
                    preference_hideAll = on;
                } else {
                    preference_showAll = on;
                }
            }
        }
    }
}

/* An empty function next to those for the menu of the developers' switches; nothing calls it. */
/* Empty, and nobody calls it. */
void preference_doNothing()
{
}

/* Whether the menu of preference_openMenu is still open. Nobody calls it. */
s32 preference_isMenuOpen()
{
    return preference_menuClosed ^ 1;
}

/* The constructor of preference_favorite_area, which does nothing. */
void preference_initGlobals(s32 construct, s32 priority)
{
}

void preference_construct()
{
    preference_initGlobals(1, 0xFFFF);
}
}
