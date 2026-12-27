# Parts of an object

An object of the game world gives other code only parts of itself. `Entity::query(name)`, the function at 0x08 of each table of
virtual functions, gets a 16-byte name and returns the part, or 0 if the class has none by that name. So a generator can hold any
enemy, and a platform can carry the player, a remote controlled car or the player of the game "MGS", without knowing the class.

[include/game/entity/parts.h](../../include/game/entity/parts.h) has one type for each part, for C and for C++, with a comment on
each function. The names in the first column are original, with their spelling (`item_chatcher`); the types and their functions are
named by us after what they do.

```cpp
PlayerPart *part = (PlayerPart *)getPlayer()->query(D_006B9850); /* "player" */
if (part)
    part->hold(true, 0);                 // C++
    // part->vtable->hold(part, 1, 0);      C
```

There are three kinds:

- **A part with its own table of virtual functions** (`TriggerPart`, `PlayerPart`, `EnemyPart`, ...). It is a member of the object
  and points back to it (`owner`), and each class has its own functions for it.
- **Plain data** that both sides read and write (`WeaponPart`, `ZonePart`, `BarPart`).
- **A holder with ordinary functions** that work on it (`MessagePipePart` with `MessagePipe_send`, `SeEntityHolderPart` with
  `SeEntityHolder_add`).

## The parts

The third column says which classes give the part out and where it is in the object; `*0x5C` is a pointer to it at 0x5C. The last
one is the number of functions that ask for it.

