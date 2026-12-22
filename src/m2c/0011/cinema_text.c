#include "cinema_state.h"
#include "record_state.h"
#include "m2c_ee_packed.h"

/* Layout and phase names are provisional. */
typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *D_006A5B08;
extern int D_0072DF8C;
extern char D_006C53B0[];
extern void func_0038ADB4(MenuManager *);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void *func_00497C90(int);
extern int func_001256E0(void *);
extern void *func_00498A38(int);
extern void func_0038D0A8(void *, int, float, float, float, float);
extern void func_0038B048(MenuManager *, int);
extern void *func_00498AB8(int);
extern void func_00123834(void *);

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

extern s8 D_0072C798;
extern char D_00771530[];
extern void func_002565D8(void *);
extern void func_00256640(void *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_00119500(void);
extern void func_0011AFF8(void);
extern CinemaName D_006C5580, D_006C56B0, D_006C56E0;
extern u8 D_0072E290, D_0072E2A1, D_0072E2A2;

static inline void ensure_request(void) {
    if (!D_0072C798) {
        func_002565D8(D_00771530);
        D_0072C798 = 1;
    }
}

static inline void setup(void) {
    ensure_request();
    func_00256640(D_00771530);
}

/* The retail handlers keep a local copy of the 32-byte cinema name.
 * Passing the globals through an inline function instead keeps their addresses
 * live across calls, changing the saved registers and address loads. */
enum TextAction { CLOSE_THEN_RETURN, SETUP_AND_CHAIN, CHAIN_ONLY, RETURN_THEN_CLOSE };

#define UPDATE_TEXT(key, label, accepted, action, next) do { \
    MenuManager *m = manager(); \
    if (start(cinema())) { \
        CinemaName copy; \
        CinemaName *name = &copy; \
        *name = (key); \
        func_0038B5C0(m, D_0072DF8C, D_006C53B0, label, name); \
        (accepted) = 0; \
    } \
    if (action == SETUP_AND_CHAIN) { \
        if (in_phase(cinema(), 0)) setup(); \
    } else { \
        cinema(); \
    } \
    if (in_phase(cinema(), 1) && func_001256E0(func_00497C90(0))) \
        (accepted) = 1; \
    if (in_phase(cinema(), 2)) \
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f); \
    if (in_phase(cinema(), 3) && (accepted)) { \
        if (action == SETUP_AND_CHAIN || action == CHAIN_ONLY) { \
            func_0013296C(cinema(), next); \
        } else if (action == RETURN_THEN_CLOSE) { \
            func_00123834(func_00498AB8(0)); \
            func_0038B048(m, D_0072DF8C); \
        } else { \
            func_0038B048(m, D_0072DF8C); \
            func_00123834(func_00498AB8(0)); \
        } \
    } \
} while (0)

extern CinemaName D_006C5810;
extern char D_006C5700[];
extern u8 D_0072E79D;
extern CinemaName D_006C5890;
extern u8 D_0072E7A5;
extern CinemaName D_006C59C0;
extern char D_006C59E0[];
extern u8 D_0072EC99;
extern CinemaName D_006C5A00;
extern char D_006C55A0[];
extern u8 D_0072EC9A;
extern CinemaName D_006C5B30;
extern char D_006C5B50[];
extern u8 D_0072ECA5;
extern CinemaName D_006C5B70;
extern char D_006C5B90[];
extern u8 D_0072ECA6;
extern CinemaName D_006C5BB0;
extern char D_006C5BD0[];
extern u8 D_0072ECA7;
extern CinemaName D_006C5D00;
extern u8 D_0072F188;

void func_0011D168(void) {
    UPDATE_TEXT(D_006C5810, D_006C5700, D_0072E79D, CLOSE_THEN_RETURN, NULL);
}

void func_0011D940(void) {
    UPDATE_TEXT(D_006C5890, D_006C5700, D_0072E7A5, CLOSE_THEN_RETURN, NULL);
}

void func_0011F4F4(void) {
    UPDATE_TEXT(D_006C59C0, D_006C59E0, D_0072EC99, CLOSE_THEN_RETURN, NULL);
}

void func_0011F728(void) {
    UPDATE_TEXT(D_006C5A00, D_006C55A0, D_0072EC9A, CLOSE_THEN_RETURN, NULL);
}

void func_001201D4(void) {
    UPDATE_TEXT(D_006C5B30, D_006C5B50, D_0072ECA5, CLOSE_THEN_RETURN, NULL);
}

void func_00120408(void) {
    UPDATE_TEXT(D_006C5B70, D_006C5B90, D_0072ECA6, CLOSE_THEN_RETURN, NULL);
}

void func_0012063C(void) {
    UPDATE_TEXT(D_006C5BB0, D_006C5BD0, D_0072ECA7, CLOSE_THEN_RETURN, NULL);
}

void func_00123488(void) {
    UPDATE_TEXT(D_006C5D00, D_006C55A0, D_0072F188, CLOSE_THEN_RETURN, NULL);
}

void func_0011A8FC(void) {
    UPDATE_TEXT(D_006C5580, D_006C55A0, D_0072E290, SETUP_AND_CHAIN, func_00119500);
}

void func_0011B3B8(void) {
    UPDATE_TEXT(D_006C56B0, D_006C55A0, D_0072E2A1, SETUP_AND_CHAIN, func_0011AFF8);
}

void func_0011B638(void) {
    UPDATE_TEXT(D_006C56E0, D_006C5700, D_0072E2A2, SETUP_AND_CHAIN, func_0011AFF8);
}

extern u8 D_00771540;
extern void func_00119D64(void);
extern void func_0011BB3C(void);
extern void func_0011E140(void);

static inline u8 ready(void) {
    ensure_request();
    return D_00771540;
}

static inline __attribute__((always_inline)) void wait_then_chain(void (*next)(void)) {
    start(cinema());
    if (in_phase(cinema(), 0))
        setup();
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && ready())
        func_0013296C(cinema(), next);
}

void func_0011A2A4(void) {
    wait_then_chain(func_00119D64);
}

void func_0011C82C(void) {
    wait_then_chain(func_0011BB3C);
}

void func_0011EC8C(void) {
    wait_then_chain(func_0011E140);
}

/* Callback names and field meanings are provisional. */
typedef void (*Callback)(void);
typedef struct {
    Callback first, second;
    u8 pad[13];
    u8 flag;
} Callbacks;

typedef struct { u8 pad[8]; int slot; s8 *record; } RecordOwner;
extern RecordOwner *D_006A5AAC;
extern char D_006C65B0[];
extern void func_0012FAC0(void *, int);
extern void func_00130318(void *);
extern void func_0012371C(void *);
extern void func_00123774(void *, int);
extern void func_0012377C(void *);
extern void func_0026CD6C(float);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_001274AC(void), func_0012766C(void);
extern void func_001294B0(void), func_00129640(void);
extern void func_0013E174(void), func_0013E2F0(void);
extern void func_00128A94(void), func_00128C1C(void);
extern void func_00127134(void);

static inline void update_phase_two(void) {
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
}

#define INSTALL_CALLBACKS(a, b, mode) do { \
    ((Callbacks *)func_00498AB8(0))->first = a; \
    ((Callbacks *)func_00498AB8(0))->second = b; \
    func_00123774(func_00498AB8(0), mode); \
    func_0012377C(func_00498AB8(0)); \
} while (0)

