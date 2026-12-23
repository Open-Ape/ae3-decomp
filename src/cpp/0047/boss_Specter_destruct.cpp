#pragma interface

extern "C" void func_0010D608(void *) throw();
extern "C" void func_0010CE28(void *) throw();
extern "C" void func_0010A360(void *) throw();
extern "C" void func_00443348(void *) throw();
extern "C" void func_00275BC4(void *) throw();
extern char D_006A3280[];
extern char D_006A32A8[];

struct Panel {
    unsigned char data[0xE0];
    ~Panel() { func_0010CE28(this); }
};

struct VirtualPanel {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~VirtualPanel() throw();
    unsigned char data[0xDC];
};

struct VirtualItem {
    virtual void v0();
    virtual void v1();
    virtual ~VirtualItem() throw();
    unsigned char data[0x4C];
};

struct Slot {
    unsigned char data[0x80];
    ~Slot() { func_0010D608(this); }
};

struct Marker {
    void *vtable;
    ~Marker() { vtable = D_006A3280; }
};

struct BaseMarker {
    void *vtable;
    ~BaseMarker() { vtable = D_006A32A8; }
};

struct Track {
    unsigned char data[0x20];
    ~Track() { func_0010A360(this); }
};

struct Frame {
    unsigned char data[0x40];
    ~Frame() { func_00443348(this); }
};

struct boss_bossBase {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void b26();
    virtual void b27();
    virtual ~boss_bossBase();
    unsigned char reserved_4[0x120];
};
struct Interface124 {
    virtual void i0();
    virtual void i1();
    virtual void i2();
    virtual void i3();
    virtual void i4();
    virtual void i5();
    virtual void i6();
    virtual void i7();
    virtual void i8();
    };
struct Interface128 {
    virtual void j0();
    virtual void j1();
    virtual void j2();
    virtual void j3();
    virtual void j4();
    virtual void j5();
    virtual void j6();
};
struct Interface12C {
    virtual void k0();
};

struct boss_Specter : boss_bossBase, Interface124, Interface128, Interface12C {
    virtual ~boss_Specter();

    void *owned_130;
    unsigned char reserved_134[0xC];
    BaseMarker marker_140;
    unsigned char reserved_144[0xCC];
    Panel panel_210;
    unsigned char reserved_2F0[0x70];
    Panel panel_360;
    Panel panel_440;
    VirtualPanel group_520[3];
    VirtualPanel group_7C0[3];
    Panel panel_A60;
    Panel panel_B40;
    Slot slot_C20;
    Slot slot_CA0;
    Slot slot_D20;
    Slot slot_DA0;
    Slot slot_E20;
    Slot slot_EA0;
    Slot slot_F20;
    Slot slot_FA0;
    Slot slot_1020;
    Slot slot_10A0;
    Slot slot_1120;
    Slot slot_11A0;
    Slot slot_1220;
    Slot slot_12A0;
    Slot slot_1320;
    Slot slot_13A0;
    Slot slot_1420;
    Slot slot_14A0;
    Slot slot_1520;
    Slot slot_15A0;
    Slot slot_1620;
    Slot slot_16A0;
    Slot slot_1720;
    Slot slot_17A0;
    Slot slot_1820;
    Slot slot_18A0;
    Slot slot_1920;
    Slot slot_19A0;
    Slot slot_1A20;
    Slot slot_1AA0;
    Slot slot_1B20;
    Slot slot_1BA0;
    Slot slot_1C20;
    Slot slot_1CA0;
    Slot slot_1D20;
    Slot slot_1DA0;
    Slot slot_1E20;
    Slot slot_1EA0;
    Slot slot_1F20;
    Marker marker_1FA0;
    unsigned char reserved_1FA4[0x7C];
    Track track_2020;
    Marker marker_2040;
    unsigned char reserved_2044[0x4C];
    Marker marker_2090;
    unsigned char reserved_2094[0x4C];
    Frame frame_20E0;
    Marker marker_2120;
    unsigned char reserved_2124[0x1C];
    VirtualItem items_2140[3];
    unsigned char reserved_2230[0xB40];
    Marker marker_2D70;
};

boss_Specter::~boss_Specter() {
    void *owned = owned_130;
    if (owned) {
        func_00275BC4(owned);
        operator delete(owned);
    }
}