| Name | Type | Class and place | Asked by |
|---|---|---|---:|
| `player` | `PlayerPart` | `MGSPlayerEntity` 0x58, `PlayerEntity` *0x5C | 74 |
| `Trigger` | `TriggerPart` | `AlertTriggerEntity` 0x80, `BreakableEntity` 0x84, `ButtonEntity` 0x250, `CarEntity` 0x5C, `ControllerEntity` 0x58, `CounterSwitchEntity` 0x58, `DemoLauncherEntity` 0x58, `DraggableEntity` 0x5C, `DropableEntity` 0x58, `DummyMonkeyEntity` 0xC0, `EnemyEntity_zak_srb_nrm` 0x80, `EnemyEntity_zak_zou_nrm` 0x64, `FogHandlerEntity` 0x58, `HangerEntity` 0x1A0, `HeroSwitchEntity` 0xF4, `IcicleEntity` 0x1B8, `InfraredRaysEntity` 0x190, `KeepWatchOnEntity` 0xA0, `MatTriggerEntity` 0x58, `PlatformEntity` 0x58, `RangeCameraEntity` 0xF74, `RangeSwitchEntity` 0x5F0, `RollerHandleEntity` 0x5C, `RopeEntity` 0x284, `ScalesEntity` 0x218, `ScreenLauncherEntity` 0xFC, `Stone` 0x168, `StrDemoLauncherEntity` 0xD4, `SubCameraEntity` 0xC8, `TieEntity` 0x1B4 | 45 |
| `main_player` | `MainPlayerPart` | `PlayerEntity` *0x60 | 28 |
| `enemy` | `EnemyPart` | `EnemyEntity_base` 0x88, `EnemyEntity_default` 0x68, `EnemyEntity_zak_ape_ufo` 0x78, `EnemyEntity_zak_btk_nrm` 0xA8, `EnemyEntity_zak_dro_yel` 0xA8, `EnemyEntity_zak_gen_nrm` 0x58, `EnemyEntity_zak_gen_sky` 0x58, `EnemyEntity_zak_kiz_cam` 0x98, `EnemyEntity_zak_pow_nrm` 0xB8, `EnemyEntity_zak_shi_nrm` 0x68, `EnemyEntity_zak_srb_nrm` 0x78, `EnemyEntity_zak_zou_nrm` 0xBC | 25 |
| `MessagePipe` | `MessagePipePart` | `AttrVolSwitchEntity` 0x478, `BehindCameraEntity` 0xAC, `BreakableEntity` 0x684, `BreathEntity` 0x468, `ButtonEntity` 0x45C, `ChangeAreaEntity` 0x1E8, `ChopCameraEntity` 0xDC, `CollidableEntity` 0x264, `ControllerEntity` 0xF4, `DropableEntity` 0x420, `EnvSeHolderEntity` 0x88, `FogHandlerEntity` 0x348, `HangerEntity` 0x1D0, `HeroSwitchEntity` 0xEC, `HugeSpecterEntity` 0x194, `IcicleEntity` 0x1A8, `InfraredRaysEntity` 0x1A8, `LimitCameraEntity` 0x1D0, `MatTriggerEntity` 0x1F4, `PlatformEntity` 0x40C, `RAfterCamEntity` 0x100, `RangeCameraEntity` 0x10D4, `RangeSwitchEntity` 0x864, `RopeEntity` 0x4B0, `StationCameraEntity` 0x334, `TieEntity` 0x1CC, `TrapSingleEntity` 0x8A4 | 20 |
| `force` | `ForcePart` | `MGSPlayerEntity` 0x60, `PlayerEntity` 0x180, `RCCarEntity` 0x434 | 13 |
| `iRope` | `RopePart` | `PlayerEntity` 0x1A0 | 12 |
| `genie` | `GeniePart` | `genieEntity` 0x58 | 10 |
| `monkey` | `MonkeyPart` | `boss::Blue2` 0x124, `boss::Pink` 0x124, `boss::Red` 0x124, `boss::Specter` 0x124, `boss::White` 0x124, `boss::Yellow` 0x124, `DummyMonkeyEntity` 0x60, `MonkeyEntity` 0x58 | 8 |
| `ValueIfc` | `ValuePart` | `ControllerEntity` 0x100, `LightHandlerEntity` 0x2B0 | 8 |
| `bar_interface` | `BarPart` | `PlayerEntity` 0x70 | 7 |
| `iHanger` | `HangerPart` | `PlayerEntity` 0x188 | 7 |
| `weapon` | `WeaponPart` | `BananaTrapEntity` 0x98, `BulletEntity_Weapon` 0xC4, `GrenadeEntity` 0xDC, `MissileEntity` 0xF8, `ParalyzerEntity` 0xC4, `ReturnBulletEntity` 0x358, `StoneEntity_Thrown` 0x144 | 6 |
| `generator` | `GeneratorPart` | `EnemyEntity_zak_gen_nrm` 0x60, `EnemyEntity_zak_gen_sky` 0x60, `RangeSwitchEntity` *0x86C | 5 |
| `iTrapTracker` | `TrapTrackerPart` | `TrapSingleEntity` 0x60 | 5 |
| `stationDemoIF` | `StationDemoPart` | `TravelDemoManagerEntity` 0xFC | 5 |
| `IfcReviveEx` | `RevivePart` | `ReviveExEntity` 0xA0 | 4 |
| `finishblow` | `FinishBlowPart` | `EnemyEntity_base` 0x90, `EnemyEntity_default` 0x998, `EnemyEntity_zak_btk_nrm` 0xE30, `EnemyEntity_zak_dro_yel` 0xBC, `EnemyEntity_zak_kiz_cam` 0xA30 | 3 |
| `iDashBallHolder` | `DashBallHolderPart` | `TrapSingleEntity` 0x68 | 3 |
| `iEnvSeHolder` | `EnvSeHolderPart` | `EnvSeHolderEntity` 0x80 | 3 |
| `iFogParamHolder` | `FogParamHolderPart` | `TrapSingleEntity` 0x6C | 3 |
| `InfTransmitter` | `InfTransmitterPart` | `BreakableEntity` 0xA0, `CarEntity` 0x3B0, `PlatformEntity` 0x510, `SaruCar2Entity` 0x1C0 | 3 |
| `item_chatcher` | `ItemCatcherPart` | `EnemyEntity_zak_dro_yel` 0xB4, `genieEntity` the one of the player, `PlayerEntity` 0x64, `RCCarEntity` the one of the player | 3 |
| `iZone` | `ZonePart` | `PlayerEntity` 0x110, `VehicleEntity_car` 0xA70 | 3 |
| `MajinPipe` | `MessagePipePart` | `genieEntity` 0x6A8 | 3 |
| `monkey_ride` | `MonkeyRidePart` | `EnemyEntity_zak_ape_ufo` 0x80, `EnemyEntity_zak_pow_nrm` 0x6C, `EnemyEntity_zak_zou_nrm` 0x5C, `PlatformEntity` 0x4A0 | 3 |
| `vehicleIF` | `VehiclePart` | `VehicleEntity_robot` 0x750, `VehicleEntity_tank` 0x750 | 3 |
| `bar_release` | `BarReleasePart` | `BarEntity` 0x2F0 | 2 |
| `iDashBall` | `DashBallPart` | `PlayerEntity` 0x1D0 | 2 |
| `iHeroSwitch` | `HeroSwitchPart` | `PlayerEntity` 0x258 | 2 |
| `iLightHolder` | `LightHolderPart` | `TrapSingleEntity` 0x74 | 2 |
| `iSpring` | `SpringHolderPart` | `TrapSingleEntity` 0x7C | 2 |
| `iVectorMap` | `VectorMapPart` | `RopeEntity` 0x3E0 | 2 |
| `SeEntHolder` | `SeEntityHolderPart` | `BreakableEntity` *0x704, `ButtonEntity` *0x47C, `CollidableEntity` *0x270, `PlatformEntity` *0x500, `RangeSwitchEntity` *0x8C0 | 2 |
| `stationCharIf` | `StationCharPart` | `StationAkieEntity` 0x60 | 2 |
| `Car` | `CarPart` | `CarEntity` 0x58 | 1 |
| `enemy_manager` | `EnemyManagerPart` | `EnemyEntity_manager` 0x68, `EnemyEntity_zak_zou_nrm` 0xC4 | 1 |
| `enemy_system` | `EnemySystemPart` | `EnemyEntity` 0x60, `EnemyEntity_base` 0x60, `EnemyEntity_default` 0x60, `EnemyEntity_zak_btk_nrm` 0x60, `EnemyEntity_zak_dro_yel` 0x60, `EnemyEntity_zak_pow_nrm` 0x60, `EnemyEntity_zak_shi_nrm` 0x60 | 1 |
| `EvInterface` | `ListenerPart` | `ButtonEntity` 0x470, `RangeSwitchEntity` 0x8B4 | 1 |
| `galleryItemIF` | `GalleryItemPart` | `GalleryItemEntity` 0xB4 | 1 |
| `iArgBreak` | `ArgBreakPart` | `TrapSingleEntity` 0x64 | 1 |
| `iTrapRender` | `TrapRenderPart` | `RopeEntity` 0x4BC | 1 |
| `monkey_hanger` | `MonkeyHangerPart` | `EnemyEntity_base` 0x98, `EnemyEntity_default` 0x70 | 1 |
| `rccar` | `RCCarPart` | `RCCarEntity` 0x60 | 1 |
| `vehicleBoatIF` | `BoatPart` | `VehicleEntity_boat` 0xB38 | 1 |
| `conte` | `ContePart` | `ConteLauncherEntity` 0x58 |  |
| `subCameraIF` | `SubCameraPart` | `SubCameraEntity` 0x60 |  |