void func_00127348(void) {
    if (start(cinema())) {
        func_0012FAC0(D_006A5AAC, 0);
        func_00130318(D_006A5AAC);
        func_0012371C(func_00498AB8(0));
        ((Callbacks *)func_00498AB8(0))->flag = 1;
        INSTALL_CALLBACKS(func_001274AC, func_0012766C, 2);
    }
    update_phase_two();
}

void func_00129340(void) {
    if (start(cinema())) {
        func_0026CD6C(0.1f);
        func_0012FAC0(D_006A5AAC, 0);
        func_00130318(D_006A5AAC);
        func_0012371C(func_00498AB8(0));
        ((Callbacks *)func_00498AB8(0))->flag = 0;
        INSTALL_CALLBACKS(func_001294B0, func_00129640, 2);
    }
    update_phase_two();
}

void func_0013E01C(void) {
    if (start(cinema())) {
        func_0012FAC0(D_006A5AAC, 0);
        func_0012371C(func_00498AB8(0));
        ((Callbacks *)func_00498AB8(0))->flag = 0;
        INSTALL_CALLBACKS(func_0013E174, func_0013E2F0, 7);
    }
    update_phase_two();
}

void func_001285B8(void) {
    if (start(cinema())) {
        func_0012371C(func_00498AB8(0));
        INSTALL_CALLBACKS(func_00128A94, func_00128C1C, 6);
        func_0026CD6C(0.2f);
        func_00125F60(func_00497C90(0), 0, D_006C65B0, 0, -1.0f);
    }
    update_phase_two();
}

void func_00128734(void) {
    if (start(cinema())) {
        func_0012371C(func_00498AB8(0));
        INSTALL_CALLBACKS(func_00128A94, func_00128C1C, 3);
        func_0026CD6C(0.2f);
        func_00125F60(func_00497C90(0), 0, D_006C65B0, 0, -1.0f);
    }
    update_phase_two();
}

void func_00128C1C(void) {
    if (start(cinema())) {
        func_00498AB8(1);
        func_0013296C(cinema(), func_00127134);
    }
    update_phase_two();
}

extern void func_0012FB50(void *, int);
extern s8 *func_0012FB3C(void *);
extern void func_0026CCF0(float);
extern int func_0026CC60(void);
extern void func_0012389C(void *);
extern void func_001277A8(void), func_00129784(void);
extern void func_00129148(void), func_001288B0(void), func_00128F08(void);
extern void func_0013E464(void), func_0013F860(void);

void func_0012766C(void) {
    if (start(cinema())) {
        func_0012FB50(D_006A5AAC, 0);
        func_0012FAC0(D_006A5AAC, 1);
        func_0026CCF0(0.0f);
        func_0013296C(cinema(), func_001277A8);
    }
    update_phase_two();
}

void func_00129640(void) {
    if (start(cinema())) {
        func_0012FB50(D_006A5AAC, 0);
        func_0012FAC0(D_006A5AAC, 1);
        func_0026CCF0(0.1f);
        func_0013296C(cinema(), func_00129784);
    }
    update_phase_two();
}

void func_0012A878(void) {
    if (start(cinema())) {
        func_00498AB8(1);
        func_0013296C(cinema(), func_00129148);
        func_0026CCF0(0.1f);
    }
    update_phase_two();
}

void func_00128A94(void) {
    if (start(cinema())) {
        func_00498AB8(1);
        if (func_0012FB3C(D_006A5AAC)[2] != 5) {
            func_0013296C(cinema(), func_001288B0);
        } else {
            s8 *src = func_0012FB3C(D_006A5AAC);
            int value = src[0x70];
            D_006A5AAC->record[0x70] = value;
            func_0013296C(cinema(), func_00128F08);
        }
    }
    update_phase_two();
}

void func_0013E174(void) {
    if (start(cinema()))
        func_0026CCF0(0.1f);
    update_phase_two();
    if (in_phase(cinema(), 3) && !func_0026CC60()) {
        func_0013296C(cinema(), func_0013E464);
        func_0012389C(func_00498AB8(0));
    }
}

void func_0013E2F0(void) {
    if (start(cinema()))
        func_0026CCF0(0.1f);
    update_phase_two();
    if (in_phase(cinema(), 3) && !func_0026CC60()) {
        func_00498AB8(1);
        func_0013296C(cinema(), func_0013F860);
    }
}

typedef struct CinemaChoice CinemaChoice;
extern void _ZdlPv(void *);
extern void func_0038B954(MenuManager *, int, int);
extern void func_0038C780(CinemaChoice *);
extern void func_0038C7B4(CinemaChoice *, int, int, int);
extern void func_0038CB18(CinemaChoice *, s128);
extern void func_0038CB90(CinemaChoice *, int, float);
extern char D_00699D38[];
extern int func_0038AA78(void *, int);
extern void func_00362178(CinemaName *);
extern void func_0038CC98(CinemaChoice *);
extern void func_0038CCB0(CinemaChoice *);
extern int func_0038CC8C(CinemaChoice *);
extern void func_001237D4(void *);
extern void func_0038CA9C(CinemaChoice *);
extern void func_0038C7A0(CinemaChoice *);
extern void func_0011AB7C(void);

/* The five names share one aligned stack slot. The explicit confirmation
 * copy keeps the flag store ahead of both quadword stores on EE GCC. */
#define OPEN_CHOICE(m, name, title, label, choice) do { \
    CinemaChoice *item; \
    CinemaName *key = &name; \
    *key = title; \
    func_0038B5C0(m, D_0072DF8C, D_006C53B0, label, key); \
    func_0038B954(m, D_0072DF8C, 1); \
    item = _Znwj(0x30); \
    func_0038C780(item); \
    choice = item; \
    func_0038C7B4(choice, 0x1a, 1, 0); \
    func_0038CB18(choice, m2c_ee_vec4_bits(0, -0.1f, 0, 0)); \
    func_0038CB90(choice, 1, 1.0f); \
} while (0)

#define UPDATE_CHOICE(name, choice, accepted, ok, cancel, left, right) do { \
    if (in_phase(cinema(), 1)) { \
        if (func_0038AA78(D_00699D38, 0) == 5) { \
            CinemaName *key = &name; \
            accepted = 1; \
            __builtin_memcpy(key, &ok, sizeof(*key)); \
            func_00362178(key); \
        } else if (func_0038AA78(D_00699D38, 0) == 6) { \
            func_0038CB90(choice, 1, 0.2f); \
            name = cancel; \
            func_00362178(&name); \
        } else if (func_0038AA78(D_00699D38, 0) == 3) { \
            func_0038CB90(choice, 0, 0.2f); \
            name = left; \
            func_00362178(&name); \
        } else if (func_0038AA78(D_00699D38, 0) == 4) { \
            func_0038CB90(choice, 1, 0.2f); \
            name = right; \
            func_00362178(&name); \
        } \
        func_0038CC98(choice); \
    } \
    if (in_phase(cinema(), 2)) { \
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f); \
        func_0038CCB0(choice); \
    } \
} while (0)

#define CLOSE_CHOICE(choice) do { \
    CinemaChoice *item; \
    func_0038CA9C(choice); \
    item = choice; \
    if (item) { \
        func_0038C7A0(item); \
        _ZdlPv(item); \
    } \
} while (0)

#define CINEMA_CHOICE(title, label, choice, accepted, ok, cancel, left, right, finish, next) do { \
    CinemaName name; \
    MenuManager *m = manager(); \
    if (start(cinema())) { \
        OPEN_CHOICE(m, name, title, label, choice); \
        accepted = 0; \
    } \
    if (in_phase(cinema(), 0)) setup(); \
    UPDATE_CHOICE(name, choice, accepted, ok, cancel, left, right); \
    if (in_phase(cinema(), 3) && accepted) { \
        if (func_0038CC8C(choice)) { \
            finish(func_00498AB8(0)); \
            func_0038B048(m, D_0072DF8C); \
        } else { \
            func_0013296C(cinema(), next); \
        } \
        CLOSE_CHOICE(choice); \
    } \
} while (0)

