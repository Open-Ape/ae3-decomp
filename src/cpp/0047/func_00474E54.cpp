extern "C" void func_0010D608(void *) throw();
extern "C" void func_0010C83C(void *) throw();
extern "C" void func_0010CE28(void *) throw();
extern char D_006A34F0[];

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

struct Link {
    void *vtable;
    unsigned char data[0x4C];
    ~Link() { vtable = D_006A34F0; func_0010C83C(this); }
};

struct Slot {
    unsigned char data[0x80];
    ~Slot() { func_0010D608(this); }
};

struct B_00474E54 {
    ~B_00474E54();

    Panel panel_0;
    Panel panel_E0;
    Panel panel_1C0;
    Panel panel_2A0;
    Panel panel_380;
    Panel panel_460;
    Panel panel_540;
    Panel panel_620;
    Panel panel_700;
    Panel panel_7E0;
    Panel panel_8C0;
    Panel panel_9A0;
    Panel panel_A80;
    Panel panel_B60;
    Panel panel_C40;
    VirtualPanel group_D20[3];
    Panel panel_FC0;
    VirtualPanel group_10A0[2];
    Link link_1260;
    Slot slot_12B0;
    Slot slot_1330;
    Slot slot_13B0;
    Slot slot_1430;
    Slot slot_14B0;
    Slot slot_1530;
    Slot slot_15B0;
    Slot slot_1630;
    Slot slot_16B0;
    Slot slot_1730;
    Slot slot_17B0;
    Slot slot_1830;
    Slot slot_18B0;
    Slot slot_1930;
    Slot slot_19B0;
    Slot slot_1A30;
    Slot slot_1AB0;
    Slot slot_1B30;
    Slot slot_1BB0;
    Slot slot_1C30;
    Slot slot_1CB0;
    Slot slot_1D30;
    Slot slot_1DB0;
    Slot slot_1E30;
    Slot slot_1EB0;
    Slot slot_1F30;
    Slot slot_1FB0;
    Slot slot_2030;
    Slot slot_20B0;
    Slot slot_2130;
    Slot slot_21B0;
    Slot slot_2230;
    Slot slot_22B0;
    Slot slot_2330;
    Slot slot_23B0;
    Slot slot_2430;
    Slot slot_24B0;
    Slot slot_2530;
    Slot slot_25B0;
    Slot slot_2630;
    Slot slot_26B0;
    Slot slot_2730;
    Slot slot_27B0;
    Slot slot_2830;
    Slot slot_28B0;
};

B_00474E54::~B_00474E54() {}
