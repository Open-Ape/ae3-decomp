// Placeholder class reconstructed from the retail vptr store and owned-buffer release.
extern "C" void _ZdlPv(void *);
struct PlayerGrip {
    void *owned_buffer;
    virtual void key();
    virtual ~PlayerGrip();
};
PlayerGrip::~PlayerGrip() { if (owned_buffer) _ZdlPv(owned_buffer); }
extern "C" void PlayerGrip_destruct_base(PlayerGrip *) __attribute__((alias("_ZN10PlayerGripD2Ev")));
extern "C" void PlayerGrip_destruct(PlayerGrip *) __attribute__((alias("_ZN10PlayerGripD1Ev")));
extern "C" void PlayerGrip_delete(PlayerGrip *) __attribute__((alias("_ZN10PlayerGripD0Ev")));