extern CinemaName D_006C53E0, D_006C5400, D_006C5420, D_006C5440, D_006C5460;
extern char D_006C5480[];
extern CinemaChoice *D_0072DF9C;
extern u8 D_0072DF99;

void func_001198E8(void) {
    CINEMA_CHOICE(D_006C53E0, D_006C5480, D_0072DF9C, D_0072DF99,
                  D_006C5400, D_006C5420, D_006C5440, D_006C5460, func_001237D4, func_0011AB7C);
}

extern CinemaName D_006C54C0, D_006C54E0, D_006C5500, D_006C5520, D_006C5540;
extern char D_006C5560[];
extern CinemaChoice *D_0072E28C;
extern u8 D_0072E288;

void func_0011A480(void) {
    CINEMA_CHOICE(D_006C54C0, D_006C5560, D_0072E28C, D_0072E288,
                  D_006C54E0, D_006C5500, D_006C5520, D_006C5540, func_001237D4, func_0011AB7C);
}

extern CinemaName D_006C55C0, D_006C55E0, D_006C5600, D_006C5620, D_006C5640;
extern char D_006C5660[];
extern CinemaChoice *D_0072E294;
extern u8 D_0072E291;

void func_0011AB7C(void) {
    CINEMA_CHOICE(D_006C55C0, D_006C5660, D_0072E294, D_0072E291,
                  D_006C55E0, D_006C5600, D_006C5620, D_006C5640, func_00123834, func_00119500);
}

typedef struct {
    char pad[0x10];
    u8 complete;
    char gap[0xF];
    int result;
    int reserved;
    int count;
    int unknown[2];
    int mode;
    int unknown38;
    int limit;
    int unknown40;
    int available;
} SaveRequest;

static inline SaveRequest *request(void) {
    ensure_request();
    return (SaveRequest *)D_00771530;
}

extern CinemaName D_006C5A30, D_006C5A50, D_006C5A70, D_006C5A90, D_006C5AB0;
extern char D_006C5AD0[];
extern CinemaChoice *D_0072ECA0;
extern u8 D_0072EC9B, D_0072EC9C;
extern void func_0011F728(void), func_0011FE80(void);

void func_0011F95C(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        OPEN_CHOICE(m, name, D_006C5A30, D_006C5AD0, D_0072ECA0);
        D_0072EC9B = 0;
        D_0072EC9C = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072EC9C = 1;
    }
    UPDATE_CHOICE(name, D_0072ECA0, D_0072EC9B, D_006C5A50, D_006C5A70, D_006C5A90, D_006C5AB0);
    if (in_phase(cinema(), 3) && D_0072EC9B) {
        if (D_0072EC9C) {
            func_0013296C(cinema(), func_0011F728);
        } else if (func_0038CC8C(D_0072ECA0)) {
            func_0013296C(cinema(), func_0011FE80);
        } else {
            func_0038B048(m, D_0072DF8C);
            func_00123834(func_00498AB8(0));
        }
        CLOSE_CHOICE(D_0072ECA0);
    }
}

extern void func_001190F4(void), func_0012A6B0(void), func_0012C534(void);
extern void func_00132974(CinemaState *);

void func_00118FD0(void) {
    if (start(cinema())) {
        D_0072DF8C = -1;
        func_0013296C(cinema(), func_001190F4);
    }
    update_phase_two();
}

void func_0012377C(void *owner) {
    func_0013296C(cinema(), func_00118FD0);
}

void func_0011CA08(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        func_0038B048(m, D_0072DF8C);
        func_001237D4(func_00498AB8(0));
    }
    update_phase_two();
}

void func_0012A410(void) {
    if (start(cinema())) {
        func_0012371C(func_00498AB8(0));
        INSTALL_CALLBACKS(func_0012A6B0, func_0012A878, 6);
        func_0026CD6C(0.1f);
    }
    update_phase_two();
}

void func_0012A560(void) {
    if (start(cinema())) {
        func_0012371C(func_00498AB8(0));
        INSTALL_CALLBACKS(func_0012A6B0, func_0012A878, 3);
        func_0026CD6C(0.1f);
    }
    update_phase_two();
}

void func_00131138(void) {
    if (start(cinema())) {
        func_00498AB8(1);
        func_0026CCF0(0.1f);
    }
    update_phase_two();
    if (in_phase(cinema(), 3) && !func_0026CC60())
        func_0013296C(cinema(), func_0012C534);
}

void func_001313F0(void) {
    update_phase_two();
    if (in_phase(cinema(), 3))
        func_00132974(cinema());
}

void func_001312B0(void) {
    if (start(cinema())) {
        func_0012371C(func_00498AB8(0));
        INSTALL_CALLBACKS(func_00131138, func_001313F0, 1);
    }
    update_phase_two();
}

extern void func_0013BC54(void), func_0012EAAC(void);
extern int D_007307B0;

void func_0013C550(void) {
    func_0013296C(cinema(), func_0013BC54);
}

void func_0014A510(void) {
    func_0013296C(cinema(), func_0012EAAC);
}

void func_0013F3EC(void) {
    if (start(cinema()))
        D_007307B0 = 0;
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0013F860);
}

typedef struct {
    u8 first;
    int mode;
    u8 a, b;
    int last;
} CinemaOptions;

extern void func_00123730(void *);
extern void func_00284230(CinemaOptions *);

void func_00130FB8(void) {
    if (start(cinema())) {
        CinemaOptions options;
        func_00123730(func_00498AB8(0));
        options.first = 0;
        options.mode = 1;
        options.a = 0;
        options.b = 0;
        options.last = 0;
        func_00284230(&options);
        func_0026CD6C(0.1f);
    }
    update_phase_two();
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_001312B0);
}

extern CinemaName D_006C58F0, D_006C5960;
extern char D_006C5910[];
extern u8 D_0072E7AD, D_0072EC90;
extern void func_0011DB74(void);

void func_0011DF08(void) {
    UPDATE_TEXT(D_006C58F0, D_006C5910, D_0072E7AD, RETURN_THEN_CLOSE, NULL);
}

void func_0011EE68(void) {
    UPDATE_TEXT(D_006C5960, D_006C55A0, D_0072EC90, CHAIN_ONLY, func_0011DB74);
}

extern void func_00125E90(void *, int);
extern void func_00124AA0(void *);
extern void func_00123D54(void *);
extern void func_0012397C(void *);
extern void _ZdlPv(void *);
extern void func_00118EDC(void *);
extern void func_00118E30(void *);
extern void func_00288530(int);
extern void *D_006A5A9C;
extern char D_006C6860[];
extern u8 D_0072F1F8;
extern void *D_0072F1F4;

