#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void EntityState_construct_base(void *, const Name *);
typedef struct Node Node;
void enemySpawnRing_add(void *, Node *, Node **);
extern f32 game_pictureTime;
extern Node *D_006B6530;
extern s32 D_006B6534;
extern s32 State_enemyspawn_vtable;
extern s32 EnemySpawn_SpawnListener_vtable;
extern s32 EnemySpawn_Generator_vtable;
extern s32 EnemySpawn_TriggerCallback_vtable;
extern s32 EnemySpawn_AnimTimerCallback_vtable;
extern const char D_0071B148[];

void State_enemyspawn_construct(void *self)
{
    Name name;
    void *last;
    void *middle;
    void *first;
    s32 count;

    last = self + 0x11C;
    /* matching device: keep the last member address in a separate saved register. */
    __asm__("" : "+r"(last));
    middle = self + 0x108;
    name = Octaword_fromText(D_0071B148);
    first = self + 0xB8;
    EntityState_construct_base(self, &name);

    M2C_FIELD(self, void **, 0x50) = self;
    M2C_FIELD(self, s32 *, 0x54) = 0;
    M2C_FIELD(self, s32 **, 0) = &State_enemyspawn_vtable;
    M2C_FIELD(self, s32 *, 0x58) = 0;
    M2C_FIELD(self, s32 *, 0x5C) = 0;
    M2C_FIELD(self, void **, 0x60) = 0;
    M2C_FIELD(self, s32 **, 0x4C) = &EnemySpawn_Generator_vtable;
    M2C_FIELD(self, s32 *, 0x64) = 0;
    M2C_FIELD(self, s32 *, 0x68) = 0;
    M2C_FIELD(self, s32 *, 0x70) = -1;
    M2C_FIELD(self, s32 *, 0x6C) = 0;
    M2C_FIELD(self, _Bool *, 0x74) = 0;
    M2C_FIELD(self, _Bool *, 0x75) = 0;

    M2C_FIELD(self, s32 **, 0xB8) = &EnemySpawn_SpawnListener_vtable;
    M2C_FIELD(self, void **, 0xBC) = self;
    M2C_FIELD(self, s32 *, 0xC0) = 0;
    M2C_FIELD(self, _Bool *, 0xD5) = 1;
    M2C_FIELD(self, s32 *, 0xC4) = 0;
    M2C_FIELD(self, _Bool *, 0xD4) = 0;
    M2C_FIELD(self, _Bool *, 0xD6) = 0;
    M2C_FIELD(self, s32 *, 0xC8) = 0;
    M2C_FIELD(self, s32 *, 0xCC) = 0;
    M2C_FIELD(self, s32 *, 0xD0) = 0;
    M2C_FIELD(self, _Bool *, 0xD7) = 0;
    M2C_FIELD(self, s32 *, 0xD8) = 0;
    M2C_FIELD(self, s32 *, 0xDC) = 0;
    M2C_FIELD(self, s32 *, 0xE0) = 0;
    M2C_FIELD(self, _Bool *, 0xE4) = 0;
    M2C_FIELD(self, s32 *, 0xE8) = 0;
    M2C_FIELD(self, s32 *, 0xEC) = 0;
    M2C_FIELD(self, s32 *, 0xF0) = 0;
    M2C_FIELD(self, s32 *, 0xF4) = 0;
    M2C_FIELD(self, s32 *, 0xF8) = 0;
    M2C_FIELD(self, f32 *, 0xFC) = game_pictureTime;

    M2C_FIELD(self, s32 **, 0x108) = &EnemySpawn_AnimTimerCallback_vtable;
    M2C_FIELD(self, _Bool *, 0x100) = 0;
    M2C_FIELD(self, _Bool *, 0x101) = 0;
    M2C_FIELD(self, s32 **, 0x11C) = &EnemySpawn_TriggerCallback_vtable;
    M2C_FIELD(self, void **, 0x104) = 0;
    M2C_FIELD(self, void **, 0x10C) = self;
    M2C_FIELD(self, s32 *, 0x110) = 0;
    M2C_FIELD(self, _Bool *, 0x114) = 0;
    M2C_FIELD(self, void **, 0x118) = 0;
    M2C_FIELD(self, void **, 0x120) = self;
    M2C_FIELD(self, s32 *, 0x124) = 0;

    enemySpawnRing_add(self + 0x48, self, &D_006B6530);
    count = D_006B6534;
    M2C_FIELD(self, void **, 0x118) = last;
    M2C_FIELD(self, void **, 0x104) = middle;
    M2C_FIELD(self, void **, 0x60) = first;
    /* matching device: keep the middle link live until the list count advances. */
    __asm__("addiu %0,%0,1" : "+r"(count) : "r"(self), "r"(middle));
    D_006B6534 = count;
}