## Parts without a type

Nobody calls a function of these, so nothing says what they can do.

| Name | Type | Class and place | Asked by |
|---|---|---|---:|
| `iMonkeyCar` |  | `SaruCar2Entity` 0xC14 | 1 |
| `enemy_butanko` |  | `EnemyEntity_zak_btk_nrm` 0x68 |  |
| `enemy_camera` |  | `EnemyEntity_zak_kiz_cam` 0x58 |  |
| `enemy_elephant` |  | `EnemyEntity_zak_zou_nrm` 0x58 |  |
| `enemy_powloader` |  | `EnemyEntity_zak_pow_nrm` 0x68 |  |
| `enemy_shield` |  | `EnemyEntity_zak_shi_nrm` 0x70 |  |
| `enemy_thief` |  | `EnemyEntity_zak_dro_yel` 0x68 |  |
| `iDraggalbe` |  | `DraggableEntity` 0x58 |  |
| `iPosture` |  | `RopeEntity` 0x2F0 |  |
| `iReviveEntity` |  | `ReviveEntity` *0xA0 |  |
| `QueryComment` |  | `RAfterCamEntity` 0x150, `RangeCameraEntity` 0x10E0 |  |

- `iMonkeyCar`: the only caller asks whether the object has it.
- `QueryComment`: its one function is empty.
- `iPosture`: has a table with a pure virtual function and two transforms (`RopeEntityPosture`).

## What is worth knowing

- **Triggers wait for the next frame.** `set` writes `next`, and the object copies it to `on` once in each frame (in `preDraw`). So
  all objects see the same state during a frame, whatever their order.
- **A shot copies its settings only when somebody asks.** The first `query("weapon")` gives the shot its own copy, because the caller
  may change it. `query("SeEntHolder")` makes the holder in the same way.
- **The special parts of the player need the traps.** `PlayerEntity_query` gives out `bar_interface`, `iZone`, `iHanger`, `iRope`,
  `iDashBall` and `iHeroSwitch` only if the `TrapSingleEntity` of the stage exists (`getTrapSingle`).
- **`force` and `main_player` are related.** `ForcePart::push` of the player asks the player for `main_player` and calls its `push`.
- **Some classes hand the question on.** The `query` of most enemies asks a member of the object (`Elephant_query`), so the class
  itself does not show all names it knows. The table above follows these calls.
- The six bosses that are monkeys give out `monkey` only while `boss_isMonkeyPartHidden` returns 0.