void func_00129DE0(void) {
    if (start(cinema())) {
        func_00125F60(func_00497C90(0), 0, D_006C6860, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
        func_0026CCF0(0.3f);
    }
    if (in_phase(cinema(), 2) && D_0072F1F8)
        func_00124AA0(D_0072F1F4);
    if (in_phase(cinema(), 3) && !func_0026CC60()) {
        void *obj;
        func_00123D54(D_0072F1F4);
        obj = D_0072F1F4;
        if (obj) {
            func_0012397C(obj);
            _ZdlPv(obj);
        }
        func_0013296C(cinema(), func_0012C534);
        func_00118EDC(D_006A5A9C);
        func_00118E30(D_006A5A9C);
        func_00288530(15);
    }
}

extern void func_00126FE4(void);
extern void func_00128D3C(void);
extern int D_0072F1EC;
extern u8 D_0072F1D4;
extern void *D_0072F1D0;

void func_00128F08(void) {
    if (start(cinema())) {
        func_00125F60(func_00497C90(0), 0, D_006C65B0, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
        func_0026CCF0(0.3f);
        D_0072F1EC = 0;
    }
    if (in_phase(cinema(), 2)) {
        if (D_0072F1D4)
            func_00124AA0(D_0072F1D0);
        else
            func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        func_00126FE4();
        if (D_0072F1EC++ >= 30) {
            if (D_0072F1D4) {
                void *obj;
                func_00123D54(D_0072F1D0);
                obj = D_0072F1D0;
                if (obj) {
                    func_0012397C(obj);
                    _ZdlPv(obj);
                }
            }
            func_0013296C(cinema(), func_00128D3C);
            func_00118EDC(D_006A5A9C);
            func_00288530(15);
        }
    }
}

void func_00123370(void) {
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        func_0038B048(manager(), D_0072DF8C);
        func_001237D4(func_00498AB8(0));
    }
}

extern void *D_0072F338;
extern void func_00118D28(void *);
extern void func_0012E434(void);

void func_0012E2D0(void) {
    if (start(cinema())) {
        void *owner = D_006A5A9C;
        D_0072F338 = 0;
        func_00118D28(owner);
    }
    /* Each intermediate phase still ensures that the cinema state exists. */
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0012E434);
}

extern char D_006C89D8[], D_006C8A58[];
extern int D_00730378;
extern void *D_00730374;
extern void func_0038B320(MenuManager *, int, char *, char *);
extern void func_0038D9CC(void *, int);
extern void func_0013395C(void);

void func_001337DC(void) {
    MenuManager *m = manager();
    if (start(cinema()))
        func_0038B320(m, D_00730378, D_006C89D8, D_006C8A58);
    if (in_phase(cinema(), 2))
        func_0038D9CC(D_00730374, 8);
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0013395C);
}

extern char D_006C9970[];
extern int D_00730784;

void func_0013DC80(void) {
    if (start(cinema())) {
        func_00125F60(func_00497C90(0), 0, D_006C9970, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
        func_0026CCF0(0.3f);
        D_00730784 = 0;
    }
    cinema();
    if (in_phase(cinema(), 3) && D_00730784++ >= 20) {
        func_00288530(19);
        func_0013296C(cinema(), func_0012EAAC);
    }
}

extern CinemaName D_006C57A0;
extern char D_006C57C0[];
extern u8 D_0072E298, D_0072E790;
extern int D_0072E794;

void func_0011CB3C(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        if (D_0072E298) {
            CinemaName copy;
            CinemaName *name = &copy;
            *name = D_006C57A0;
            func_0038B5C0(m, D_0072DF8C, D_006C53B0, D_006C57C0, name);
            func_0038B954(m, D_0072DF8C, 1);
        }
        D_0072E794 = 0;
        D_0072E790 = 0;
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (func_001256E0(func_00497C90(0)) || D_0072E794++ >= 120)
            D_0072E790 = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072E790) {
        func_0038B048(m, D_0072DF8C);
        func_001237D4(func_00498AB8(0));
    }
}

/* The remaining save steps share a request, but each keeps its own error latch. */
extern char *func_00118F2C(void);
extern int func_0042BE90(char *, const char *, ...);
extern void func_002569E0(void *, char *);
extern void func_00256B50(void *, char *);
extern void func_00256BA4(void *, char *);
extern char D_006C5C28[], D_006C5C30[], D_006C5C38[], D_006C54A0[];
extern char D_006C5870[], D_006C5C48[], D_006C5C58[];
extern u8 D_0072ECA9, D_0072ECAA, D_0072ECAB, D_0072ECAC, D_0072ECAD;
extern void func_00120EB0(void), func_00121228(void), func_0012156C(void);
extern void func_001218B0(void), func_00121BF4(void);

extern CinemaName D_006C5BF0;
extern char D_006C5C10[];
extern u8 D_0072ECA8;
extern void func_00120B3C(void);

void func_00120870(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C5BF0;
        func_0038B5C0(m, D_0072DF8C, D_006C53B0, D_006C5C10, name);
        func_0038B954(m, D_0072DF8C, 1);
        D_0072ECA8 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072ECA8 = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        if (D_0072ECA8)
            func_0013296C(cinema(), func_0012063C);
        else
            func_0013296C(cinema(), func_00120B3C);
    }
}

/* The Japanese format strings already include the product code, and the icon file has another size. */
#ifdef VERSION_SCPS_15096
#define FORMAT_SAVE_PATH(dest, format, slot) func_0042BE90(dest, format, slot)
#define ICON_SIZE 0xAB38
#else
#define FORMAT_SAVE_PATH(dest, format, slot) func_0042BE90(dest, format, func_00118F2C(), slot)
#define ICON_SIZE 0xA966
#endif

void func_00120B3C(void) {
    char path[256];
    if (start(cinema())) {
        int slot = 10 + ((int *)func_00498AB8(0))[6];
        FORMAT_SAVE_PATH(path, D_006C5C28, slot);
        func_002569E0(request(), D_006C5C30);
        func_00256B50(request(), path);
        D_0072ECA9 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072ECA9 = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072ECA9)
            func_0013296C(cinema(), func_0012063C);
        else if (!request()->result)
            func_0013296C(cinema(), func_00121BF4);
        else
            func_0013296C(cinema(), func_00120EB0);
    }
}

void func_00120EB0(void) {
    char path[256], filename[64];
    if (start(cinema())) {
        int slot = 10 + ((int *)func_00498AB8(0))[6];
        FORMAT_SAVE_PATH(path, D_006C5C38, slot);
        func_002569E0(request(), path);
        {
            int file_slot = 10 + ((int *)func_00498AB8(0))[6];
            FORMAT_SAVE_PATH(filename, D_006C54A0, file_slot);
        }
        func_00256BA4(request(), filename);
        D_0072ECAA = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072ECAA = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072ECAA)
            func_0013296C(cinema(), func_0012063C);
        else if (!request()->result)
            func_0013296C(cinema(), func_00121228);
        else
            func_0013296C(cinema(), func_0012063C);
    }
}

/* The two failure paths must remain separate to reproduce the retail branches. */
#define SAVE_FILE_STEP(handler, file, failed, next) \
void handler(void) { \
    char path[256]; \
    if (start(cinema())) { \
        int slot = 10 + ((int *)func_00498AB8(0))[6]; \
        FORMAT_SAVE_PATH(path, D_006C5C38, slot); \
        func_002569E0(request(), path); \
        func_00256BA4(request(), file); \
        failed = 0; \
    } \
    if (in_phase(cinema(), 0)) { \
        setup(); \
        if (request()->mode != 2 || request()->count) \
            failed = 1; \
    } \
    if (in_phase(cinema(), 2)) \
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f); \
    if (in_phase(cinema(), 3) && request()->complete) { \
        if (failed) \
            func_0013296C(cinema(), func_0012063C); \
        else if (!request()->result) \
            func_0013296C(cinema(), next); \
        else \
            func_0013296C(cinema(), func_0012063C); \
    } \
}

