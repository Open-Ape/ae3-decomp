/*
 * The table of the ten pictures of a lens flare, made when the program starts. It belongs to weather_and_flares.cpp.
 * matching device: it stands alone because it needs -fforce-addr, which loads the address of each name by itself.
 */
#include "game/effects/weather_and_flares.h"

struct SpriteColor {
    u32 value;
    SpriteColor(u32 color) : value(color) {}
};

/* A LensFlareSprite. matching device: the color has a constructor, so that the compiler makes each entry on the stack first. */
struct SpriteEntry {
    simd::Octaword texture;
    SpriteColor color;
    u32 textureSize;
    f32 height;
    f32 position;
};

inline void *operator new(__SIZE_TYPE__, void *place)
{
    return place;
}

/* matching device: not const; the compiler would load them earlier. */
extern "C" {
extern simd::Octaword D_006EDF70;     /* "stg_eff_flare1" */
extern simd::Octaword D_006EDF90;     /* "stg_eff_flare2" */
extern simd::Octaword D_006EDFB0;     /* "stg_eff_flare3" */
extern simd::Octaword D_006EDFD0;     /* "stg_eff_flare2" */
extern simd::Octaword D_006EDFF0;     /* "stg_eff_flare3" */
extern simd::Octaword D_006EE010;     /* "stg_eff_flare4" */
extern simd::Octaword D_006EE030;     /* "stg_eff_flare2" */
extern simd::Octaword D_006EE050;     /* "stg_eff_flare3" */
extern simd::Octaword D_006EE070;     /* "stg_eff_flare3" */
extern simd::Octaword D_006EE090;     /* "stg_eff_flare4" */
}

/*
 * Fills lensFlare_sprites. The compiler makes such a function for the global objects of a file; it is called with 1 and 0xFFFF.
 * Each entry: texture, color, size of the texture, height on the screen, position between the light and the middle.
 */
extern "C" void lensFlare_initStatics(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        /* matching device: one expression, so that every entry keeps its own place on the stack. */
        new (&lensFlare_sprites[0]) SpriteEntry((SpriteEntry){ D_006EDF70, SpriteColor(0x808080), 128, 256.0f, 0.3f }),
        new (&lensFlare_sprites[1]) SpriteEntry((SpriteEntry){ D_006EDF90, SpriteColor(0x80FFFF), 64, 32.0f, 0.934f }),
        new (&lensFlare_sprites[2]) SpriteEntry((SpriteEntry){ D_006EDFB0, SpriteColor(0x70AABB), 64, 48.0f, 0.945f }),
        new (&lensFlare_sprites[3]) SpriteEntry((SpriteEntry){ D_006EDFD0, SpriteColor(0x70AABB), 64, 60.0f, 0.975f }),
        new (&lensFlare_sprites[4]) SpriteEntry((SpriteEntry){ D_006EDFF0, SpriteColor(0x70AABB), 64, 20.0f, 0.988f }),
        new (&lensFlare_sprites[5]) SpriteEntry((SpriteEntry){ D_006EE010, SpriteColor(0x70AABB), 64, 96.0f, 0.997f }),
        new (&lensFlare_sprites[6]) SpriteEntry((SpriteEntry){ D_006EE030, SpriteColor(0x80FFFF), 64, 32.0f, 0.999f }),
        new (&lensFlare_sprites[7]) SpriteEntry((SpriteEntry){ D_006EE050, SpriteColor(0x80FFFF), 64, 16.0f, 1.0f }),
        new (&lensFlare_sprites[8]) SpriteEntry((SpriteEntry){ D_006EE070, SpriteColor(0x80FFFF), 64, 32.0f, 1.001f }),
        new (&lensFlare_sprites[9]) SpriteEntry((SpriteEntry){ D_006EE090, SpriteColor(0x80FFFF), 64, 64.0f, 1.002f });
    }
}