/* time.bin */
SAVE_FILE_STEP(func_00121228, D_006C5870, D_0072ECAB, func_0012156C)
/* icon.sys */
SAVE_FILE_STEP(func_0012156C, D_006C5C48, D_0072ECAC, func_001218B0)
/* cinema.ico */
SAVE_FILE_STEP(func_001218B0, D_006C5C58, D_0072ECAD, func_00121BF4)
#undef SAVE_FILE_STEP

extern u8 D_0072ECAE;
extern void *D_006A3320 __attribute__((weak));
extern char D_006C5C68[], D_006C5C70[], D_006C5C88[];
extern void *func_0038FCC4(void *, char *, char *, char *);
extern void func_00256AD8(void *, char *, void *, int);
extern void func_00121F7C(void);

void func_00121BF4(void) {
    char path[256];
    if (start(cinema())) {
        int slot;
        void *icon;
        D_0072ECAE = 0;
        slot = 10 + ((int *)func_00498AB8(0))[6];
        FORMAT_SAVE_PATH(path, D_006C5C38, slot);
        func_002569E0(request(), path);
        if (!D_006A3320)
            D_006A3320 = _Znwj(1);
        icon = func_0038FCC4(D_006A3320, D_006C5C68, D_006C5C70, D_006C5C88);
        func_00256AD8(request(), D_006C5C58, icon, ICON_SIZE);
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072ECAE = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072ECAE)
            func_0013296C(cinema(), func_0012063C);
        else if (request()->result >= 0)
            func_0013296C(cinema(), func_00121F7C);
        else
            func_0013296C(cinema(), func_0012063C);
    }
}

extern CinemaName D_006C5CD0;
extern char D_006C5880[];
extern u8 D_0072F084;
typedef struct {
    u8 pad[3], flag;
    char gap[0x40], name[0x2B];
    u8 active;
    char tail[0x8C];
    int slot;
} CinemaRecord;
extern CinemaRecord D_0072F088;
extern void *func_0012FB04(void *);
extern void *func_0042B16C(void *, void *, int);
extern void *func_002716BC(void);
extern void func_003714A0(CinemaName *, void *, CinemaName *);

void func_00122F58(void) {
    char path[256];
    CinemaName name, copy;
    char filename[64];
    if (start(cinema())) {
        int slot = 10 + ((int *)func_00498AB8(0))[6];
        FORMAT_SAVE_PATH(path, D_006C5C38, slot);
        func_002569E0(request(), path);
        func_0042B16C(&D_0072F088, func_0012FB04(D_006A5AAC), 256);
        {
            void *text = func_002716BC();
            CinemaName *key = &copy;
            *key = D_006C5CD0;
            func_003714A0(&name, text, key);
        }
        func_0042BE90(D_0072F088.name, D_006C5880, &name);
        D_0072F088.active = 1;
        D_0072F088.flag = 0;
        D_0072F088.slot = 10 + ((int *)func_00498AB8(0))[6];
        D_0072F084 = 0;
        {
            int fileSlot = 10 + ((int *)func_00498AB8(0))[6];
            FORMAT_SAVE_PATH(filename, D_006C54A0, fileSlot);
        }
        func_00256AD8(request(), filename, &D_0072F088, 256);
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072F084 = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072F084)
            func_0013296C(cinema(), func_0012063C);
        else if (request()->result >= 0)
            func_0013296C(cinema(), func_00123370);
        else
            func_0013296C(cinema(), func_0012063C);
    }
}

#undef FORMAT_SAVE_PATH

extern CinemaName D_006C5680;
extern char D_006C53C0[];
extern u8 D_0072E2A0;
extern int D_0072E29C;
extern void func_0011B8C8(void);

void func_0011AFF8(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C5680;
        func_0038B5C0(m, D_0072DF8C, D_006C53B0, D_006C53C0, name);
        func_0038B954(m, D_0072DF8C, 1);
        D_0072E2A0 = 0;
        D_0072E29C = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode == 2)
            ensure_request();
    }
    cinema();
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072E29C++ >= 60) {
        if (D_0072E2A0) {
            func_0013296C(cinema(), func_0011B3B8);
        } else if (request()->mode != 2) {
            func_0013296C(cinema(), func_0011CA08);
        } else if (!request()->available) {
            func_0013296C(cinema(), func_0011CA08);
        } else {
            func_0013296C(cinema(), func_0011B8C8);
        }
    }
}

extern int D_0072DF84, D_0072DF88;
extern u8 D_0072E2A3;
extern int func_0012FAB8(void *);

void func_0011B8C8(void) {
    if (start(cinema())) {
        void *owner = D_006A5AAC;
        D_0072DF84 = 0;
        D_0072DF88 = func_0012FAB8(owner);
        D_0072E2A3 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072E2A3 = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        if (D_0072E2A3)
            func_0013296C(cinema(), func_0011B3B8);
        else {
            D_0072E298 = 0;
            func_0013296C(cinema(), func_0011BB3C);
        }
    }
}

extern CinemaName D_006C57E0;
extern char D_006C5780[];
extern u8 D_0072E79C;
extern int D_0072E798;
extern void func_0011D39C(void);

void func_0011CDB4(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C57E0;
        func_0038B5C0(m, D_0072DF8C, D_006C53B0, D_006C5780, name);
        func_0038B954(m, D_0072DF8C, 1);
        D_0072E79C = 0;
        D_0072E798 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072E79C = 1;
    }
    cinema();
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072E798++ >= 60) {
        if (D_0072E79C) {
            func_0013296C(cinema(), func_0011D168);
        } else if (request()->mode != 2) {
            func_0013296C(cinema(), func_0011D168);
        } else if (!request()->available) {
            func_0013296C(cinema(), func_0011D168);
        } else {
            func_0013296C(cinema(), func_0011D39C);
        }
    }
}

extern void func_00256A3C(void *);
extern CinemaName D_006C5AF0;
extern char D_006C5B10[];
extern u8 D_0072ECA4;

void func_0011FE80(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C5AF0;
        func_0038B5C0(m, D_0072DF8C, D_006C53B0, D_006C5B10, name);
        func_0038B954(m, D_0072DF8C, 1);
        func_00256A3C(request());
        D_0072ECA4 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072ECA4 = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072ECA4)
            func_0013296C(cinema(), func_001201D4);
        else if (!request()->result)
            func_0013296C(cinema(), func_00120870);
        else
            func_0013296C(cinema(), func_001201D4);
    }
}

extern CinemaName D_006C5990;
extern u8 D_0072EC98;
extern int D_0072EC94;

void func_0011F0A8(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C5990;
        func_0038B5C0(m, D_0072DF8C, D_006C53B0, D_006C53C0, name);
        func_0038B954(m, D_0072DF8C, 1);
        D_0072EC98 = 0;
        D_0072EC94 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072EC98 = 1;
    }
    cinema();
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072EC94++ >= 60) {
        if (D_0072EC98) {
            func_0013296C(cinema(), func_0011F728);
        } else if (request()->mode != 2) {
            func_0013296C(cinema(), func_0011F4F4);
        } else if (!request()->available) {
            func_0013296C(cinema(), func_0011F95C);
        } else if (request()->limit >= 157) {
            func_0013296C(cinema(), func_00120870);
        } else if (((u8 *)func_00498AB8(0))[0x1C]) {
            func_0013296C(cinema(), func_00120408);
        } else {
            func_0013296C(cinema(), func_00120870);
        }
    }
}

extern void func_001329F4(CinemaState *, int);
extern void func_001317A4(void *, int);
extern void func_00288498(int, int, int);
extern void func_00118E80(void *);
extern void func_00118DD4(void *);
extern void *D_006A5AA8;
extern int D_0072F1CC;

void func_00127134(void) {
    if (start(cinema())) {
        func_001329F4(cinema(), 0);
        func_001317A4(D_006A5AA8, 0);
        func_00288498(15, 16, 0);
        D_0072F1CC = 0;
        func_0026CD6C(0.1f);
        func_00118E80(D_006A5A9C);
        func_00125F60(func_00497C90(0), 0, D_006C65B0, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    /* Empty phase handlers still ensure the state exists. */
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3)) {
        func_00126FE4();
        func_0013296C(cinema(), func_00127348);
    }
}

void func_00129148(void) {
    if (start(cinema())) {
        func_001329F4(cinema(), 0);
        func_001317A4(D_006A5AA8, 0);
        func_00288498(15, 16, 0);
        func_00118DD4(D_006A5A9C);
        func_00118E80(D_006A5A9C);
    }
    cinema();
    cinema();
    update_phase_two();
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_00129340);
}

extern void func_0012A9A8(void);

void func_0012A6B0(void) {
    if (start(cinema())) {
        func_00498AB8(1);
        if (func_0012FB3C(D_006A5AAC)[2] != 5) {
            /* Retail branches to itself at 0x0012A744 for this record type. */
            for (;;) {}
        } else {
            s8 *src = func_0012FB3C(D_006A5AAC);
            int value = src[0x70];
            D_006A5AAC->record[0x70] = value;
        }
        func_0026CCF0(0.1f);
    }
    update_phase_two();
    if (in_phase(cinema(), 3) && !func_0026CC60())
        func_0013296C(cinema(), func_0012A9A8);
}

extern char D_006C9B30[];
extern void func_0013F220(void);

void func_0013F6F0(void) {
    if (start(cinema())) {
        INSTALL_CALLBACKS(func_0013F220, func_0013F3EC, 6);
        func_00125F60(func_00497C90(0), 0, D_006C9B30, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    update_phase_two();
}

extern CinemaName D_006C9BE0, D_006C9C00;
extern int func_003713F8(void *, CinemaName *);
extern void func_00371424(void *, CinemaName *, int);

void func_0013F4D8(void) {
    if (start(cinema())) {
        ((Callbacks *)func_00498AB8(0))->first = func_0013F220;
        ((Callbacks *)func_00498AB8(0))->second = func_0013F3EC;
        if (func_0012FB3C(D_006A5AAC)[0x7B] == 3) {
            void *text = func_002716BC();
            CinemaName name = D_006C9BE0;
            if (func_003713F8(text, &name) == 1) {
                void *target = func_002716BC();
                CinemaName key = D_006C9C00;
                func_00371424(target, &key, 2);
            }
        }
        if (func_0012FB3C(D_006A5AAC)[0x6F] >= 10)
            func_00123774(func_00498AB8(0), 4);
        else
            func_00123774(func_00498AB8(0), 5);
        func_0012377C(func_00498AB8(0));
        func_00125F60(func_00497C90(0), 0, D_006C9B30, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
    }
    update_phase_two();
}

extern int D_007307A8, D_007307AC;
extern CinemaName D_006C9BA0;
extern char D_006C9B10[], D_006C9BC0[];
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B260(MenuManager *, int, float, float);
extern void func_0038B164(MenuManager *, int, float);
extern void func_0013F860(void);

void func_0013F220(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        D_007307A8 = func_0038AE10(m, 4, 15);
        func_0038B260(m, D_007307A8, 0.1f, -0.2f);
        func_0038B164(m, D_007307A8, 0.0f);
        *name = D_006C9BA0;
        func_0038B5C0(m, D_007307A8, D_006C9B10, D_006C9BC0, name);
        D_007307AC = 0;
    }
    if (in_phase(cinema(), 3) && D_007307AC++ >= 120) {
        func_0038B048(m, D_007307A8);
        func_0013296C(cinema(), func_0013F860);
    }
}

extern int D_007303DC;

extern void func_001309FC(void *, int);
extern void func_00130BE8(void *);
extern void func_0038D4FC(void *);
extern void func_0041A3B0(void *);
extern void func_0012E614(void);

void func_0013395C(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        func_00125E90(func_00497C90(0), 8);
        func_0026CCF0(0.3f);
        D_007303DC = 0;
    }
    if (in_phase(cinema(), 2))
        func_0038D9CC(D_00730374, 8);
    if (in_phase(cinema(), 3) && D_007303DC++ >= 20) {
        void *sound;
        func_001309FC(D_006A5AAC, 99);
        func_00130BE8(D_006A5AAC);
        func_0038D4FC(D_00730374);
        sound = D_00730374;
        if (sound) {
            func_0038D4FC(sound);
            func_0041A3B0(sound);
        }
        func_0038B048(m, D_00730378);
        func_00288530(16);
        func_0013296C(cinema(), func_0012E614);
    }
}

extern void func_0012FAD8(void *, int);

void func_0013DE0C(void) {
    if (start(cinema())) {
        func_00288498(15, 16, 0);
        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 0);
        func_00118E80(D_006A5A9C);
        func_0012FAD8(D_006A5AAC, D_006A5AAC->slot);
        func_0026CD6C(0.2f);
    }
    cinema();
    cinema();
    update_phase_two();
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0013E01C);
}

extern char D_00730740[], D_006C9940[];
extern void func_0013D990(void);

void func_0013D7B8(void) {
    if (start(cinema())) {
        func_0026CD6C(0.3f);
        func_00288498(19, 16, 0);
        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 1);
        func_0042BE90(D_00730740, D_006C9940, func_0012FB3C(D_006A5AAC) + 4);
    }
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0013D990);
}

/* The clock of the cinema mode. */
typedef struct {
    int unk0;
    f32 seconds;
    int unk8, unkC;
    int frame;
    int unk14;
#ifndef VERSION_SCPS_15096
    f32 frame_f; /* the frame as a float; the Japanese version does not keep it */
#endif
} CinemaClock;

extern CinemaClock *D_006A59F8;
extern void *D_006A5AB0;
extern u8 D_007306EC;
extern void func_0013B0B4(void);
extern int func_001162BC(void *);
extern void func_0013B238(int);
extern void func_0013B4C8(void);

static inline void set_clock(int frame) {
    CinemaClock *clock = D_006A59F8;
    clock->frame = frame;
    clock->seconds = (frame + 1) * 0.016666666f;
#ifndef VERSION_SCPS_15096
    clock->frame_f = frame;
#endif
}

void func_0013B2D0(void) {
    if (start(cinema())) {
        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 1);
        func_0026CD6C(0.3f);
        func_00288498(15, 16, 0);
        set_clock(0);
        func_0013B0B4();
        D_007306EC = func_001162BC(D_006A5AB0);
    }
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3)) {
        func_0013B238(0);
        func_0013296C(cinema(), func_0013B4C8);
    }
}

extern char D_006C7470[];
extern int D_0072F368, D_0072F33C;
extern void func_00152638(void *), func_00152E34(void *);
extern void func_0012F7CC(void);
extern void func_0014CEC0(void);
extern void func_0014A510(void);
extern void func_00140054(void);
extern void func_001463B4(void);
extern void func_0014A568(void);
extern void func_001503A4(void);
extern void func_00133E0C(void);
extern void func_0013AEA8(void);
extern void func_00132A04(void);
extern void func_0014D898(void);

void func_0012F2C4(void) {
    if (start(cinema())) {
        func_00125F60(func_00497C90(0), 0, D_006C7470, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
        func_0026CCF0(0.3f);
        D_0072F368 = 0;
    }
    cinema();
    cinema();
    if (in_phase(cinema(), 2))
        func_00152638(D_0072F338);
    if (in_phase(cinema(), 3) && D_0072F368++ >= 21) {
        func_00152E34(D_0072F338);
        switch (D_0072F33C) {
        case 3: func_0013296C(cinema(), func_0014CEC0); break;
        case 1:
        case 2: func_0013296C(cinema(), func_0012F7CC); break;
        case 4: func_0013296C(cinema(), func_0013DE0C); break;
        case 6: func_0013296C(cinema(), func_0014A510); break;
        case 7: func_0013296C(cinema(), func_00140054); break;
        case 8: func_0013296C(cinema(), func_001463B4); break;
        case 9: func_0013296C(cinema(), func_0014A568); break;
        case 10: func_0013296C(cinema(), func_001503A4); break;
        case 11: func_0013296C(cinema(), func_00133E0C); break;
        case 12: func_0013296C(cinema(), func_0013AEA8); break;
        case 5:
        case 13: func_0013296C(cinema(), func_0013D7B8); break;
        case 14: func_0013296C(cinema(), func_00132A04); break;
        case 15: func_0013296C(cinema(), func_0014D898); break;
        case 16: func_0013296C(cinema(), func_0013B2D0); break;
        }
    }
}

extern int D_0072DF90;
typedef struct {
    Callback first, second;
    int mode;
    u8 pad[16];
    u8 flag;
} CinemaMode;

void func_001190F4(void) {
    MenuManager *m = manager();
    if (start(cinema()))
        D_0072DF90 = 0;
    if (in_phase(cinema(), 0))
        setup();
    update_phase_two();
    if (in_phase(cinema(), 3) && D_0072DF90++ >= 30) {
        D_0072DF8C = func_0038AE10(m, 4, 26);
        func_0038B260(m, D_0072DF8C, 0.1f, -0.2f);
        func_0038B164(m, D_0072DF8C, 0.0f);
        switch (((CinemaMode *)func_00498AB8(0))->mode) {
        case 1: func_0013296C(cinema(), func_00119500); break;
        case 2: func_0013296C(cinema(), func_0011AFF8); break;
        case 3: func_0013296C(cinema(), func_0011CDB4); break;
        case 4:
            func_0013296C(cinema(), func_0011F0A8);
            ((CinemaMode *)func_00498AB8(0))->flag = 1;
            break;
        case 5:
            func_0013296C(cinema(), func_0011F0A8);
            ((CinemaMode *)func_00498AB8(0))->flag = 0;
            break;
        case 6: func_0013296C(cinema(), func_00123488); break;
        case 7: func_0013296C(cinema(), func_0011DB74); break;
        }
    }
}

extern int D_0072F334;
extern void func_001523A4(void *, int, int);
extern void func_00152630(void *);
extern void func_0012EC84(void);

void func_0012EAAC(void) {
    if (start(cinema())) {
        s8 *record;
        func_0026CD6C(1.0f);
        record = func_0012FB3C(D_006A5AAC);
        if (D_0072F334 != record[0x7B])
            func_001523A4(D_0072F338, record[0x7B], 2);
        D_0072F334 = record[0x7B];
        func_00152630(D_0072F338);
        func_00125E90(func_00497C90(0), 6);
    }
    cinema();
    cinema();
    if (in_phase(cinema(), 2))
        func_00152638(D_0072F338);
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_0012EC84);
}

typedef struct {
    u8 pad[0x20];
    float position;
    u8 pad24[8];
    int mode;
    int unk30;
    float speed;
    u8 current, enabled;
} CinemaToggle;

extern CinemaName D_006C6220, D_006C6240;

void func_00125EC8(CinemaToggle *item) {
    CinemaName name;
    CinemaName *key = &name;
    item->enabled = !item->enabled;
    if (item->enabled) {
        *key = D_006C6220;
        func_00362178(key);
    } else {
        *key = D_006C6240;
        func_00362178(key);
    }
    item->position = 608.0f;
    item->speed = 0.16f;
    if (item->mode == 2)
        item->current = item->enabled;
}

typedef struct {
    u8 pad[12];
    s8 *entries;
    int index;
} CinemaList;

extern void func_00131C10(CinemaName *, CinemaList *, int);
extern int func_0042CE60(const void *);

void func_00131B04(CinemaList *list, int index) {
    if (list->index != index) {
        CinemaName name;
        func_00131C10(&name, list, list->entries[index]);
        if (func_0042CE60(&name)) {
            CinemaName key;
            func_00131C10(&key, list, list->entries[index]);
            func_00362178(&key);
        }
    }
    list->index = index;
}

extern void *D_006A5AA4;
extern void func_001169DC(void *, int, int);
extern void func_001177C8(void *, int, int, int);
extern void func_0011783C(void *, int);
extern void func_00117A28(void *, int, s128);
extern void func_00117A68(void *, int, s128);
extern void func_00117B04(void *, int, int, float);
extern void func_0011866C(void *, int);

static inline __attribute__((always_inline)) void init_cinema_cast(void) {
    short *ids = (short *)(func_0012FB3C(D_006A5AAC) + 0x64);
    int i;
    for (i = 0; i < 4; i++) {
        int id = *ids++;
        if (id != -1) {
            s128 zero;
            func_001177C8(D_006A5AA4, i, id, 1);
            func_0011783C(D_006A5AA4, i);
            zero = m2c_ee_ppacw_bits(0.0f, 0.0f);
            func_00117A28(D_006A5AA4, i, m2c_ee_ppacw(zero, zero));
            func_00117A68(D_006A5AA4, i, m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 1.0f), zero));
            func_00117B04(D_006A5AA4, i, 0, 1.0f);
            func_001169DC(D_006A5AA4, i, 0);
            func_0011866C(D_006A5AA4, i);
        }
    }
}

void func_00133C08(void) { init_cinema_cast(); }
void func_0013B0B4(void) { init_cinema_cast(); }
void func_0014D67C(void) { init_cinema_cast(); }

typedef struct {
    int buttons, unknown;
    float axis;
} CinemaInput;
extern CinemaInput D_006496F8;

int func_00124FCC(float *repeat) {
    int alt = (D_006496F8.buttons & 0x400) > 0;
    int held = (D_006496F8.buttons & 0x10) > 0;
    if (D_006496F8.axis <= -0.4f || (alt | held)) {
        if (repeat[0] >= 10.0f)
            repeat[0] = 10.0f;
        else if (repeat[0] <= 8.0f)
            repeat[0] += 0.05f;
        else
            repeat[0] += 0.5f;
        return (int)repeat[0];
    }
    return 0;
}

int func_00125078(float *repeat) {
    int alt = (D_006496F8.buttons & 0x2000) > 0;
    int held = (D_006496F8.buttons & 0x20) > 0;
    if (D_006496F8.axis >= 0.4f || (alt | held)) {
        if (repeat[1] >= 10.0f)
            repeat[1] = 10.0f;
        else if (repeat[1] <= 8.0f)
            repeat[1] += 0.05f;
        else
            repeat[1] += 0.5f;
        return (int)repeat[1];
    }
    return 0;
}

extern void *D_006A5AA0;
extern void func_001151C0(void *, int);

static inline __attribute__((always_inline)) void update_cinema_cast(int mode) {
    /* Keep the slot in s1 across updates and the shared frame in s2. */
    register int i asm("s1") = 0;
    short *ids = (short *)(func_0012FB3C(D_006A5AAC) + 0x64);
    int frame = D_006A59F8->frame;
    for (; i < 4; i++) {
        int id = *ids++;
        if (id != -1)
            func_001169DC(D_006A5AA4, i, frame);
    }
    func_001151C0(D_006A5AA0, mode);
}

void func_0013B238(int mode) { update_cinema_cast(mode); }
void func_0014D800(int mode) { update_cinema_cast(mode); }

extern char D_006CBCD0[], D_006CBD40[];
extern int D_00731188;
extern void *D_00731184;
extern void func_00151450(void);

void func_0015119C(void) {
    MenuManager *m = manager();
    if (start(cinema()))
        func_0038B320(m, D_00731188, D_006CBCD0, D_006CBD40);
    if (in_phase(cinema(), 2))
        func_0038D9CC(D_00731184, 8);
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_00151450);
}

typedef struct {
    u8 pad[0x24];
    int index;
} StudioSelection;

extern void *D_006A5BA0;
extern StudioSelection *func_001524C0(void *, int);
extern int D_007303C4;
extern char D_006C88E0[], D_006C88F8[], D_006C8900[];
extern void func_0038D280(RecordState *);
extern void func_0038D2DC(RecordState *, void *);
extern int func_0038D610(RecordState *, int);
extern void func_0038DA5C(RecordState *, int);
extern void func_00132CB0(void);

void func_00132A04(void) {
    if (start(cinema())) {
        StudioSelection *selection;
        RecordState *sound;
        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 1);
        func_00288498(16, 16, 0);
        selection = func_001524C0(D_006A5BA0, 6);
        func_001309FC(D_006A5AAC, selection->index + 1);
        func_00130BE8(D_006A5AAC);
        D_007303C4 = selection->index + 1;
        D_00730374 = NULL;
        D_00730378 = -1;
        sound = allocate_record_state();
        D_00730374 = sound;
        if (!D_006A3320)
            D_006A3320 = _Znwj(1);
        func_0038D2DC(sound, func_0038FCC4(D_006A3320, D_006C8900, D_006C88E0, D_006C88F8));
        func_0038D610(sound, 16);
        func_0038DA5C(D_00730374, 12);
        func_0038D280(D_00730374);
        func_0026CD6C(0.3f);
    }
    cinema();
    cinema();
    cinema();
    if (in_phase(cinema(), 3))
        func_0013296C(cinema(), func_00132CB0);
}

extern char D_006CBBE0[], D_006CBBF8[], D_006CBC00[];
extern int D_007311D4, D_007311D8, D_007311DC;
extern void func_00131870(void *, int);
extern int func_00131920(void *);
extern void func_00150654(void);

void func_001503A4(void) {
    if (start(cinema())) {
        StudioSelection *selection;
        RecordState *set;
        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 1);
        D_007311D8 = ((int *)D_006A5AA8)[2];
        func_00288498(16, 16, 0);
        selection = func_001524C0(D_006A5BA0, 3);
        func_00131870(D_006A5AA8, selection->index);
        D_007311D4 = selection->index;
        D_00731184 = NULL;
        D_00731188 = -1;
        set = allocate_record_state();
        D_00731184 = set;
        if (!D_006A3320)
            D_006A3320 = _Znwj(1);
        func_0038D2DC(set, func_0038FCC4(D_006A3320, D_006CBC00, D_006CBBE0, D_006CBBF8));
        func_0038D610(set, 16);
        func_0038DA5C(D_00731184, 12);
        func_0038D280(D_00731184);
        D_007311DC = 0;
    }
    if (in_phase(cinema(), 0) && func_00131920(D_006A5AA8)) {
        func_0026CD6C(0.3f);
        func_0013296C(cinema(), func_00150654);
    }
    cinema();
    cinema();
    cinema();
}

extern char D_006CBD48[];
extern int D_007311F4;

void func_0015131C(void) {
    if (start(cinema())) {
        int studio = func_0012FB3C(D_006A5AAC)[0x70];
        func_00131870(D_006A5AA8, studio);
    }
    release_state_register();
    if (in_phase(cinema(), 0) && func_00131920(D_006A5AA8)) {
        func_0012FB3C(D_006A5AAC);
        preserve_camera_register();
        func_0013296C(cinema(), func_0012E614);
        func_00288530(16);
    }
}

void func_00151450(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        func_00125F60(func_00497C90(0), 0, D_006CBD48, 0, -1.0f);
        func_00125E90(func_00497C90(0), 8);
        func_0026CCF0(0.3f);
        D_007311F4 = 0;
    }
    if (in_phase(cinema(), 2))
        func_0038D9CC(D_00731184, 8);
    if (in_phase(cinema(), 3) && D_007311F4++ >= 20) {
        void *set;
        func_0038D4FC(D_00731184);
        set = D_00731184;
        if (set) {
            func_0038D4FC(set);
            func_0041A3B0(set);
        }
        func_0038B048(m, D_00731188);
        func_0013296C(cinema(), func_0015131C);
    }
}

extern s128 D_00730380, D_00730390, D_007303A0, D_007303B0;

void func_00133B70(int init, int priority) {
    if (!((priority ^ 0xFFFF) | (init ^ 1))) {
        D_00730380 = m2c_ee_vec4_bits(0, 35, 120, 0);
        D_00730390 = m2c_ee_vec4_bits(0, 30, 100, 0);
        D_007303B0 = D_007303A0 = m2c_ee_vec4_bits(0, 24, 0, 0);
    }
}

extern s128 D_00731190, D_007311A0, D_007311B0, D_007311C0;

void func_00151670(int init, int priority) {
    if (!((priority ^ 0xFFFF) | (init ^ 1))) {
        D_00731190 = m2c_ee_vec4_bits(0, 35, 120, 0);
        D_007311A0 = m2c_ee_vec4_bits(0, 30, 100, 0);
        D_007311C0 = D_007311B0 = m2c_ee_vec4_bits(0, 24, 0, 0);
    }
}

extern CinemaName D_006CBD10;
extern char D_006CBD30[];
extern int D_007311F0;

void func_00150F44(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        D_007311DC = 1;
        D_007311F0 = 0;
        func_00125E90(func_00497C90(0), 8);
        *name = D_006CBD10;
        func_0038B5C0(m, D_00731188, D_006CBCD0, D_006CBD30, name);
    }
    if (in_phase(cinema(), 1) && func_001256E0(func_00497C90(0)))
        func_0013296C(cinema(), func_00151450);
    if (in_phase(cinema(), 2))
        func_0038D9CC(D_00731184, 8);
    if (in_phase(cinema(), 3) && D_007311F0++ >= 240)
        func_0013296C(cinema(), func_00151450);
}

extern CinemaName D_006C58C0;
extern u8 D_0072E7AC;
extern int D_0072E7A8;

/* Both availability paths converge in the EE build. Keeping the test
 * preserves the request access and cinema state register allocation. */
static inline void finish_request(void) {
    D_0072DF84 = 0;
    func_0013296C(cinema(), func_0011E140);
}

void func_0011DB74(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C58C0;
        func_0038B5C0(m, D_0072DF8C, D_006C53B0, D_006C53C0, name);
        func_0038B954(m, D_0072DF8C, 1);
        D_0072E7AC = 0;
        D_0072E7A8 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode == 2)
            ensure_request();
    }
    cinema();
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072E7A8++ >= 60) {
        if (D_0072E7AC) {
            func_0013296C(cinema(), func_0011EE68);
        } else if (request()->mode != 2) {
            func_0013296C(cinema(), func_0011DF08);
        } else if (!request()->available) {
            finish_request();
        } else {
            finish_request();
        }
    }
}
