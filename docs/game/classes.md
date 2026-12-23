# The classes of the game objects

Made by `tools/entity_classes.py` from the executable. Do not edit it by hand: correct the lists in the script.

Every object of the game world is built by the constructor of `Entity` (`0x0020AE70`), which gets the tag of the class, its
size, the name of the object and its kind. [include/game/entity.h](../../include/game/entity.h) declares `Entity` and says
what its virtual functions do. 205 classes are below `Entity`, 61 of them below `boss::bossBase` and
9 below `boss::Manager`. 103 more are states: an entity with several ways to behave has a state machine that
passes the calls on to one state object (`EntityState`, our name).

## Where the names come from

- **Tag.** The classes pass 108 different tags. A tag is the name of the class, mostly without `Entity`: texts of the
  program write 11 of these names in full with `Entity` behind the tag, and 17 tags contain it. Two texts show a
  class without it (`Liq::Liq`, `Stone::Stone`). Where the last column of the table shows only a tag, `Entity` is added by
  analogy.
- **Name of the object.** The classes below `boss::bossBase` share the tag `boss::bossBase`. Their constructors give each
  object a constant name (`Goliac2`, `JanetWeapon`), and the class is called after it. These names are likely, not proved.
- **Type in the factory.** The enemies share the tag `Enemy`. They are called after the type name for which the factory
  (`0x00180F28`) builds them.
- **Name of the state.** States get their name in the constructor. Names such as `VWaitingForEscape` look like class names,
  others (`omen`, `none`) do not and are written `State_omen`.
- A name that several classes have carries the address of the table of virtual functions: `BulletEntity_006B4688`.
- In the sources `::` becomes `_` (`boss_bossBase`). The names of the methods are ours, one name for each place in the table.

## Virtual functions

| Place | Entity | EntityState |
|---|---|---|
| `0x00` | `destruct` | `destruct` |
| `0x04` | `delete` | `delete` |
| `0x08` | `query` | `onPreDraw` |
| `0x0C` | `getMatrix` | `onFirstPreDraw` |
| `0x10` | `onKill` | `onUpdate` |
| `0x14` | `onTouch` | `onFirstUpdate` |
| `0x18` | `onHit` | `onDraw` |
| `0x1C` | `preDraw` | `virtual_1C` |
| `0x20` | `draw` | `onInteract` |
| `0x24` | `interact` | `onTouch` |
| `0x28` | `update` | `virtual_28` |

Behind these a class can have more. `EnemyEntity` calls them from the first ones (`preDraw` calls `doPreDraw`, `0x30`),
`boss::bossBase` as well (`getWorldMatrix` `0x2C`, `doUpdate` `0x34`, `doPreDraw` `0x38`, `getStateName` `0x3C`). A place
whose purpose is not known is called by its number (`virtual_40`).

## Parts of an object

`query` gives other code a part of the object by a 16-byte name. A message of the program calls such a part an interface
(`SeEntityHolderInterface`, name `SeEntHolder`). The names are original:

| Name | Classes |
|---|---|
| `Trigger` | 29: AlertTriggerEntity, BreakableEntity, ButtonEntity, CarEntity, ... |
| `MessagePipe` | 27: AttrVolSwitchEntity, BehindCameraEntity, BreakableEntity, BreathEntity, ... |
| `monkey` | 8: boss::Blue2, boss::Pink, boss::Red, boss::Specter, ... |
| `weapon` | 7: BananaTrapEntity, BulletEntity_006AEAB8, GrenadeEntity, MissileEntity, ... |
| `SeEntHolder` | 5: BreakableEntity, ButtonEntity, CollidableEntity, PlatformEntity, ... |
| `enemy` | 4: EnemyEntity_default, EnemyEntity_zak_gen_nrm, EnemyEntity_zak_gen_sky, EnemyEntity_zak_shi_nrm |
| `force` | 3: MGSPlayerEntity, PlayerEntity, RCCarEntity |
| `generator` | 3: EnemyEntity_zak_gen_nrm, EnemyEntity_zak_gen_sky, RangeSwitchEntity |
| `InfTransmitter` | 3: BreakableEntity, CarEntity, SaruCar2Entity |
| `item_chatcher` | 3: genieEntity, PlayerEntity, RCCarEntity |
| `monkey_ride` | 3: EnemyEntity_zak_pow_nrm, EnemyEntity_zak_zou_nrm, PlatformEntity |
| `EvInterface` | 2: ButtonEntity, RangeSwitchEntity |
| `iZone` | 2: PlayerEntity, VehicleEntity_car |
| `player` | 2: MGSPlayerEntity, PlayerEntity |
| `QueryComment` | 2: RAfterCamEntity, RangeCameraEntity |
| `ValueIfc` | 2: ControllerEntity, LightHandlerEntity |
| `vehicleIF` | 2: VehicleEntity_006B7328, VehicleEntity_tank |
| `bar_interface` | 1: PlayerEntity |
| `bar_release` | 1: BarEntity |
| `Car` | 1: CarEntity |
| `conte` | 1: ConteLauncherEntity |
| `enemy_butanko` | 1: EnemyEntity_zak_btk_nrm |
| `enemy_camera` | 1: EnemyEntity_zak_kiz_cam |
| `enemy_elephant` | 1: EnemyEntity_zak_zou_nrm |
| `enemy_powloader` | 1: EnemyEntity_zak_pow_nrm |
| `enemy_shield` | 1: EnemyEntity_zak_shi_nrm |
| `enemy_system` | 1: EnemyEntity |
| `enemy_thief` | 1: EnemyEntity_zak_dro_yel |
| `finishblow` | 1: EnemyEntity_default |
| `galleryItemIF` | 1: GalleryItemEntity |
| `genie` | 1: genieEntity |
| `iArgBreak` | 1: TrapSingleEntity |
| `iDashBall` | 1: PlayerEntity |
| `iDashBallHolder` | 1: TrapSingleEntity |
| `iDraggalbe` | 1: DraggableEntity |
| `iEnvSeHolder` | 1: EnvSeHolderEntity |
| `IfcReviveEx` | 1: ReviveExEntity |
| `iFogParamHolder` | 1: TrapSingleEntity |
| `iHanger` | 1: PlayerEntity |
| `iHeroSwitch` | 1: PlayerEntity |
| `iLightHolder` | 1: TrapSingleEntity |
| `iMonkeyCar` | 1: SaruCar2Entity |
| `iPosture` | 1: RopeEntity |
| `iReviveEntity` | 1: ReviveEntity |
| `iRope` | 1: PlayerEntity |
| `iSpring` | 1: TrapSingleEntity |
| `iTrapRender` | 1: RopeEntity |
| `iTrapTracker` | 1: TrapSingleEntity |
| `iVectorMap` | 1: RopeEntity |
| `main_player` | 1: PlayerEntity |
| `MajinPipe` | 1: genieEntity |
| `monkey_hanger` | 1: EnemyEntity_default |
| `rccar` | 1: RCCarEntity |
| `stationCharIf` | 1: TravelDemoManagerEntity_006B7198 |
| `stationDemoIF` | 1: TravelDemoManagerEntity_006B7120 |
| `subCameraIF` | 1: SubCameraEntity |
| `vehicleBoatIF` | 1: VehicleEntity_boat |

`getMatrix` knows these points:

| Name | Classes |
|---|---|
| `target0` | 27: boss::Blue2, boss::Dragon, boss::Goliac2, boss::GoliacHead, ... |
| `drag` | 9: BreathEntity, ButtonEntity, CarEntity, CollidableEntity, ... |
| `mark_snap_0` | 5: BreakableEntity, CarEntity, PlatformEntity, RangeSwitchEntity, ... |
| `mark_snap_1` | 4: BreakableEntity, PlatformEntity, RangeSwitchEntity, RollerHandleEntity |
| `mark_snap_2` | 4: BreakableEntity, PlatformEntity, RangeSwitchEntity, RollerHandleEntity |
| `base` | 3: HangerEntity, MGSPlayerEntity, PlayerEntity |
| `waist` | 3: ButtonEntity, MGSPlayerEntity, PlayerEntity |
| `fix_player` | 2: HangerEntity, RopeEntity |
| `snap` | 2: EnemyEntity_default, PlatformEntity |
| `chest` | 1: PlayerEntity |
| `head` | 1: MGSPlayerEntity |
| `loc_handR` | 1: TravelDemoManagerEntity_006B7198 |
| `mark_base` | 1: MGSPlayerEntity |
| `mark_center` | 1: BreakableEntity |
| `mark_nose` | 1: MonkeyEntity |
| `mark_ref` | 1: MGSPlayerEntity |
| `mark_waist` | 1: MGSPlayerEntity |
| `rhand` | 1: PlayerEntity |
| `robo_target0` | 1: boss::TomoukiTestRobo |
| `root` | 1: VehicleEntity_tank |
| `shild` | 1: boss::Specter |

## Classes below Entity

| Class | Base | Size | Kind | Table | Name from |
|---|---|---:|---:|---|---|
| `AlertTriggerEntity` | `Entity` | 0xA0 | 5 | `0x006B4150` | tag `AlertTrigger` |
| `AntLionEntity` | `Entity` | 0x150 | 5 | `0x006B41A0` | tag `AntLion` |
| `AreaCameraEntity` | `Entity` | 0x70 | 1 | `0x006B1A98` | tag `AreaCamera` |
| `AttrVolSwitchEntity` | `Entity` | 0x650 | 5 | `0x006B41D8` | tag, and the text `AttrVolSwitchEntity:[%s]` |
| `BananaTrapEntity` | `Entity` | 0x130 | 7 | `0x006AE988` | tag `BananaTrap` |
| `BarEntity` | `Entity` | 0x4A0 | 5 | `0x006B42E8` | tag `Bar` |
| `BarrelEntity` | `Entity` | 0x2D0 | 5 | `0x006B4368` | tag `Barrel` |
| `BehindCameraEntity` | `Entity` | 0xC0 | 5 | `0x006B43A0` | tag `BehindCamera` |
| `boss::Antenna` | `boss::bossBase` | 0x1760 |  | `0x006A34A0` | name of the object, a constant in the constructor |
| `boss::Beam` | `boss::bossBase` | 0x5B0 |  | `0x006A52D8` | name of the object, a constant in the constructor |
| `boss::BGMCtrl` | `boss::bossBase` | 0x140 |  | `0x006A46B8` | name of the object, a constant in the constructor |
| `boss::Blue2` | `boss::bossBase` | 0xDE0 |  | `0x006A2F38` | name of the object, a constant in the constructor |
| `boss::bossBase` | `Entity` | 0x130 |  | `0x006A2E50` | tag |
| `boss::bossBase_006A43B8` | `Entity` | 0x80 | 6 | `0x006A43B8` | tag; several classes have it |
| `boss::bossBase_006A54E8` | `boss::bossBase` | 0x1E0 |  | `0x006A54E8` | own name unknown; a class below `boss::bossBase` |
| `boss::CameraCtrl` | `boss::bossBase` | 0x160 |  | `0x006A4190` | name of the object, a constant in the constructor |
| `boss::Cannon` | `boss::bossBase` | 0x310 |  | `0x006A3F20` | name of the object, a constant in the constructor |
| `boss::Curtain` | `boss::bossBase` | 0x130 |  | `0x006A4748` | name of the object, a constant in the constructor |
| `boss::Cutin` | `Entity` | 0x70 | 1 | `0x006A33A8` | tag |
| `boss::DemoProxy` | `Entity` | 0xD0 | 1 | `0x006A4820` | tag |
| `boss::Dinamite` | `boss::bossBase` | 0x5C0 |  | `0x006A32C0` | name of the object, `Dinamite%05d` |
| `boss::Drag` | `Entity` | 0x4 | 1 | `0x006A3D70` | tag; it passes 4 as its size, the callers allocate 0x90 |
| `boss::Dragon` | `boss::bossBase` | 0x26D0 |  | `0x006A53C0` | name of the object, given by the manager that creates it |
| `boss::ElectricBall` | `boss::bossBase` | 0x630 |  | `0x006A4948` | name of the object, a constant in the constructor |
| `boss::EnemyManager_006A3100` | `boss::bossBase` | 0x270 |  | `0x006A3100` | name of the object, a constant in the constructor; several classes have it |
| `boss::EnemyManager_006A4700` | `boss::bossBase` | 0x190 |  | `0x006A4700` | name of the object, a constant in the constructor; several classes have it |
| `boss::EnemyManager_006A4B00` | `boss::bossBase` | 0x130 |  | `0x006A4B00` | name of the object, a constant in the constructor; several classes have it |
| `boss::EnemyManager_006A5868` | `boss::bossBase` | 0x130 |  | `0x006A5868` | name of the object, a constant in the constructor; several classes have it |
| `boss::Explosion` | `boss::bossBase` | 0x250 |  | `0x006A5080` | name of the object, a constant in the constructor |
| `boss::FakeSpecter` | `boss::bossBase` | 0x740 |  | `0x006A4FF0` | name of the object, `FakeSpecter%d` |
| `boss::FallObjct` | `boss::bossBase` | 0x150 |  | `0x006A5820` | name of the object, a constant in the constructor |
| `boss::Fart` | `boss::bossBase` | 0x6A0 |  | `0x006A4C98` | name of the object, a constant in the constructor |
| `boss::FireBall` | `boss::bossBase` | 0x4F0 |  | `0x006A5578` | name of the object, a constant in the constructor |
| `boss::FireWave` | `boss::bossBase` | 0x400 |  | `0x006A4C08` | name of the object, a constant in the constructor |
| `boss::Floar` | `boss::bossBase` | 0x280 |  | `0x006A4F58` | name of the object, a constant in the constructor |
| `boss::FlyingTatol` | `boss::bossBase` | 0x830 |  | `0x006A41D8` | name of the object, a constant in the constructor |
| `boss::FTDEMO` | `boss::bossBase` | 0xE20 |  | `0x006A3FC8` | name of the object, a constant in the constructor |
| `boss::Giar` | `boss::bossBase` | 0x1A0 |  | `0x006A5968` | name of the object, a constant in the constructor |
| `boss::Gimmic` | `boss::bossBase` | 0x150 |  | `0x006A56F0` | name of the object, a constant in the constructor |
| `boss::GimmickManager` | `boss::bossBase` | 0x250 |  | `0x006A4670` | name of the object, a constant in the constructor |
| `boss::Goliac` | `boss::bossBase` | 0x1F0 |  | `0x006A3E10` | name of the object, a constant in the constructor |
| `boss::Goliac2` | `boss::bossBase` | 0x36C0 |  | `0x006A4108` | name of the object, a constant in the constructor |
| `boss::GoliacHead` | `boss::bossBase` | 0x1180 |  | `0x006A3E58` | name of the object, a constant in the constructor |
| `boss::HadouDan` | `boss::bossBase` | 0x300 |  | `0x006A4C50` | name of the object, a constant in the constructor |
| `boss::JanetWeapon` | `boss::bossBase` | 0x410 |  | `0x006A59B8` | name of the object, a constant in the constructor |
| `boss::Laser_006A48B8` | `boss::bossBase` | 0x950 |  | `0x006A48B8` | name of the object, a constant in the constructor; several classes have it |
| `boss::Laser_006A50C8` | `boss::bossBase` | 0x540 |  | `0x006A50C8` | name of the object, a constant in the constructor; several classes have it |
| `boss::Laser_006A5530` | `boss::bossBase` | 0x180 |  | `0x006A5530` | name of the object, a constant in the constructor; several classes have it |
| `boss::LaserGoli2` | `boss::bossBase` | 0x4C0 |  | `0x006A4310` | name of the object, a constant in the constructor |
| `boss::LiftField` | `boss::bossBase` | 0x420 |  | `0x006A4EB0` | name of the object, a constant in the constructor |
| `boss::LightCtrl` | `boss::bossBase` | 0x440 |  | `0x006A4870` | name of the object, a constant in the constructor |
| `boss::Manager` | `Entity` | 0x60 | 1 | `0x006A43F0` | tag |
| `boss::Manager_006A2ED0` | `boss::Manager` | 0x60 |  | `0x006A2ED0` | own name unknown; a class below `boss::Manager` |
| `boss::Manager_006A3DA8` | `boss::Manager` | 0x60 |  | `0x006A3DA8` | own name unknown; a class below `boss::Manager` |
| `boss::Manager_006A4068` | `boss::Manager` | 0x70 |  | `0x006A4068` | own name unknown; a class below `boss::Manager` |
| `boss::Manager_006A44A8` | `boss::Manager` | 0xA0 |  | `0x006A44A8` | own name unknown; a class below `boss::Manager` |
| `boss::Manager_006A49C0` | `boss::Manager` | 0x60 |  | `0x006A49C0` | own name unknown; a class below `boss::Manager` |
| `boss::Manager_006A4CF8` | `boss::Manager` | 0x60 |  | `0x006A4CF8` | own name unknown; a class below `boss::Manager` |
| `boss::Manager_006A51D0` | `boss::Manager` | 0x60 |  | `0x006A51D0` | own name unknown; a class below `boss::Manager` |
| `boss::Manager_006A5378` | `boss::Manager` | 0x70 |  | `0x006A5378` | own name unknown; a class below `boss::Manager` |
| `boss::Manager_006A56A8` | `boss::Manager` | 0x70 |  | `0x006A56A8` | own name unknown; a class below `boss::Manager` |
| `boss::Missile_006A4358` | `boss::bossBase` | 0x410 |  | `0x006A4358` | name of the object, a constant in the constructor; several classes have it |
| `boss::Missile_006A5180` | `boss::bossBase` | 0x4C0 |  | `0x006A5180` | name of the object, a constant in the constructor; several classes have it |
| `boss::Missile_006A5320` | `boss::bossBase` | 0x8B0 |  | `0x006A5320` | name of the object, a constant in the constructor; several classes have it |
| `boss::MissileLauncher` | `boss::bossBase` | 0x140 |  | `0x006A4FA0` | name of the object, a constant in the constructor |
| `boss::Pillar` | `boss::bossBase` | 0x150 |  | `0x006A4790` | name of the object, a constant in the constructor |
| `boss::Pink` | `boss::bossBase` | 0x2DE0 |  | `0x006A4540` | name of the object, a constant in the constructor |
| `boss::Red` | `boss::bossBase` | 0x1450 |  | `0x006A4A18` | name of the object, a constant in the constructor |
| `boss::Rock` | `boss::bossBase` | 0x340 |  | `0x006A55C0` | name of the object, a constant in the constructor |
| `boss::ShildSp` | `boss::bossBase` | 0x230 |  | `0x006A5038` | name of the object, a constant in the constructor |
| `boss::Specter` | `boss::bossBase` | 0x2DE0 |  | `0x006A4DD0` | name of the object, a constant in the constructor |
| `boss::StartDemo` | `boss::bossBase` | 0x730 |  | `0x006A40C0` | name of the object, a constant in the constructor |
| `boss::StartDemoSP1` | `boss::bossBase` | 0x830 |  | `0x006A4D88` | name of the object, a constant in the constructor |
| `boss::StartDemoSP2` | `boss::bossBase` | 0xAC0 |  | `0x006A4D40` | name of the object, a constant in the constructor |
| `boss::StreamManagerGA2` | `boss::bossBase` | 0x140 |  | `0x006A4220` | name of the object, a constant in the constructor |
| `boss::ThrowObject_006A4900` | `boss::bossBase` | 0x760 |  | `0x006A4900` | name of the object, `ThrowObject%02d`; two classes have it |
| `boss::ThrowObject_006A5110` | `boss::bossBase` | 0x360 |  | `0x006A5110` | name of the object, a constant in the constructor; two classes have it |
| `boss::TomoukiTestRobo` | `boss::bossBase` | 0x22B0 |  | `0x006A5220` | name of the object, a constant in the constructor |
| `boss::UFO` | `boss::bossBase` | 0x170 |  | `0x006A5450` | name of the object, a constant in the constructor |
| `boss::Util::MotionCamera` | `Entity` | 0xF0 | 1 | `0x006A3400` | tag |
| `boss::Wall` | `boss::bossBase` | 0x5C0 |  | `0x006A58B0` | name of the object, a constant in the constructor |
| `boss::Weak` | `boss::bossBase` | 0x660 |  | `0x006A3F68` | names of the two objects, `WeakL` and `WeakR` |
| `boss::WeakPointGoli2` | `boss::bossBase` | 0x8A0 |  | `0x006A42C0` | name of the object, a constant in the constructor |
| `boss::White` | `boss::bossBase` | 0x6F0 |  | `0x006A5608` | name of the object, a constant in the constructor |
| `boss::Yellow` | `boss::bossBase` | 0x33A0 |  | `0x006A5738` | name of the object, a constant in the constructor |
| `BreakableEntity` | `Entity` | 0xA80 | 5 | `0x006B4400` | tag `Breakable` |
| `BreathEntity` | `Entity` | 0x480 | 5 | `0x006B45A8` | tag `Breath` |
| `BulletEntity_006A4030` | `Entity` | 0x130 | 7 | `0x006A4030` | tag `Bullet`; several classes have it |
| `BulletEntity_006AEAB8` | `Entity` | 0x110 | 7 | `0x006AEAB8` | tag `Bullet`; several classes have it |
| `BulletEntity_006B3CE0` | `Entity` | 0x80 | 2 | `0x006B3CE0` | tag `Bullet`; several classes have it |
| `BulletEntity_006B4688` | `Entity` | 0x430 | 5 | `0x006B4688` | tag `Bullet`; several classes have it |
| `BulletEntity_hro_laser` | `BulletEntity_006B3CE0` | 0x90 |  | `0x006B1E48` | name of the object, a constant in the constructor |
| `BulletEntity_mgc_wave` | `BulletEntity_006B3CE0` | 0x90 |  | `0x006B2678` | name of the object, a constant in the constructor |
| `BulletEntity_sling_bomb` | `BulletEntity_006B3CE0` | 0x80 |  | `0x006B31C8` | name of the object, a constant in the constructor |
| `BusterEntity` | `Entity` | 0x120 | 2 | `0x006B3990` | tag `Buster` |
| `ButtonEntity` | `Entity` | 0x730 | 5 | `0x006B46C0` | tag, and the text `ButtonEntity:name:[%s]` |
| `CannonEntity` | `Entity` | 0xA00 | 5 | `0x006B4710` | tag `Cannon` |
| `CarEntity` | `Entity` | 0x430 | 5 | `0x006B47C0` | tag `Car` |
| `ChangeAreaEntity` | `Entity` | 0x210 | 5 | `0x006B4810` | tag `ChangeArea` |
| `ChipItemManagerEntity` | `Entity` | 0x580 | 8 | `0x006AD920` | tag, and the text `<unnamed>::ChipItemManagerEntity::ChipItemManagerEntity()` |
| `ChopCameraEntity` | `Entity` | 0xF0 | 5 | `0x006B4848` | tag `ChopCamera` |
| `CollidableEntity` | `Entity` | 0x280 | 5 | `0x006B48D8` | tag, and the text `CollidableEntity:` |
| `ConteLauncherEntity` | `Entity` | 0x620 | 1 | `0x006AFB78` | tag `ConteLauncher` |
| `ControllerEntity` | `Entity` | 0x200 | 5 | `0x006B4910` | tag, and the text `inControllerEntity` |
| `ControlTowerEntity` | `Entity` | 0x90 | 5 | `0x006B58C8` | tag `管制塔` ("control tower") |
| `CounterSwitchEntity` | `Entity` | 0x340 | 5 | `0x006B4998` | tag `CounterSwitch` |
| `DebugEntity` | `Entity` | 0x1A0 | 5 | `0x006B4C48` | tag `Debug` |
| `DemoLauncherEntity` | `Entity` | 0x8B0 | 1 | `0x006ADB78` | tag `DemoLauncher` |
| `DraggableEntity` | `Entity` | 0x390 | 5 | `0x006B4CB0` | tag, and the text `DraggableEntity:sts[%s]` |
| `DropableEntity` | `Entity` | 0x430 | 5 | `0x006B4DE0` | tag `Dropable` |
| `DummyMonkeyEntity` | `Entity` | 0x530 | 3 | `0x006B1100` | tag `DummyMonkey` |
| `EffectPlacerEntity` | `Entity` | 0x60 | 5 | `0x006A5F58` | tag `EffectPlacer` |
| `EnemyEntity` | `Entity` |  |  | `0x006A7BA8` | tag `Enemy`; the constructors of other enemies set this table first |
| `EnemyEntity_base` | `EnemyEntity` | 0xC70 | 4 | `0x006A7AE0` | tag `Enemy`; type name in the factory of the enemies |
| `EnemyEntity_default` | `EnemyEntity` | 0xB10 | 4 | `0x006A7FC8` | tag `Enemy`; the factory of the enemies builds it for every other type name |
| `EnemyEntity_manager` | `Entity` | 0x160 | 4 | `0x006A7AA8` | tag `Enemy`; type name in the factory of the enemies |
| `EnemyEntity_test` | `Entity` | 0x70 | 4 | `0x006A7A70` | tag `Enemy`; type name in the factory of the enemies |
| `EnemyEntity_zak_ape_ufo` | `Entity` | 0x1A30 | 4 | `0x006A7B38` | tag `Enemy`; type name in the factory of the enemies |
| `EnemyEntity_zak_btk_nrm` | `EnemyEntity` | 0xE60 | 4 | `0x006A7CB0` | tag `Enemy`; type name in the factory of the enemies, also `zak_btk_hlm` and `zak_btk_bak` |
| `EnemyEntity_zak_dro_yel` | `EnemyEntity` | 0x9D0 | 4 | `0x006A7C58` | tag `Enemy`; type name in the factory of the enemies, also `zak_dro_gre` and `zak_dro_red` |
| `EnemyEntity_zak_gen_nrm` | `Entity` | 0x9E0 | 4 | `0x006A7F20` | tag `Enemy`; type name in the factory of the enemies |
| `EnemyEntity_zak_gen_sky` | `Entity` | 0x30E0 | 4 | `0x006A7E78` | tag `Enemy`; type name in the factory of the enemies |
| `EnemyEntity_zak_kiz_cam` | `Entity` | 0xA60 | 4 | `0x006A7C20` | tag `Enemy`; type name in the factory of the enemies, also `zak_kiz_lgt` |
| `EnemyEntity_zak_pow_nrm` | `EnemyEntity` | 0x30E0 | 4 | `0x006A7DB0` | tag `Enemy`; type name in the factory of the enemies |
| `EnemyEntity_zak_shi_nrm` | `EnemyEntity` | 0xDB0 | 4 | `0x006A7D08` | tag `Enemy`; type name in the factory of the enemies |
| `EnemyEntity_zak_srb_nrm` | `Entity` | 0x3FA0 | 4 | `0x006A7B70` | tag `Enemy`; type name in the factory of the enemies |
| `EnemyEntity_zak_zou_nrm` | `Entity` | 0x36A0 | 4 | `0x006A7E18` | tag `Enemy`; type name in the factory of the enemies, also `zak_zou_man` |
| `EnemyJumpMoveEntity` | `Entity` | 0xB0 | 4 | `0x006A3468` | tag `EnemyJumpMove` |
| `Entity` |  | 0x60 |  | `0x006A2E98` | signature `enemy::zak_srb_nrm::BaseProcess::initialize(Entity*, ...)` |
| `EnvSeHolderEntity` | `Entity` | 0x90 | 5 | `0x006B4EE8` | tag `EnvSeHolder` |
| `ExploadeEntity` | `Entity` | 0xB0 | 7 | `0x006AE8E0` | tag `Exploade` |
| `FogHandlerEntity` | `Entity` | 0x3B0 | 5 | `0x006B4FA0` | tag `FogHandler` |
| `FogSelectorEntity` | `Entity` | 0xC0 | 5 | `0x006B4F68` | tag `FogSelector` |
| `ForceEntity` | `Entity` | 0x120 | 5 | `0x006B4FF0` | tag, and the text `ForceEntity:name[%s]` |
| `GalleryItemEntity` | `Entity` | 0xC0 | 5 | `0x006B5098` | tag `GalleryItem` |
| `GeneratorEntity` | `Entity` | 0x200 | 5 | `0x006B5100` | tag `Generator` |
| `genieEntity` | `Entity` | 0x6D0 | 2 | `0x006B2620` | tag `genie` |
| `GrenadeEntity` | `Entity` | 0x110 | 7 | `0x006AEA48` | tag `Grenade` |
| `GuideEntity` | `Entity` | 0x120 | 5 | `0x006B5150` | tag `Guide` |
| `HangerEntity` | `Entity` | 0x320 | 5 | `0x006B5188` | tag `Hanger` |
| `HeroSwitchEntity` | `Entity` | 0x130 | 5 | `0x006B5248` | tag `HeroSwitch` |
| `HugeSpecterEntity` | `Entity` | 0x200 | 5 | `0x006B5298` | tag `HugeSpecter` |
| `IcicleEntity` | `Entity` | 0x1D0 | 5 | `0x006B5490` | tag `Icicle` |
| `InfraredRaysEntity` | `Entity` | 0x1B0 | 5 | `0x006B5588` | tag, and the text `InfraredRaysEntity` |
| `KeepWatchOnEntity` | `Entity` | 0xC0 | 5 | `0x006B55D8` | tag |
| `LightHandlerEntity` | `Entity` | 0x3C0 | 5 | `0x006B5680` | tag `LightHandler` |
| `LimitCameraEntity` | `Entity` | 0x1E0 | 5 | `0x006B56B8` | tag `LimitCamera` |
| `Liq` | `Entity` | 0xB0 | 5 | `0x006B42B0` | tag; the constructor passes its own name `Liq::Liq` to the allocator |
| `MagnetCameraEntity` | `Entity` | 0x1F0 | 5 | `0x006B5718` | tag `MagnetCamera` |
| `MatTriggerEntity` | `Entity` | 0x230 | 5 | `0x006B5830` | tag `MatTrigger` |
| `MGSBikkuriManEntity` | `Entity` | 0xC80 | 8 | `0x006B03D8` | tag |
| `MGSBombEntity` | `Entity` | 0x90 | 5 | `0x006B04C0` | tag |
| `MGSBossProcEntity` | `Entity` | 0xC0 | 4 | `0x006B04F8` | tag |
| `MGSDogTagEntity` | `Entity` | 0xC0 | 8 | `0x006B0530` | tag |
| `MGSGenBombEntity` | `Entity` | 0xA0 | 4 | `0x006B0568` | tag |
| `MGSGeneratorEntity` | `Entity` | 0x1C0 | 5 | `0x006B0450` | tag `MGSGenerator` |
| `MGSGrenadeEntity` | `Entity` | 0xC0 | 5 | `0x006B05A0` | tag |
| `MGSHostageEntity` | `Entity` | 0x120 | 4 | `0x006B05D8` | tag |
| `MGSItemanEntity` | `Entity` | 0x70 | 8 | `0x006B0610` | tag |
| `MGSMetalEntity` | `Entity` | 0x360 | 4 | `0x006B0678` | tag |
| `MGSMineEntity` | `Entity` | 0x90 | 5 | `0x006B06E8` | tag |
| `MGSMMissileEntity` | `Entity` | 0xF0 | 7 | `0x006B06B0` | tag |
| `MGSMonicaEntity` | `Entity` | 0x60 | 4 | `0x006B0720` | tag |
| `MGSPlayerEntity` | `Entity` | 0x810 | 2 | `0x006B07E8` | tag `MGSPlayer` |
| `MGSRadarEntity` | `Entity` | 0x130 | 1 | `0x006B0758` | tag |
| `MGSSnakeEntity` | `Entity` | 0x90 | 4 | `0x006B07B0` | tag |
| `MissileEntity` | `Entity` | 0x160 | 7 | `0x006AEA80` | tag `Missile` |
| `MonkeyEntity` | `Entity` | 0x300 | 3 | `0x006B1498` | tag `Monkey` |
| `NinjaChildEntity` | `Entity` | 0x3B0 | 2 | `0x006B28B8` | tag `NinjaChild` |
| `ObjspawnEntity` | `Entity` | 0x200 | 5 | `0x006B5900` | tag `Objspawn` |
| `ParalyzerEntity` | `Entity` | 0x160 | 7 | `0x006AE950` | tag `Paralyzer` |
| `PersonalPhoneEntity` | `Entity` | 0x550 | 5 | `0x006B5CF0` | tag `PersonalPhone` |
| `PieceEntity` | `Entity` | 0x80 | 1 | `0x006AE3D8` | tag `Piece` |
| `PlatformEntity` | `Entity` | 0x610 | 5 | `0x006B5D40` | tag, and the text `PlatformEntity:[%s]` |
| `PlayerEntity` | `Entity` | 0x260 | 2 | `0x006B3918` | tag `Player` |
| `RAfterCamEntity` | `Entity` | 0x160 | 5 | `0x006B6C90` | tag `RAfterCam` |
| `RangeCameraEntity` | `Entity` | 0x1100 | 5 | `0x006B5E20` | tag `RangeCamera` |
| `RangeSwitchEntity` | `Entity` | 0x8D0 | 5 | `0x006B5FE0` | tag `RangeSwitch` |
| `RCCarEntity` | `Entity` | 0x440 | 2 | `0x006B30F0` | tag `RCCar` |
| `ReturnBulletEntity` | `Entity` | 0x390 | 7 | `0x006AE918` | tag `ReturnBullet` |
| `ReviveEntity` | `Entity` | 0xB0 | 5 | `0x006B6940` | tag, and the text `iReviveEntity` |
| `ReviveExEntity` | `Entity` | 0xB0 | 5 | `0x006B4F30` | tag `ReviveEx` |
| `RollerHandleEntity` | `Entity` | 0x510 | 5 | `0x006B6978` | tag `RollerHandle` |
| `RopeEntity` | `Entity` | 0x4E0 | 5 | `0x006B6A58` | tag `Rope` |
| `RoundCameraEntity` | `Entity` | 0x1C0 | 5 | `0x006B6BD0` | tag |
| `SaruCar2Entity` | `Entity` | 0xC30 | 5 | `0x006B5890` | tag `サルカー２` ("saru car 2") |
| `ScalesEntity` | `Entity` | 0x330 | 5 | `0x006B6D38` | tag `Scales` |
| `ScreenLauncherEntity` | `Entity` | 0x120 | 5 | `0x006B71E8` | tag `ScreenLauncher` |
| `ShockWaveEntity` | `Entity` | 0x110 | 7 | `0x006AE9D8` | tag `ShockWave` |
| `StationCameraEntity` | `Entity` | 0x340 | 5 | `0x006B6DF8` | tag `StationCamera` |
| `Stone` | `Entity` | 0x3A0 | 5 | `0x006B6EC8` | tag; the constructor passes its own name `Stone::Stone` |
| `StoneEntity_006AEA10` | `Entity` | 0x190 | 7 | `0x006AEA10` | tag `Stone`; several classes have it |
| `StrDemoLauncherEntity` | `Entity` | 0xF0 | 1 | `0x006AE5F0` | tag `StrDemoLauncher` |
| `SubCameraEntity` | `Entity` | 0xE0 | 5 | `0x006B6F18` | tag `SubCamera` |
| `TexScrollEntity` | `Entity` | 0xF0 | 5 | `0x006B4C10` | tag `TexScroll` |
| `TieEntity` | `Entity` | 0x590 | 5 | `0x006B6F88` | tag, and the text `TieEntity:name:[%s]` |
| `tmpEntity` | `Entity` | 0xC0 | 4 | `0x006B6D00` | tag `tmp` |
| `TrapSingleEntity` | `Entity` | 0x8B0 | 1 | `0x006B57E8` | tag `TrapSingle` |
| `TravelDemoManagerEntity_006B7120` | `Entity` | 0x150 | 5 | `0x006B7120` | tag `TravelDemoManager`; several classes have it |
| `TravelDemoManagerEntity_006B7198` | `Entity` | 0xB0 | 5 | `0x006B7198` | tag `TravelDemoManager`; several classes have it |
| `TutoControllerEntity` | `Entity` | 0x140 | 1 | `0x006AFAA0` | tag |
| `VehicleEntity` | `Entity` |  | 2 | `0x006B7428` | tag `Vehicle` |
| `VehicleEntity_006B7328` | `VehicleEntity` | 0xD80 |  | `0x006B7328` | own name unknown; a class below `VehicleEntity` |
| `VehicleEntity_boat` | `VehicleEntity` | 0xBC0 |  | `0x006B7250` | its effects are called `fx_vcl_boa_...` and `TP_boat_...` |
| `VehicleEntity_car` | `VehicleEntity` | 0xDA0 |  | `0x006B72A0` | its effects are called `fx_vcl_car_...` |
| `VehicleEntity_tank` | `VehicleEntity` | 0xB60 |  | `0x006B73C0` | its effects are called `fx_vcl_tnk_...` |

## States

| Class | Base | Size | Kind | Table | Name from |
|---|---|---:|---:|---|---|
| `AimingState` | `EntityState` | 0x50 |  | `0x006B4748` | name of the state |
| `BarrelClass` | `EntityState` | 0x50 |  | `0x006B5938` | name of the state |
| `BoatPathBehavior` | `EntityState` | 0x50 |  | `0x006B5BA0` | name of the state |
| `BreathPathBehavior` | `EntityState` | 0x40 |  | `0x006B59A8` | name of the state |
| `BrokenState` | `EntityState` | 0x50 |  | `0x006B5550` | name of the state |
| `CosPathBehavior` | `EntityState` | 0x50 |  | `0x006B5B68` | name of the state |
| `DraggingState` | `EntityState` | 0x60 |  | `0x006B5C48` | name of the state |
| `DragPathBehavior` | `EntityState` | 0x50 |  | `0x006B5A88` | name of the state |
| `DropState` | `EntityState` | 0x40 |  | `0x006B5518` | name of the state |
| `EndState` | `EntityState` | 0x40 |  | `0x006B5CB8` | name of the state |
| `EntityState` |  | 0x40 |  | `0x006B5648` | our name: the states of an entity (`VIdleState`, `AimingState`, ...) start from it |
| `EntityState_006B6398` | `EntityState` | 0x80 |  | `0x006B6398` | own name unknown; a class below `EntityState` |
| `EntityState_006B63D0` | `EntityState` | 0x50 |  | `0x006B63D0` | own name unknown; a class below `EntityState` |
| `FireingState` | `EntityState` | 0x60 |  | `0x006B4788` | name of the state |
| `GDownChop` | `EntityState` | 0x50 |  | `0x006B52D0` | name of the state |
| `GIdle` | `EntityState` | 0x50 |  | `0x006B5340` | name of the state |
| `GUpLaser` | `EntityState` | 0x40 |  | `0x006B53B0` | name of the state |
| `HandDownState` | `EntityState` | 0x50 |  | `0x006B53E8` | name of the state |
| `HandUpState` | `EntityState` | 0x50 |  | `0x006B5458` | name of the state |
| `IdlePathBehavior` | `EntityState` | 0x40 |  | `0x006B5C80` | name of the state |
| `IdleState_006B5308` | `EntityState` | 0x50 |  | `0x006B5308` | name of the state; several classes have it |
| `IdleState_006B5AC0` | `EntityState` | 0x50 |  | `0x006B5AC0` | name of the state; several classes have it |
| `LaserState` | `EntityState` | 0x60 |  | `0x006B5420` | name of the state |
| `LoopTrip` | `EntityState` | 0x50 |  | `0x006B5B30` | name of the state |
| `MovingDirState` | `EntityState` | 0x50 |  | `0x006B5378` | name of the state |
| `PrepareState` | `EntityState` | 0x50 |  | `0x006B54E0` | name of the state |
| `RollerHandlePathBehavior` | `EntityState` | 0x50 |  | `0x006B5A50` | name of the state |
| `RoundTripPathBehavior` | `EntityState` | 0x60 |  | `0x006B5BD8` | name of the state |
| `Seesaw` | `EntityState` | 0x1A0 |  | `0x006B6540` | name of the state |
| `State_cooldown` | `EntityState` | 0x50 |  | `0x006B6898` | name of the state |
| `State_dash_ball` | `EntityState` | 0x70 |  | `0x006B65E8` | name of the state |
| `State_dependdoor` | `EntityState` | 0x50 |  | `0x006B60F8` | name of the state |
| `State_eaves` | `EntityState` | 0x50 |  | `0x006B6328` | name of the state |
| `State_eaves_single` | `EntityState` | 0x50 |  | `0x006B62B8` | name of the state |
| `State_enemyspawn` | `EntityState` | 0x130 |  | `0x006B6658` | name of the state |
| `State_energycharger` | `EntityState` | 0x60 |  | `0x006B61A0` | name of the state |
| `State_expand` | `EntityState` | 0x50 |  | `0x006B6280` | name of the state |
| `State_falling` | `EntityState` | 0x50 |  | `0x006B68D0` | name of the state |
| `State_in_006B6718` | `EntityState` | 0x50 |  | `0x006B6718` | name of the state; several classes have it |
| `State_in_006B6860` | `EntityState` | 0x40 |  | `0x006B6860` | name of the state; several classes have it |
| `State_included` | `EntityState` | 0x60 |  | `0x006B6908` | name of the state |
| `State_including_for_inrange` | `EntityState` | 0x60 |  | `0x006B6788` | name of the state |
| `State_kite` | `EntityState` | 0x80 |  | `0x006B6750` | name of the state |
| `State_majin_stage` | `EntityState` | 0x50 |  | `0x006B6440` | name of the state |
| `State_none_006B44B8` | `EntityState` | 0x40 |  | `0x006B44B8` | name of the state; several classes have it |
| `State_none_006B4948` | `EntityState` | 0x40 |  | `0x006B4948` | name of the state; several classes have it |
| `State_none_006B64E8` | `EntityState` | 0x40 |  | `0x006B64E8` | name of the state; several classes have it |
| `State_omen` | `EntityState` | 0x50 |  | `0x006B66E0` | name of the state |
| `State_out_006B6360` | `EntityState` | 0x50 |  | `0x006B6360` | name of the state; several classes have it |
| `State_out_006B6578` | `EntityState` | 0x40 |  | `0x006B6578` | name of the state; several classes have it |
| `State_rotpanel` | `EntityState` | 0x50 |  | `0x006B4480` | name of the state |
| `State_scene_particle` | `EntityState` | 0x50 |  | `0x006B64B0` | name of the state |
| `State_spawn_item` | `EntityState` | 0x60 |  | `0x006B6620` | name of the state |
| `State_stg_sts` | `EntityState` | 0x50 |  | `0x006B6478` | name of the state |
| `State_turnfloor` | `EntityState` | 0x50 |  | `0x006B6050` | name of the state |
| `State_waitfortouch` | `EntityState` | 0x50 |  | `0x006B62F0` | name of the state |
| `State_waiting_for_inrange` | `EntityState` | 0x50 |  | `0x006B6408` | name of the state |
| `State_warpout` | `EntityState` | 0x50 |  | `0x006B67C0` | name of the state |
| `State_watching_trigger` | `EntityState` | 0x40 |  | `0x006B61D8` | name of the state |
| `TriggerPathBehavior` | `EntityState` | 0x50 |  | `0x006B59E0` | name of the state |
| `VBeginShaking` | `EntityState` | 0x50 |  | `0x006B4E68` | name of the state |
| `VBindingState` | `EntityState` | 0xA0 |  | `0x006B6B60` | name of the state |
| `VBrokenState` | `EntityState` | 0x50 |  | `0x006B4508` | name of the state |
| `VDeactiveState` | `EntityState` | 0x40 |  | `0x006ADC08` | name of the state |
| `VDemoState` | `EntityState` | 0x40 |  | `0x006ADC40` | name of the state |
| `VDragging` | `EntityState` | 0x50 |  | `0x006B4D70` | name of the state |
| `VFalling_006B4DA8` | `EntityState` | 0x40 |  | `0x006B4DA8` | name of the state; several classes have it |
| `VFalling_006B4EA0` | `EntityState` | 0x90 |  | `0x006B4EA0` | name of the state; several classes have it |
| `VFix` | `EntityState` | 0x50 |  | `0x006B4D20` | name of the state |
| `VFlowState` | `EntityState` | 0xB0 |  | `0x006B4650` | name of the state |
| `VIdleState_006B4540` | `EntityState` | 0x40 |  | `0x006B4540` | name of the state; several classes have it |
| `VIdleState_006B5E68` | `EntityState` | 0x50 |  | `0x006B5E68` | name of the state; several classes have it |
| `VIdleState_006B6AD8` | `EntityState` | 0x40 |  | `0x006B6AD8` | name of the state, `_VIdleState` |
| `VInitState` | `EntityState` | 0x40 |  | `0x006B4618` | name of the state |
| `VInrangeButNotAcute` | `EntityState` | 0x40 |  | `0x006B5F38` | name of the state |
| `VInterpolate` | `EntityState` | 0x50 |  | `0x006B4260` | name of the state |
| `VLocalIdleState` | `EntityState` | 0x50 |  | `0x006B4448` | name of the state |
| `VMove` | `EntityState` | 0x50 |  | `0x006B5C10` | name of the state |
| `VProhibitState` | `EntityState` | 0x50 |  | `0x006B69C8` | name of the state |
| `VReleaseJumping` | `EntityState` | 0x50 |  | `0x006B6B98` | name of the state |
| `VSleepState` | `EntityState` | 0x40 |  | `0x006ADBB0` | name of the state |
| `VSnow` | `EntityState` | 0x50 |  | `0x006B5060` | name of the state |
| `VStop_006B4210` | `EntityState` | 0x50 |  | `0x006B4210` | name of the state; several classes have it |
| `VStop_006B5A18` | `EntityState` | 0x40 |  | `0x006B5A18` | name of the state; several classes have it |
| `VThrowingState` | `EntityState` |  |  | `0x006B6AA0` | name of the state |
| `VWaitingForDamage` | `EntityState` | 0x40 |  | `0x006B6A00` | name of the state |
| `VWaitingForEscape_006B5210` | `EntityState` | 0x50 |  | `0x006B5210` | name of the state; several classes have it |
| `VWaitingForEscape_006B5788` | `EntityState` | 0x50 |  | `0x006B5788` | name of the state; several classes have it |
| `VWaitingForEscape_006B65B0` | `EntityState` | 0x50 |  | `0x006B65B0` | name of the state; several classes have it |
| `VWaitingForEscape_006B6DC0` | `EntityState` | 0x50 |  | `0x006B6DC0` | name of the state; several classes have it |
| `VWaitingForEscape_006B6E90` | `EntityState` | 0x50 |  | `0x006B6E90` | name of the state; several classes have it |
| `VWaitingForTouchState_006B51C0` | `EntityState` | 0x50 |  | `0x006B51C0` | name of the state; several classes have it |
| `VWaitingForTouchState_006B5750` | `EntityState` | 0x50 |  | `0x006B5750` | name of the state; several classes have it |
| `VWaitingForTouchState_006B6018` | `EntityState` | 0x50 |  | `0x006B6018` | name of the state; several classes have it |
| `VWaitingForTouchState_006B6B10` | `EntityState` | 0x50 |  | `0x006B6B10` | name of the state; several classes have it |
| `VWaitingForTouchState_006B6C20` | `EntityState` | 0x50 |  | `0x006B6C20` | name of the state; several classes have it |
| `VWaitingForTouchState_006B6D70` | `EntityState` | 0x50 |  | `0x006B6D70` | name of the state; several classes have it |
| `VWaitingForTouchState_006B6E30` | `EntityState` | 0x50 |  | `0x006B6E30` | name of the state; several classes have it |
| `VWaitingIdle_006B4CE8` | `EntityState` | 0x50 |  | `0x006B4CE8` | name of the state; several classes have it |
| `VWaitingIdle_006B4E18` | `EntityState` | 0x40 |  | `0x006B4E18` | name of the state; several classes have it |
| `VWater` | `EntityState` | 0x40 |  | `0x006B5028` | name of the state |
| `VWorking` | `EntityState` | 0x60 |  | `0x006B6C58` | name of the state |
| `WaitingForComeInState` | `EntityState` | 0x50 |  | `0x006B5EA0` | name of the state |
| `WaitingForGetOut` | `EntityState` | 0x90 |  | `0x006B5F70` | name of the state |

## Functions of each class

`construct_base`, `destruct_base`: the copies that GCC 3 makes for derived classes (C2, D2). `delete`: the
destructor that also frees the object (D0). `create`: allocates the object and calls its constructor. A source is given
where the file is not called after the function.

- **AimingState**: `destruct` 0x005C96E0, `delete` 0x005C9704, `onUpdate` 0x005C9738
- **AlertTriggerEntity**: `create` 0x00371684, `destruct` 0x005BA0C8, `delete` 0x005BA0E4, `query` 0x005BA168, `preDraw` 0x005BA18C, `update` 0x005BA198
- **AntLionEntity**: `create` 0x00371718, `destruct` 0x005BA624 (src/auto/auto_005B.c), `delete` 0x005BA634, `onTouch` 0x005BA61C (src/auto/auto_005B.c), `preDraw` 0x005BA244, `draw` 0x005BA49C, `interact` 0x005BA2E8, `update` 0x005BA210
- **AreaCameraEntity**: `create` 0x00322234, `construct_base` 0x00321C74, `construct` 0x00321DD8 (src/cpp/0032/AreaCameraEntity_construct_base.cpp), `destruct_base` 0x00321F3C, `destruct` 0x00321FE8 (src/cpp/0032/AreaCameraEntity_construct_base.cpp), `delete` 0x003220A4 (src/cpp/0032/AreaCameraEntity_construct_base.cpp), `onTouch` 0x00322200, `preDraw` 0x00322168, `interact` 0x003221F0 (src/auto/auto_0032.c), `update` 0x003221F8 (src/auto/auto_0032.c)
- **AttrVolSwitchEntity**: `create` 0x00371820, `construct` 0x005BA654, `destruct` 0x005BB33C, `delete` 0x005BB428 (src/m2c/005B/AttrVolSwitchEntity_destruct.c), `query` 0x005BB318, `getMatrix` 0x005BB02C (src/auto/auto_005B.c), `onTouch` 0x005BB024 (src/auto/auto_005B.c), `preDraw` 0x005BB034, `draw` 0x005BB218, `update` 0x005BB110
- **BananaTrapEntity**: `create` 0x00239188 (src/m2c/0023/object_factories_0023.c), `construct` 0x004F4C60, `destruct` 0x004FA06C, `delete` 0x004FA0EC, `query` 0x004F992C, `onKill` 0x004FA00C, `preDraw` 0x004F9DA0, `interact` 0x004F9E48, `update` 0x004F9A60, `virtual_2C` 0x004F9A3C
- **BarEntity**: `create` 0x00371950, `construct` 0x005BBD04, `destruct` 0x005BCB44, `delete` 0x005BCC44, `query` 0x005BC330, `onTouch` 0x005BC354, `onHit` 0x005BC618 (src/auto/auto_005B.c), `preDraw` 0x005BC620, `draw` 0x005BCAE4, `interact` 0x005BC874, `update` 0x005BC89C
- **BarrelClass**: `destruct` 0x005EDC88, `delete` 0x005EDCAC, `onUpdate` 0x005EDCE0
- **BarrelEntity**: `create` 0x00371CDC, `construct` 0x005BD314, `destruct` 0x005BE1D0, `delete` 0x005BE2C8 (src/m2c/005B/BarrelEntity_destruct.c), `onTouch` 0x005BDF3C, `onHit` 0x005BDFF8, `preDraw` 0x005BD9A8, `draw` 0x005BDD6C, `interact` 0x005BDD64, `update` 0x005BD70C
- **BehindCameraEntity**: `create` 0x00371D20, `destruct` 0x005BEE38, `delete` 0x005BEE80, `query` 0x005BEE14, `onTouch` 0x005BEE0C (src/auto/auto_005B.c), `preDraw` 0x005BEDFC, `draw` 0x005BEE04 (src/auto/auto_005B.c), `update` 0x005BEB2C
- **BoatPathBehavior**: `destruct` 0x005EE0F4, `delete` 0x005EE118, `onUpdate` 0x005EE58C
- **boss::Antenna**: `construct` 0x0044D2AC, `destruct` 0x0044DCA8, `delete` 0x0044DDC4 (src/cpp/0044/boss_Antenna_destruct.cpp), `doUpdate` 0x0044DEE4, `getStateName` 0x0044DC84
- **boss::Beam**: `construct` 0x00485A80, `destruct` 0x00486A60, `delete` 0x00486ABC, `interact` 0x00486BE8, `getWorldMatrix` 0x00486D88, `doUpdate` 0x00486B1C, `getStateName` 0x00486A38
- **boss::BGMCtrl**: `destruct` 0x0046A1BC (src/m2c/0046/boss_BGMCtrl_delete.c), `delete` 0x0046A1F8, `doUpdate` 0x0046A2DC, `doPreDraw` 0x0046A238, `getStateName` 0x0046A198
- **boss::Blue2**: `create` 0x00104558, `construct` 0x00442BA4, `destruct` 0x0044A06C, `delete` 0x0044A150 (src/cpp/0044/boss_Blue2_destruct.cpp), `query` 0x0044A8AC, `getMatrix` 0x0044AD54, `onKill` 0x0044A238, `onHit` 0x0044AEC4, `getWorldMatrix` 0x0044A964, `doUpdate` 0x0044A3E4, `doPreDraw` 0x0044A5D8, `getStateName` 0x0044A044, `virtual_40` 0x0044A2B0, `virtual_44` 0x0044A2E0, `virtual_48` 0x0044A32C, `virtual_4C` 0x0044A900 (src/m2c/0044/resource_key_lookup_0044.c), `virtual_50` 0x0044ABF8, `virtual_54` 0x0044AC18, `virtual_58` 0x0044AC40, `virtual_5C` 0x0044AC68 (src/auto/auto_0044.c), `virtual_60` 0x0044AC88 (src/auto/auto_0044.c), `virtual_64` 0x0044ACA8 (src/auto/auto_0044.c), `virtual_68` 0x0044ACC8, `virtual_6C` 0x0044AD30
- **boss::bossBase**: `construct_base` 0x00103AB0, `construct` 0x00103BCC (src/cpp/0010/boss_bossBase_construct_base.cpp), `destruct_base` 0x00103CE8, `destruct` 0x00103D34, `delete` 0x00103D80, `preDraw` 0x001040FC, `update` 0x00103FE4, `getWorldMatrix` 0x00103998, `virtual_30` 0x00103DD0 (src/auto/auto_0010.c), `doUpdate` 0x004420C0 (src/auto/auto_0044.c), `doPreDraw` 0x004420C8 (src/auto/auto_0044.c), `getStateName` 0x004420D0 (src/auto/auto_0044.c)
- **boss::bossBase_006A43B8**: `create` 0x00111A8C, `destruct` 0x00461E64, `delete` 0x00461E74, `update` 0x00461E94
- **boss::bossBase_006A54E8**: `construct` 0x00487B8C, `destruct` 0x0048C328, `delete` 0x0048C364, `onHit` 0x0048D0EC, `getWorldMatrix` 0x0048CF2C, `doUpdate` 0x0048D25C, `doPreDraw` 0x0048D1AC
- **boss::CameraCtrl**: `destruct` 0x0045A840, `delete` 0x0045A87C, `doUpdate` 0x0045A8BC, `getStateName` 0x0045A81C
- **boss::Cannon**: `construct` 0x00454674, `destruct` 0x00456EE0, `delete` 0x00456F40, `doUpdate` 0x00456FA4, `getStateName` 0x00456EB8
- **boss::Curtain**: `destruct` 0x00469204, `delete` 0x00469228, `doUpdate` 0x0046925C (src/auto/auto_0046.c), `getStateName` 0x004691DC
- **boss::Cutin**: `create` 0x0010A16C, `construct_base` 0x001099C0, `construct` 0x00109B34, `destruct_base` 0x00109DE4, `destruct` 0x00109E70, `delete` 0x00109EFC, `draw` 0x00109DA4, `update` 0x00109CA8, `virtual_2C` 0x00109F8C, `virtual_30` 0x0010A068
- **boss::DemoProxy**: `construct` 0x0046A99C, `destruct` 0x0046C958, `delete` 0x0046C974, `update` 0x0046C9A0
- **boss::Dinamite**: `construct` 0x0044BF30, `destruct` 0x0044C480, `delete` 0x0044C4D0, `onKill` 0x0044C438, `onHit` 0x0044CDF8, `getWorldMatrix` 0x0044CF0C, `doUpdate` 0x0044C524, `doPreDraw` 0x0044CD8C, `getStateName` 0x0044C410
- **boss::Drag**: `construct` 0x00468E50, `destruct` 0x00453C54, `delete` 0x00453C94, `preDraw` 0x00110DE0 (src/auto/auto_0011.c), `interact` 0x00110DE8
- **boss::Dragon**: `construct` 0x00487384 (src/cpp/0048/boss_construct.cpp), `destruct` 0x00488418 (src/m2c/0048/boss_Dragon_delete.c), `delete` 0x00488670, `getMatrix` 0x004888CC, `onTouch` 0x0048894C, `onHit` 0x00488E44, `interact` 0x00488CF0, `doUpdate` 0x00489304, `doPreDraw` 0x00488A3C, `getStateName` 0x00487D48, `virtual_40` 0x00489220, `virtual_44` 0x004892B8, `virtual_48` 0x00489978, `virtual_4C` 0x004899C4
- **boss::ElectricBall**: `construct` 0x004699A4, `destruct` 0x0046AE54, `delete` 0x0046AE98, `onKill` 0x0046AEE0, `interact` 0x0046AFFC, `doUpdate` 0x0046AEF8
- **boss::EnemyManager_006A3100**: `construct` 0x00442150, `destruct` 0x004435B4, `delete` 0x00443648 (src/cpp/0044/boss_EnemyManager_006A3100_destruct.cpp), `doUpdate` 0x004436E0, `getStateName` 0x00443590, `virtual_40` 0x0044377C
- **boss::EnemyManager_006A4700**: `destruct` 0x004692F8, `delete` 0x0046931C, `doUpdate` 0x00469350, `getStateName` 0x004692D4
- **boss::EnemyManager_006A4B00**: `destruct` 0x0046D3D0, `delete` 0x0046D3F4, `doUpdate` 0x0046D428, `getStateName` 0x0046D3AC
- **boss::EnemyManager_006A5868**: `destruct` 0x0048FD58, `delete` 0x0048FD7C, `doUpdate` 0x0048FDB0, `getStateName` 0x0048FD34
- **boss::Explosion**: `construct` 0x0047E1C0, `destruct` 0x0047FB98, `delete` 0x0047FBD4, `onKill` 0x0047FB84 (src/auto/auto_0047_wrapper.c), `interact` 0x0047FDA4, `doUpdate` 0x0047FC14, `getStateName` 0x0047FB60
- **boss::FakeSpecter**: `construct` 0x0047E7AC, `destruct` 0x00480720, `delete` 0x004807A0, `onKill` 0x004806D4, `onHit` 0x00480594, `doUpdate` 0x00480824, `doPreDraw` 0x004808A8, `getStateName` 0x00480570
- **boss::FallObjct**: `destruct` 0x0048FE98, `delete` 0x0048FEBC, `doUpdate` 0x0048FEF0, `getStateName` 0x0048FE74
- **boss::Fart**: `construct` 0x00474928, `destruct` 0x00475158 (src/m2c/0047/boss_Fart_delete.c), `delete` 0x004751A4, `onKill` 0x004751F4 (src/auto/auto_0047.c), `interact` 0x00475270, `doUpdate` 0x004751FC, `doPreDraw` 0x00475268 (src/auto/auto_0047.c), `getStateName` 0x00475134
- **boss::FireBall**: `construct` 0x0048CAA0, `destruct` 0x0048D358, `delete` 0x0048D3D4 (src/cpp/0048/boss_FireBall_destruct.cpp), `onKill` 0x0048EAA8 (src/auto/auto_0048_wrapper.c), `interact` 0x0048E938, `virtual_30` 0x0048EABC, `doUpdate` 0x0048E760
- **boss::FireWave**: `construct` 0x00474CFC, `destruct` 0x004758F8, `delete` 0x00475944, `onKill` 0x004758E4, `interact` 0x00475694, `doUpdate` 0x00475994, `getStateName` 0x00475670
- **boss::Floar**: `construct` 0x00476C80, `destruct` 0x0047E2F4, `delete` 0x0047E344, `doUpdate` 0x0047E398, `doPreDraw` 0x0047E488, `getStateName` 0x0047E2D0
- **boss::FlyingTatol**: `construct` 0x00458610, `destruct` 0x0045A5E0, `delete` 0x0045A684 (src/cpp/0045/boss_FlyingTatol_destruct.cpp), `doUpdate` 0x0045A72C, `doPreDraw` 0x0045A7C8, `getStateName` 0x0045A5B8
- **boss::FTDEMO**: `construct` 0x00456648, `destruct` 0x00457490, `delete` 0x004575A0 (src/cpp/0045/boss_FTDEMO_destruct.cpp), `doUpdate` 0x004576B4, `getStateName` 0x00457468
- **boss::Giar**: `construct` 0x0048F684, `destruct` 0x004970D8, `delete` 0x004970FC, `doUpdate` 0x00497130, `doPreDraw` 0x00497170, `getStateName` 0x004970B4
- **boss::Gimmic**: `construct` 0x0048F4F8, `destruct` 0x004963D0, `delete` 0x004963F4, `onKill` 0x00496428, `onTouch` 0x0049646C, `doUpdate` 0x00496748, `doPreDraw` 0x0049659C, `getStateName` 0x004963A8
- **boss::GimmickManager**: `construct` 0x004633B4, `destruct` 0x0046A39C, `delete` 0x0046A3E0, `doUpdate` 0x0046A428, `getStateName` 0x0046A374
- **boss::Goliac**: `construct` 0x0045425C, `destruct` 0x004564BC, `delete` 0x00456520 (src/cpp/0045/boss_Goliac_destruct.cpp), `onKill` 0x0045648C, `doUpdate` 0x00456588, `doPreDraw` 0x004565C0, `getStateName` 0x00456468
- **boss::Goliac2**: `construct` 0x004587C0, `destruct` 0x0045BAC8, `delete` 0x0045BD38, `getMatrix` 0x0045B94C, `onHit` 0x0045D33C, `interact` 0x0045D2F4, `getWorldMatrix` 0x0045D30C (src/m2c/0010/matrix_records.c), `doUpdate` 0x0045BFB0, `doPreDraw` 0x0045D2B4, `getStateName` 0x0045B8AC
- **boss::GoliacHead**: `construct` 0x00453D30, `destruct` 0x00454AF4, `delete` 0x00454C54 (src/cpp/0045/boss_GoliacHead_destruct.cpp), `getMatrix` 0x004554AC, `onTouch` 0x00455424, `onHit` 0x004557C8, `interact` 0x00455690, `doUpdate` 0x00454DB8, `doPreDraw` 0x00455260, `getStateName` 0x00454ACC, `virtual_40` 0x0045634C (src/auto/auto_0045.c), `virtual_44` 0x00456370, `virtual_48` 0x00456390, `virtual_4C` 0x00456438
- **boss::HadouDan**: `construct` 0x00474B80, `destruct` 0x00475378, `delete` 0x004753BC, `onKill` 0x00475404, `interact` 0x00475560, `doUpdate` 0x00475438, `doPreDraw` 0x00475544, `getStateName` 0x00475354
- **boss::JanetWeapon**: `construct` 0x00496BBC, `destruct` 0x00497394, `delete` 0x004973D8, `interact` 0x0049771C, `getWorldMatrix` 0x004977F8, `doUpdate` 0x0049752C, `doPreDraw` 0x004976E0
- **boss::Laser_006A48B8**: `construct` 0x00469CF8, `destruct` 0x0046BEEC, `delete` 0x0046BF44, `onKill` 0x0046BFA0 (src/auto/auto_0046_wrapper.c), `interact` 0x0046C10C, `doUpdate` 0x0046BFB4, `getStateName` 0x0046BEC8
- **boss::Laser_006A50C8**: `construct` 0x0047DF38, `destruct` 0x0047F828, `delete` 0x0047F880, `onKill` 0x0047F814 (src/auto/auto_0047_wrapper.c), `interact` 0x0047FA84, `doUpdate` 0x0047F8DC, `getStateName` 0x0047F7F0
- **boss::Laser_006A5530**: `create` 0x0048A10C, `destruct` 0x0048C2D0, `delete` 0x0048C2F4, `onKill` 0x0048CF18, `doUpdate` 0x0048CD40
- **boss::LaserGoli2**: `construct` 0x00460124, `destruct` 0x004616B8, `delete` 0x0046170C, `onKill` 0x004616A4 (src/auto/auto_0046_wrapper.c), `interact` 0x004618CC, `getWorldMatrix` 0x00461764, `doUpdate` 0x00461A80, `doPreDraw` 0x00461B94, `getStateName` 0x0046167C
- **boss::LiftField**: `construct` 0x00475D04, `destruct` 0x00476FF8, `delete` 0x00477064 (src/cpp/0047/boss_LiftField_destruct.cpp), `doUpdate` 0x004770D4, `doPreDraw` 0x004772D4 (src/auto/auto_0047.c), `getStateName` 0x00476FD4
- **boss::LightCtrl**: `construct` 0x00469F6C (src/cpp_fforce_addr/0046/light_control_0046.cpp), `destruct` 0x0046C2C4, `delete` 0x0046C2E8, `doUpdate` 0x0046C31C, `getStateName` 0x0046C2A0
- **boss::Manager**: `construct_base` 0x00111B14 (src/m2c/0011/boss_manager.c), `construct` 0x00111B8C (src/m2c/0011/boss_manager.c), `destruct_base` 0x00111C04, `destruct` 0x00111C78, `delete` 0x00111CEC, `preDraw` 0x0011222C, `update` 0x00111D64, `onDebugPad200` 0x00442130 (src/auto/auto_0044.c), `onDebugPad80` 0x00442138 (src/auto/auto_0044.c), `onDebugPad100` 0x00442140 (src/auto/auto_0044.c), `onDebugPad40` 0x00442148 (src/auto/auto_0044.c)
- **boss::Manager_006A2ED0**: `create` 0x001045A8, `destruct` 0x004420D8, `delete` 0x004420FC
- **boss::Manager_006A3DA8**: `create` 0x00111004, `destruct` 0x00453CD8, `delete` 0x00453CFC
- **boss::Manager_006A4068**: `create` 0x001114C8, `construct` 0x00457D4C, `destruct` 0x00458588, `delete` 0x004585AC
- **boss::Manager_006A44A8**: `create` 0x00112548, `construct` 0x00461F80, `destruct` 0x00462268, `delete` 0x004622A4, `onDebugPad200` 0x00462E24, `onDebugPad40` 0x00462E04
- **boss::Manager_006A49C0**: `create` 0x00112CE8, `construct` 0x0046CA74, `destruct` 0x0046CB28, `delete` 0x0046CB4C
- **boss::Manager_006A4CF8**: `create` 0x001134A4, `construct` 0x00475A84, `destruct` 0x00475CAC, `delete` 0x00475CD0, `onDebugPad100` 0x00476C78 (src/auto/auto_0047.c), `onDebugPad40` 0x00476C44
- **boss::Manager_006A51D0**: `create` 0x00113C94, `destruct` 0x00481AE0, `delete` 0x00481B04
- **boss::Manager_006A5378**: `create` 0x00114000 (src/m2c/0011/boss_manager.c), `destruct` 0x0048732C, `delete` 0x00487350, `update` 0x00487A0C, `onDebugPad80` 0x00487A74
- **boss::Manager_006A56A8**: `create` 0x00114994 (src/m2c/0011/boss_manager.c), `destruct` 0x0048EB78, `delete` 0x0048EB9C
- **boss::Missile_006A4358**: `construct` 0x0045FEE4, `destruct` 0x00460AA8, `delete` 0x00460AFC, `onKill` 0x00460A08, `interact` 0x0046138C, `getWorldMatrix` 0x00460F28, `doUpdate` 0x00460B54, `doPreDraw` 0x00460B84, `getStateName` 0x004609E4
- **boss::Missile_006A5180**: `construct` 0x0047F438, `destruct` 0x00481030, `delete` 0x00481088, `onKill` 0x00480F90, `interact` 0x00480EA8, `getWorldMatrix` 0x004814E4, `doUpdate` 0x004810E4, `doPreDraw` 0x00481138, `getStateName` 0x00480F6C
- **boss::Missile_006A5320**: `construct` 0x004856F4, `destruct` 0x00485CC8, `delete` 0x00485D14, `interact` 0x004861CC, `getWorldMatrix` 0x004861E4, `doUpdate` 0x00485D64, `doPreDraw` 0x00485DF0, `getStateName` 0x00485CA4
- **boss::MissileLauncher**: `destruct` 0x0047DCE8, `delete` 0x0047DD0C, `onKill` 0x0047DCD4, `doUpdate` 0x0047DD40
- **boss::Pillar**: `destruct` 0x00468F28, `delete` 0x00468F4C, `doUpdate` 0x00468F80, `getStateName` 0x00468F00
- **boss::Pink**: `construct` 0x004624BC, `destruct` 0x00463EA8 (src/m2c/0046/boss_Pink_delete.c), `delete` 0x00464180, `query` 0x004650B8, `getMatrix` 0x00464DD8, `onKill` 0x0046445C, `onHit` 0x0046510C, `interact` 0x00464F54, `getWorldMatrix` 0x0046869C, `doUpdate` 0x004647D4, `doPreDraw` 0x00464C24, `getStateName` 0x00463E80, `virtual_40` 0x00464490, `virtual_44` 0x004644BC, `virtual_48` 0x0046456C, `virtual_4C` 0x0046461C, `virtual_50` 0x004646C8, `virtual_54` 0x00464758, `virtual_58` 0x00464788, `virtual_5C` 0x00464A60 (src/m2c/0046/resource_key_lookup_0046.c), `virtual_60` 0x00464AC4 (src/auto/auto_0046.c), `virtual_64` 0x00464AE4, `virtual_68` 0x00464B0C, `virtual_6C` 0x00464B34 (src/auto/auto_0046.c), `virtual_70` 0x00464B54 (src/auto/auto_0046.c), `virtual_74` 0x00464B74 (src/auto/auto_0046.c), `virtual_78` 0x00464B94, `virtual_7C` 0x00464C00
- **boss::Red**: `construct` 0x0046CB80, `destruct` 0x0046E288, `delete` 0x0046E3A8 (src/cpp/0046/boss_Red_destruct.cpp), `query` 0x0046EDF8, `getMatrix` 0x00474724, `onKill` 0x0046E4CC, `onHit` 0x0046F248, `interact` 0x0046F09C, `doUpdate` 0x0046E7F4, `doPreDraw` 0x0046EE4C (src/vu0/0046/boss_stage_update_0046.cpp), `getStateName` 0x0046E260, `virtual_40` 0x0046E520, `virtual_44` 0x0046E594, `virtual_48` 0x0046E628, `virtual_4C` 0x0046E678, `virtual_50` 0x0046E724, `virtual_54` 0x0046E7C0, `virtual_58` 0x0046F190 (src/auto/auto_0046.c), `virtual_5C` 0x0046F1B0, `virtual_60` 0x0046F224, `virtual_64` 0x0046F7B8 (src/m2c/0046/resource_key_lookup_0046.c), `virtual_68` 0x0046F81C (src/auto/auto_0046.c), `virtual_6C` 0x0046F83C, `virtual_70` 0x0046F864, `virtual_74` 0x0046F88C (src/auto/auto_0046.c), `virtual_78` 0x0046F8AC (src/auto/auto_0046.c)
- **boss::Rock**: `construct` 0x0048C674, `destruct` 0x0048D2BC, `delete` 0x0048D308, `getMatrix` 0x0048DF28, `onKill` 0x0048E74C (src/auto/auto_0048_wrapper.c), `onHit` 0x0048E67C, `interact` 0x0048E404, `doUpdate` 0x0048E168, `doPreDraw` 0x0048DFEC
- **boss::ShildSp**: `construct` 0x0047E678, `destruct` 0x0047FFD8, `delete` 0x00480020, `onKill` 0x0048006C, `getWorldMatrix` 0x00480388, `doUpdate` 0x00480098, `doPreDraw` 0x0048027C, `getStateName` 0x0047FFB4
- **boss::Specter**: `construct` 0x00475DF8, `destruct` 0x00477E7C, `delete` 0x00478124 (src/cpp/0047/boss_Specter_destruct.cpp), `query` 0x004789D4, `getMatrix` 0x00477CE4, `onKill` 0x004783D0, `onHit` 0x00478D7C, `interact` 0x00478B94, `doUpdate` 0x004784CC, `doPreDraw` 0x00478A28, `getStateName` 0x00477E54, `virtual_40` 0x00478438, `virtual_44` 0x00478754, `virtual_48` 0x0047886C, `virtual_4C` 0x00478984 (src/auto/auto_0047.c), `virtual_50` 0x004789A4, `virtual_54` 0x00478BAC (src/m2c/0047/resource_key_lookup_0047.c), `virtual_58` 0x00478C10 (src/auto/auto_0047.c), `virtual_5C` 0x00478C30, `virtual_60` 0x00478C58, `virtual_64` 0x00478C80 (src/auto/auto_0047.c), `virtual_68` 0x00478CA0 (src/auto/auto_0047.c), `virtual_6C` 0x00478CC0, `virtual_70` 0x00478CF4, `virtual_74` 0x00478D58
- **boss::StartDemo**: `construct` 0x00458FA0, `destruct` 0x0045F500, `delete` 0x0045F5BC (src/cpp/0045/boss_StartDemo_destruct.cpp), `onKill` 0x0045F67C, `doUpdate` 0x0045F73C, `doPreDraw` 0x0045FE2C, `getStateName` 0x0045F3C4
- **boss::StartDemoSP1**: `construct` 0x00476530, `destruct` 0x0047C60C, `delete` 0x0047C6E8 (src/cpp/0047/boss_StartDemoSP1_destruct.cpp), `onKill` 0x0047C7C8, `doUpdate` 0x0047C864, `doPreDraw` 0x0047CC90, `getStateName` 0x0047C5E8
- **boss::StartDemoSP2**: `construct` 0x00476640, `destruct` 0x0047CE58, `delete` 0x0047CF18 (src/cpp/0047/boss_StartDemoSP2_destruct.cpp), `onKill` 0x0047CDF0, `onHit` 0x0047D890, `getWorldMatrix` 0x0047D810, `doUpdate` 0x0047CFDC, `doPreDraw` 0x0047D5F0, `getStateName` 0x0047CDCC
- **boss::StreamManagerGA2**: `destruct` 0x0045A2F8, `delete` 0x0045A334, `doUpdate` 0x0045A374, `doPreDraw` 0x0045A468, `getStateName` 0x0045A2D4
- **boss::ThrowObject_006A4900**: `construct` 0x00469ACC, `destruct` 0x0046B0DC, `delete` 0x0046B124, `onKill` 0x0046B170 (src/auto/auto_0046_wrapper.c), `interact` 0x0046B504, `doUpdate` 0x0046B254, `doPreDraw` 0x0046B184, `getStateName` 0x0046B014
- **boss::ThrowObject_006A5110**: `construct` 0x0047DB24, `destruct` 0x0047EE9C, `delete` 0x0047EEF4, `onKill` 0x0047EE88 (src/auto/auto_0047_wrapper.c), `onTouch` 0x0047ED94, `doUpdate` 0x0047EF50, `doPreDraw` 0x0047EF78, `getStateName` 0x0047EE64
- **boss::TomoukiTestRobo**: `construct` 0x00481B38, `destruct` 0x00482C24 (src/m2c/0048/boss_TomoukiTestRobo_delete.c), `delete` 0x00482E2C, `getMatrix` 0x00482AA0, `onHit` 0x0048421C, `interact` 0x004840C8, `doUpdate` 0x004831E4, `doPreDraw` 0x00483E58, `getStateName` 0x00482A78, `virtual_40` 0x0048303C, `virtual_44` 0x004830A0, `virtual_48` 0x004830D0, `virtual_4C` 0x0048317C, `virtual_50` 0x004831B0
- **boss::UFO**: `destruct` 0x00487AF4, `delete` 0x00487B18, `getWorldMatrix` 0x00487D20
- **boss::Util::MotionCamera**: `construct` 0x00107D28 (src/vu0/0010/func_00107C28.cpp), `destruct` 0x0044D174 (src/auto/auto_0044.c), `delete` 0x0044D184, `update` 0x00107E30
- **boss::Wall**: `destruct` 0x0048F940, `delete` 0x0048F964, `onTouch` 0x0048FA04, `doUpdate` 0x0048F998, `doPreDraw` 0x0048F9EC, `getStateName` 0x0048F91C
- **boss::Weak**: `construct` 0x0045439C, `destruct` 0x00456894, `delete` 0x004568E8, `onHit` 0x00456D00, `getWorldMatrix` 0x00456B2C, `doUpdate` 0x00456940, `doPreDraw` 0x00456A88, `getStateName` 0x0045686C
- **boss::WeakPointGoli2**: `construct` 0x0045AD78, `destruct` 0x00460444, `delete` 0x004604B0, `getMatrix` 0x0046024C, `onHit` 0x00460620, `getWorldMatrix` 0x00460730, `doUpdate` 0x00460520, `doPreDraw` 0x00460564, `getStateName` 0x00460420
- **boss::White**: `construct` 0x0048C3BC, `destruct` 0x0048D618 (src/m2c/0048/boss_White_delete.c), `delete` 0x0048D674, `query` 0x0048D934, `onKill` 0x0048D6D4, `onHit` 0x0048D864, `getWorldMatrix` 0x0048D478, `doUpdate` 0x0048D808, `doPreDraw` 0x0048D714, `getStateName` 0x0048D454, `virtual_40` 0x0048D988 (src/m2c/0048/resource_key_lookup_0048.c), `virtual_44` 0x0048D9EC (src/auto/auto_0048.c), `virtual_48` 0x0048DA0C, `virtual_4C` 0x0048DA34, `virtual_50` 0x0048DA5C (src/auto/auto_0048.c), `virtual_54` 0x0048DA7C (src/auto/auto_0048.c), `virtual_58` 0x0048DA9C (src/auto/auto_0048.c), `virtual_5C` 0x0048DABC, `virtual_60` 0x0048DB24
- **boss::Yellow**: `construct` 0x0048EBD0, `destruct` 0x004905C0 (src/m2c/0049/boss_Yellow_delete.c), `delete` 0x0049083C, `query` 0x00490ABC, `getMatrix` 0x00490F54, `onHit` 0x00490CD0, `interact` 0x00490F3C, `getWorldMatrix` 0x0049107C, `doUpdate` 0x00491680, `doPreDraw` 0x00491AC4, `getStateName` 0x00491BA4, `virtual_40` 0x00490B10 (src/m2c/0049/resource_key_lookup_0049.c), `virtual_44` 0x00490B74 (src/auto/auto_0049.c), `virtual_48` 0x00490B94, `virtual_4C` 0x00490BBC, `virtual_50` 0x00490BE4 (src/auto/auto_0049.c), `virtual_54` 0x00490C04 (src/auto/auto_0049.c), `virtual_58` 0x00490C24 (src/auto/auto_0049.c), `virtual_5C` 0x00490C44, `virtual_60` 0x00490CAC, `virtual_64` 0x0049129C, `virtual_68` 0x00491304, `virtual_6C` 0x0049136C, `virtual_70` 0x004913B4, `virtual_74` 0x00491460, `virtual_78` 0x00491570
- **BreakableEntity**: `create` 0x00371E38, `construct` 0x005BEF2C, `destruct` 0x005C16E4, `delete` 0x005C18EC (src/cpp/005C/BreakableEntity_destruct.cpp), `query` 0x005C0424, `getMatrix` 0x005C0F90, `onTouch` 0x005C0534, `onHit` 0x005C05DC, `preDraw` 0x005C09F0, `draw` 0x005C1474, `update` 0x005C138C
- **BreathEntity**: `create` 0x00371EC8, `construct` 0x005C457C, `destruct` 0x005C5110, `delete` 0x005C51DC (src/cpp_fno_strict_aliasing/005C/BreathEntity_destruct.cpp), `query` 0x005C4A8C, `getMatrix` 0x005C5048, `onTouch` 0x005C4F38, `preDraw` 0x005C4AB0, `draw` 0x005C4EC0, `update` 0x005C4B50
- **BreathPathBehavior**: `destruct` 0x005EE35C, `delete` 0x005EE380, `onPreDraw` 0x005EECA8 (src/auto/auto_005E.c), `onUpdate` 0x005EEC78
- **BrokenState**: `destruct` 0x005E3564, `delete` 0x005E3588, `onPreDraw` 0x005E35BC (src/auto/auto_005E.c), `onUpdate` 0x005E35CC, `onFirstUpdate` 0x005E35C4 (src/auto/auto_005E.c)
- **BulletEntity_006A4030**: `create` 0x00111444, `construct` 0x00457E30, `destruct` 0x0045A1FC, `delete` 0x0045A20C, `onKill` 0x0045A22C, `preDraw` 0x00459188, `interact` 0x004593FC, `update` 0x00459BB8
- **BulletEntity_006AEAB8**: `create` 0x00238F04 (src/m2c/0023/object_factories_0023.c), `construct` 0x004F30BC, `destruct` 0x004F68E0, `delete` 0x004F691C, `query` 0x004F5A24, `onKill` 0x004F6838, `preDraw` 0x004F5B10, `interact` 0x004F5D8C, `update` 0x004F6558
- **BulletEntity_006B3CE0**: `construct_base` 0x0035724C, `construct` 0x00357424, `destruct` 0x005B329C, `delete` 0x005B32DC, `preDraw` 0x00357610, `update` 0x0035766C, `virtual_2C` 0x00585780 (src/auto/auto_0058.c), `virtual_30` 0x00591714, `virtual_34` 0x0059171C (src/auto/auto_0059.c), `virtual_38` 0x00585788 (src/auto/auto_0058.c), `virtual_3C` 0x00591724 (src/auto/auto_0059.c)
- **BulletEntity_006B4688**: `create` 0x00371F0C, `construct` 0x005C5EC8, `destruct` 0x005C63F4, `delete` 0x005C646C, `onTouch` 0x005C63EC (src/auto/auto_005C.c), `preDraw` 0x005C6284, `draw` 0x005C6340, `update` 0x005C60C4
- **BulletEntity_hro_laser**: `create` 0x0032734C (src/m2c/0032/object_factories_0032.c), `construct` 0x0058581C, `destruct` 0x00585960, `delete` 0x005859A0, `virtual_30` 0x005859E4, `virtual_34` 0x003273E0, `virtual_3C` 0x00327550
- **BulletEntity_mgc_wave**: `create` 0x00329E88, `destruct` 0x005918AC, `delete` 0x005918EC
- **BulletEntity_sling_bomb**: `create` 0x005A0A0C, `destruct` 0x005A0F38, `delete` 0x005A0F78, `virtual_30` 0x005A0FD0 (src/auto/auto_005A_wrapper.c), `virtual_34` 0x005A0FBC (src/auto/auto_005A_wrapper.c)
- **BusterEntity**: `construct` 0x005B11E8, `destruct` 0x005B148C, `delete` 0x005B14D4, `preDraw` 0x005B1520, `interact` 0x0034C5FC, `update` 0x005B16F0
- **ButtonEntity**: `create` 0x00371F70, `construct` 0x005C6920, `destruct` 0x005C83F8, `delete` 0x005C8554 (src/m2c/005C/ButtonEntity_destruct.c), `query` 0x005C74C0, `getMatrix` 0x005C72F8, `onTouch` 0x005C75B4, `onHit` 0x005C75C0, `preDraw` 0x005C7998, `draw` 0x005C82DC, `update` 0x005C80C4
- **CannonEntity**: `create` 0x00372210, `construct` 0x005C8F54, `destruct` 0x005CA1C8, `delete` 0x005CA2CC, `onTouch` 0x005CA128, `preDraw` 0x005C9C68, `draw` 0x005C9D50, `interact` 0x005C9D48 (src/auto/auto_005C.c), `update` 0x005C9A70
- **CarEntity**: `create` 0x00372988, `construct` 0x005CAF8C, `destruct` 0x005CCBFC, `delete` 0x005CCCD8 (src/m2c/005C/CarEntity_destruct.c), `query` 0x005CB99C, `getMatrix` 0x005CC05C (src/vu0/005C/joint_matrix_lookup.cpp), `onTouch` 0x005CBA04, `onHit` 0x005CBF54, `preDraw` 0x005CC248, `interact` 0x005CC9F0, `update` 0x005CCA4C
- **ChangeAreaEntity**: `construct` 0x005CDEBC, `destruct` 0x005CE48C, `delete` 0x005CE4D4, `query` 0x005CEC28, `onTouch` 0x005CE520, `preDraw` 0x005CE648, `update` 0x005CEAF0
- **ChipItemManagerEntity**: `construct` 0x004D2C50 (src/cpp/004D/chip_item_manager.cpp), `destruct` 0x004D35E8 (src/m2c/004D/ChipItemManagerEntity_delete.c), `delete` 0x004D36E0, `onTouch` 0x004D3AE8, `preDraw` 0x004D3820, `interact` 0x004D38E0, `update` 0x004D394C
- **ChopCameraEntity**: `create` 0x00372B40, `construct` 0x005CEC4C, `destruct` 0x005CF37C, `delete` 0x005CF4BC (src/cpp_fno_optimize_sibling_calls_fno_exceptions_fno_rtti/005C/ChopCameraEntity_destruct.cpp), `query` 0x005CF358, `onTouch` 0x005CF350 (src/auto/auto_005C.c), `preDraw` 0x005CF340, `draw` 0x005CF348 (src/auto/auto_005C.c), `update` 0x005CF1CC
- **CollidableEntity**: `create` 0x00372D34, `construct` 0x005CF714, `destruct` 0x005CFFF4, `delete` 0x005D00B0 (src/m2c/005C/CollidableEntity_destruct.c), `query` 0x005CFF48, `getMatrix` 0x005CFDEC, `preDraw` 0x005CFA34, `draw` 0x005CFE88, `update` 0x005CFBC0
- **ConteLauncherEntity**: `create` 0x00292280, `construct` 0x00525EE8, `destruct` 0x00526E30, `delete` 0x00526F14 (src/cpp/0052/ConteLauncherEntity_destruct.cpp), `query` 0x00526798, `getMatrix` 0x00526E28 (src/auto/auto_0052.c), `onTouch` 0x00526E20 (src/auto/auto_0052.c), `onHit` 0x00526D80, `preDraw` 0x005267BC, `interact` 0x00526BA0, `update` 0x00526BA8
- **ControllerEntity**: `create` 0x00372D88, `construct` 0x005D0174, `destruct` 0x005D0540, `delete` 0x005D05D0, `query` 0x005D04D8, `preDraw` 0x005D04A0, `update` 0x005D041C
- **ControlTowerEntity**: `construct` 0x005EA210, `destruct` 0x005EBB7C, `delete` 0x005EBBD4, `update` 0x005EBAF8
- **CosPathBehavior**: `destruct` 0x005EE14C, `delete` 0x005EE170, `onPreDraw` 0x005EE714 (src/auto/auto_005E.c), `onUpdate` 0x005EE650
- **CounterSwitchEntity**: `create` 0x00372DCC, `construct` 0x005D0664 (src/vu0/005D/tracked_model_actor.cpp), `destruct` 0x005D0F50, `delete` 0x005D0FEC, `query` 0x005D0A08, `onTouch` 0x005D0A2C, `onHit` 0x005D0A38, `preDraw` 0x005D0A90, `draw` 0x005D0BFC, `update` 0x005D0D50
- **DebugEntity**: `create` 0x00373EFC, `construct` 0x005D3770, `destruct` 0x005D4358, `delete` 0x005D43C0, `onTouch` 0x005D3E04, `onHit` 0x005D4000, `preDraw` 0x005D4010, `draw` 0x005D4324, `update` 0x005D4160
- **DemoLauncherEntity**: `create` 0x0020A47C, `construct` 0x004DAB4C (src/cpp/004D/named_settings_actor.cpp), `destruct` 0x004DBCD0, `delete` 0x004DBD54, `query` 0x004DBB5C, `onTouch` 0x004DBBCC, `preDraw` 0x004DBB80, `update` 0x004DBBB4
- **DraggableEntity**: `create` 0x00373F84, `construct` 0x005D47D0, `destruct` 0x005D5E1C, `delete` 0x005D5EBC, `query` 0x005D5488, `getMatrix` 0x005D552C, `onTouch` 0x005D54D0, `preDraw` 0x005D557C, `draw` 0x005D5D34, `interact` 0x005D5DD4, `update` 0x005D5B30
- **DraggingState**: `destruct` 0x005EEFB8, `delete` 0x005EEFDC, `onPreDraw` 0x005EF2A0, `onUpdate` 0x005EF0B8, `onFirstUpdate` 0x005EF078
- **DragPathBehavior**: `destruct` 0x005EE998, `delete` 0x005EE9F0, `onPreDraw` 0x005EEA64, `onUpdate` 0x005EEA4C
- **DropableEntity**: `construct` 0x005D6660, `destruct` 0x005D7060, `delete` 0x005D7108, `query` 0x005D7018, `getMatrix` 0x005D6B7C, `onTouch` 0x005D6BD0, `onHit` 0x005D6BDC, `preDraw` 0x005D6BEC, `draw` 0x005D6F30, `interact` 0x005D6D54, `update` 0x005D6D80
- **DropState**: `destruct` 0x005E31FC, `delete` 0x005E3220, `onPreDraw` 0x005E3254 (src/auto/auto_005E.c), `onUpdate` 0x005E326C (src/vu0_fforce_addr/005E/icicle_ground_break.cpp), `onFirstUpdate` 0x005E325C, `onDraw` 0x005E3430
- **DummyMonkeyEntity**: `create` 0x00310FEC (src/m2c/0031/object_factories_0031.c), `construct` 0x00567AF8, `destruct` 0x00567CA8, `delete` 0x00567CFC, `query` 0x00567E20, `getMatrix` 0x00567E68, `onHit` 0x00567ECC, `preDraw` 0x00567F80, `update` 0x0056805C
- **EffectPlacerEntity**: `create` 0x00167FD8, `construct_base` 0x00167CCC (src/cpp/0016/EffectPlacerEntity.cpp), `construct` 0x00167D4C (src/cpp/0016/EffectPlacerEntity.cpp), `destruct_base` 0x00167DCC, `destruct` 0x00167EB8 (src/cpp/0016/EffectPlacerEntity.cpp), `delete` 0x00167F44 (src/cpp/0016/EffectPlacerEntity.cpp)
- **EndState**: `destruct` 0x005EF2E8, `delete` 0x005EF30C
- **EnemyEntity**: `destruct` 0x004A7610, `delete` 0x004A7660, `query` 0x004A74BC, `getMatrix` 0x004A75B8, `onKill` 0x004A75DC, `onTouch` 0x004A7594, `onHit` 0x004A7570, `preDraw` 0x004A7504, `interact` 0x004A7528, `update` 0x004A754C, `doQuery` 0x004A747C (src/auto/auto_004A.c), `doPreDraw` 0x004A7484 (src/auto/auto_004A.c), `doInteract` 0x004A748C (src/auto/auto_004A.c), `doUpdate` 0x004A7494 (src/auto/auto_004A.c), `doOnHit` 0x004A749C (src/auto/auto_004A.c), `doOnTouch` 0x004A74A4 (src/auto/auto_004A.c), `doGetMatrix` 0x004A74AC (src/auto/auto_004A.c), `doOnKill` 0x004A74B4 (src/auto/auto_004A.c)
- **EnemyEntity_base**: `destruct` 0x004A8EB4, `delete` 0x004A8F1C, `doQuery` 0x004A8CCC, `doPreDraw` 0x004A8CE4 (src/m2c/004A/actor_updates.c), `doInteract` 0x004A8DA8, `doUpdate` 0x004A8DD4, `doOnHit` 0x004A8E00 (src/m2c/member_dispatch/member_dispatch.c), `doOnTouch` 0x004A8E3C, `doGetMatrix` 0x004A8E80 (src/m2c/member_dispatch/member_dispatch.c)
- **EnemyEntity_default**: `construct` 0x004A7748, `destruct` 0x004B2934, `delete` 0x004B2A3C (src/cpp/004B/EnemyEntity_default_destruct.cpp), `doQuery` 0x004B2508, `doPreDraw` 0x004B2570, `doInteract` 0x004B2698, `doUpdate` 0x004B26D4, `doOnHit` 0x004B286C, `doOnTouch` 0x004B2888, `doGetMatrix` 0x004B28AC, `doOnKill` 0x004B291C
- **EnemyEntity_manager**: `destruct` 0x004A8FF8, `delete` 0x004A9038, `query` 0x004A8F88, `preDraw` 0x004A8FA0, `interact` 0x004A8FC8, `update` 0x004A8FE0
- **EnemyEntity_test**: `destruct` 0x004A90DC, `delete` 0x004A911C, `query` 0x004A907C (src/auto/auto_004A.c), `preDraw` 0x004A9084, `interact` 0x004A90AC, `update` 0x004A90C4
- **EnemyEntity_zak_ape_ufo**: `destruct` 0x004A8C40, `delete` 0x004A8C84, `query` 0x004A8A64, `getMatrix` 0x004A8C0C (src/m2c/member_dispatch/member_dispatch.c), `onTouch` 0x004A8BC8, `onHit` 0x004A8B8C (src/m2c/member_dispatch/member_dispatch.c), `preDraw` 0x004A8A7C (src/m2c/004A/actor_updates.c), `interact` 0x004A8B34, `update` 0x004A8B60
- **EnemyEntity_zak_btk_nrm**: `construct` 0x004A8388, `destruct` 0x004B4644, `delete` 0x004B46AC, `doQuery` 0x004B4424, `doPreDraw` 0x004B4468 (src/m2c/004A/actor_updates.c), `doInteract` 0x004B4520, `doUpdate` 0x004B4558, `doOnHit` 0x004B4590 (src/m2c/member_dispatch/member_dispatch.c), `doOnTouch` 0x004B45CC, `doGetMatrix` 0x004B4610 (src/m2c/member_dispatch/member_dispatch.c)
- **EnemyEntity_zak_dro_yel**: `construct` 0x004A8524, `destruct` 0x004B4920, `delete` 0x004B4988, `doQuery` 0x004B4718, `doPreDraw` 0x004B475C (src/m2c/004A/actor_updates.c), `doInteract` 0x004B4814, `doUpdate` 0x004B4840, `doOnHit` 0x004B486C (src/m2c/member_dispatch/member_dispatch.c), `doOnTouch` 0x004B48A8, `doGetMatrix` 0x004B48EC (src/m2c/member_dispatch/member_dispatch.c)
- **EnemyEntity_zak_gen_nrm**: `construct` 0x004A7BEC, `destruct` 0x004B312C, `delete` 0x004B3170, `query` 0x004B2F94, `onTouch` 0x004B30E8, `onHit` 0x004B30AC (src/m2c/member_dispatch/member_dispatch.c), `preDraw` 0x004B2FDC, `interact` 0x004B3054, `update` 0x004B3080
- **EnemyEntity_zak_gen_sky**: `construct` 0x004A7D48, `destruct` 0x004B3898, `delete` 0x004B3900, `query` 0x004B3700, `onTouch` 0x004B3854, `onHit` 0x004B3818 (src/m2c/member_dispatch/member_dispatch.c), `preDraw` 0x004B3748, `interact` 0x004B37C0, `update` 0x004B37EC
- **EnemyEntity_zak_kiz_cam**: `construct` 0x004A86C0, `destruct` 0x004B4C08, `delete` 0x004B4C4C, `query` 0x004B49F4, `getMatrix` 0x004B4BD4 (src/m2c/member_dispatch/member_dispatch.c), `onTouch` 0x004B4B90, `onHit` 0x004B4B54 (src/m2c/member_dispatch/member_dispatch.c), `preDraw` 0x004B4A38 (src/m2c/004A/actor_updates.c), `interact` 0x004B4AFC, `update` 0x004B4B28
- **EnemyEntity_zak_pow_nrm**: `construct` 0x004A8030, `destruct` 0x004B3FA8, `delete` 0x004B4010, `doQuery` 0x004B3D28, `doPreDraw` 0x004B3D88 (src/m2c/004A/actor_updates.c), `doInteract` 0x004B3E40, `doUpdate` 0x004B3E6C (src/m2c/004A/actor_updates.c), `doOnHit` 0x004B3EF4 (src/m2c/member_dispatch/member_dispatch.c), `doOnTouch` 0x004B3F30, `doGetMatrix` 0x004B3F74
- **EnemyEntity_zak_shi_nrm**: `construct` 0x004A81DC, `destruct` 0x004B4350, `delete` 0x004B43B8, `doQuery` 0x004B4144, `doPreDraw` 0x004B418C (src/m2c/004A/actor_updates.c), `doInteract` 0x004B4244, `doUpdate` 0x004B4270, `doOnHit` 0x004B429C (src/m2c/member_dispatch/member_dispatch.c), `doOnTouch` 0x004B42D8, `doGetMatrix` 0x004B431C (src/m2c/member_dispatch/member_dispatch.c)
- **EnemyEntity_zak_srb_nrm**: `destruct` 0x004A89D8, `delete` 0x004A8A1C, `query` 0x004A8818, `getMatrix` 0x004A89A4 (src/m2c/member_dispatch/member_dispatch.c), `onTouch` 0x004A8960, `onHit` 0x004A8924 (src/m2c/member_dispatch/member_dispatch.c), `preDraw` 0x004A8830 (src/m2c/004A/actor_updates.c), `interact` 0x004A88CC, `update` 0x004A88F8
- **EnemyEntity_zak_zou_nrm**: `construct` 0x004A7EA4, `destruct` 0x004B3C3C, `delete` 0x004B3C88, `query` 0x004B39DC, `getMatrix` 0x004B3C08, `onTouch` 0x004B3BC4, `onHit` 0x004B3B88 (src/m2c/member_dispatch/member_dispatch.c), `preDraw` 0x004B3A60 (src/m2c/004A/actor_updates.c), `interact` 0x004B3B30, `update` 0x004B3B5C
- **EnemyJumpMoveEntity**: `construct_base` 0x0010B430, `construct` 0x0010B608 (src/cpp/0010/EnemyJumpMoveEntity_construct_base.cpp), `destruct` 0x0044D0C0, `delete` 0x0044D100, `update` 0x0010B7E0
- **Entity**: `construct_base` 0x0020AE70 (src/cpp/0020/Entity.cpp), `construct` 0x0020AEEC, `destruct` 0x00441FE8 (src/auto/auto_0044.c), `delete` 0x00441FF8, `query` 0x00442018 (src/auto/auto_0044.c), `getMatrix` 0x00442020 (src/auto/auto_0044.c), `onKill` 0x00442028 (src/auto/auto_0044.c), `onTouch` 0x00442030 (src/auto/auto_0044.c), `onHit` 0x00442038 (src/auto/auto_0044.c), `preDraw` 0x00442040 (src/auto/auto_0044.c), `draw` 0x00442048 (src/auto/auto_0044.c), `interact` 0x00442050 (src/auto/auto_0044.c), `update` 0x00442058 (src/auto/auto_0044.c)
- **EntityState**: `construct_base` 0x00378100, `construct` 0x00378148 (src/cpp/0037/EntityState_construct_base.cpp), `destruct` 0x003781A0 (src/auto/auto_0037.c), `delete` 0x003781B0, `onPreDraw` 0x00378220 (src/auto/auto_0037.c), `onFirstPreDraw` 0x00378218 (src/auto/auto_0037.c), `onUpdate` 0x00378230 (src/auto/auto_0037.c), `onFirstUpdate` 0x00378228 (src/auto/auto_0037.c), `onDraw` 0x00378238 (src/auto/auto_0037.c), `virtual_1C` 0x00378248 (src/auto/auto_0037.c), `onInteract` 0x00378240 (src/auto/auto_0037.c), `onTouch` 0x00378250 (src/auto/auto_0037.c), `virtual_28` 0x004DAE30
- **EntityState_006B6398**: `destruct` 0x005FBAF8, `delete` 0x005FBB1C, `onUpdate` 0x005FCC90
- **EntityState_006B63D0**: `destruct` 0x005FCB6C, `delete` 0x005FCBC4, `onPreDraw` 0x005FCA60, `onUpdate` 0x005FCA78, `onTouch` 0x005FCAC8, `virtual_28` 0x005FCB40
- **EnvSeHolderEntity**: `create` 0x00375AC0, `construct` 0x005D88B8, `destruct` 0x005D8AF0, `delete` 0x005D8B38, `query` 0x005D8AA8, `preDraw` 0x005D8928, `update` 0x005D8974
- **ExploadeEntity**: `create` 0x00239324 (src/m2c/0023/object_factories_0023.c), `construct` 0x004F58DC, `destruct` 0x004FBD8C (src/auto/auto_004F.c), `delete` 0x004FBD9C, `onKill` 0x004FB90C (src/auto/auto_004F.c), `preDraw` 0x004FB914, `draw` 0x004FBCEC, `interact` 0x004FB990, `update` 0x004FB920
- **FireingState**: `destruct` 0x005CA3D8, `delete` 0x005CA3FC, `onUpdate` 0x005CA430
- **FogHandlerEntity**: `create` 0x003767B4, `construct` 0x005D9BD4, `destruct` 0x005DA108, `delete` 0x005DA154, `query` 0x005DA568, `preDraw` 0x005DA1DC, `update` 0x005DA1F4
- **FogSelectorEntity**: `create` 0x003767F8, `destruct` 0x005D9FCC, `delete` 0x005DA02C, `update` 0x005D9D2C
- **ForceEntity**: `create` 0x003768E0, `construct` 0x005DAA88, `destruct` 0x005DB970 (src/cpp_fno_optimize_sibling_calls_fno_exceptions/005D/ForceEntity.cpp), `delete` 0x005DBAB0 (src/cpp_fno_optimize_sibling_calls_fno_exceptions/005D/ForceEntity.cpp), `onTouch` 0x005DAE3C, `preDraw` 0x005DAF44, `draw` 0x005DB80C (src/cpp/005D/force_entity_path_draw.cpp), `interact` 0x005DB04C (src/vu0_fforce_addr/005D/nearest_path_push.cpp), `update` 0x005DAF1C
- **GalleryItemEntity**: `create` 0x00377248, `construct_base` 0x00376A98, `construct` 0x00376E70, `destruct` 0x005DC708, `delete` 0x005DC748, `query` 0x005DC6E4, `getMatrix` 0x005DC6BC, `preDraw` 0x00376950, `update` 0x00376924
- **GDownChop**: `destruct` 0x005E04E4, `delete` 0x005E0508, `onUpdate` 0x005E06E8
- **GeneratorEntity**: `create` 0x00377364, `construct` 0x005DC7BC, `destruct` 0x005DCB00, `delete` 0x005DCB40, `onTouch` 0x005DC914 (src/auto/auto_005D.c), `preDraw` 0x005DC91C, `update` 0x005DC9E4
- **genieEntity**: `create` 0x00329F20, `construct_base` 0x0032A0DC, `construct` 0x0032A28C, `destruct` 0x00591A04, `delete` 0x00591A60, `query` 0x00591AC0, `getMatrix` 0x0032AC30, `onHit` 0x0032CB3C, `preDraw` 0x0032AC80, `interact` 0x0032AF80, `update` 0x0032B110
- **GIdle**: `destruct` 0x005E0F14, `delete` 0x005E0F38, `onUpdate` 0x005E1108
- **GrenadeEntity**: `create` 0x0023901C (src/m2c/0023/object_factories_0023.c), `construct` 0x004F3C94, `destruct` 0x004F81DC, `delete` 0x004F8218, `query` 0x004F7668, `getMatrix` 0x004F7FA0, `onKill` 0x004F8144, `onHit` 0x004F8050, `preDraw` 0x004F7758, `interact` 0x004F7910, `update` 0x004F7AE8
- **GuideEntity**: `create` 0x00377850, `construct` 0x005DCE18, `destruct` 0x005DD130, `delete` 0x005DD188, `preDraw` 0x005DCF30, `update` 0x005DD118
- **GUpLaser**: `destruct` 0x005E1728, `delete` 0x005E174C, `onUpdate` 0x005E2524, `onFirstUpdate` 0x005E2428 (src/vu0/005E/HandDownState_onFirstUpdate.c)
- **HandDownState**: `destruct` 0x005E16D0, `delete` 0x005E16F4, `onUpdate` 0x005E2098 (src/vu0/005E/specter_hand_chop.cpp), `onFirstUpdate` 0x005E1F6C
- **HandUpState**: `destruct` 0x005E2668, `delete` 0x005E268C, `onUpdate` 0x005E2834, `onFirstUpdate` 0x005E26C0 (src/vu0/005E/HandDownState_onFirstUpdate.c)
- **HangerEntity**: `create` 0x0037796C, `construct` 0x005DD1E4, `destruct` 0x005DE6E8, `delete` 0x005DE7B8 (src/m2c/005D/HangerEntity_destruct.c), `query` 0x005DD628, `getMatrix` 0x005DE210, `onTouch` 0x005DE0D4, `preDraw` 0x005DD8C4, `draw` 0x005DE014, `interact` 0x005DE00C, `update` 0x005DD820
- **HeroSwitchEntity**: `create` 0x00377AB0, `construct` 0x005DEBC4 (src/vu0_fforce_addr/005D/wheel_switch_actor.cpp), `destruct` 0x005DFB00, `delete` 0x005DFB98, `query` 0x005DFAB8, `onTouch` 0x005DF970, `onHit` 0x005DF9C8, `preDraw` 0x005DF214, `update` 0x005DF4E8 (src/vu0_fforce_addr/005D/wheel_switch_actor.cpp)
- **HugeSpecterEntity**: `create` 0x00377C74, `construct` 0x005DFD70, `destruct` 0x005E0D64, `delete` 0x005E0E0C, `query` 0x005E0CBC, `onTouch` 0x005E0CE0, `preDraw` 0x005E08DC, `update` 0x005E091C
- **IcicleEntity**: `create` 0x00377DEC, `construct` 0x005E28BC, `destruct` 0x005E30B4, `delete` 0x005E3154, `query` 0x005E306C, `onTouch` 0x005E305C (src/auto/auto_005E.c), `onHit` 0x005E2F9C, `preDraw` 0x005E2EA8, `draw` 0x005E3010, `interact` 0x005E3008 (src/auto/auto_005E.c), `update` 0x005E2DD4
- **IdlePathBehavior**: `create` 0x005EED70, `destruct` 0x005EEF60, `delete` 0x005EEF84, `onPreDraw` 0x005EF070 (src/auto/auto_005E.c), `onUpdate` 0x005EF068 (src/auto/auto_005E.c)
- **IdleState_006B5308**: `destruct` 0x005E048C, `delete` 0x005E04B0, `onUpdate` 0x005E053C
- **IdleState_006B5AC0**: `destruct` 0x005EE254, `delete` 0x005EE278, `onPreDraw` 0x005EE990 (src/auto/auto_005E.c), `onUpdate` 0x005EE8D0, `onFirstUpdate` 0x005EE8C0
- **InfraredRaysEntity**: `create` 0x0037802C, `construct` 0x005E372C, `destruct` 0x005E4040, `delete` 0x005E40D8, `query` 0x005E3FF8, `onTouch` 0x005E3BA0, `preDraw` 0x005E389C (src/vu0/005E/span_laser_shape.cpp), `update` 0x005E3ADC
- **KeepWatchOnEntity**: `create` 0x00378070, `destruct` 0x005E44B4, `delete` 0x005E44D0, `query` 0x005E45A0, `preDraw` 0x005E452C, `update` 0x005E4538
- **LaserState**: `construct` 0x005E1078, `destruct` 0x005E1F04, `delete` 0x005E1F30, `onUpdate` 0x005E1780
- **LightHandlerEntity**: `create` 0x0037B6A0, `construct` 0x005E5474, `destruct` 0x005E58D8, `delete` 0x005E5918, `query` 0x005E58B4, `preDraw` 0x005E55F8 (src/vu0/005E/light_blend_update.cpp), `update` 0x005E5878
- **LimitCameraEntity**: `create` 0x0037B724, `construct` 0x005E595C, `destruct` 0x005E6130, `delete` 0x005E6184, `query` 0x005E5D54, `onTouch` 0x005E5B38, `preDraw` 0x005E5B68, `update` 0x005E5D78 (src/vu0/005E/demo_camera_step.cpp)
- **Liq**: `create` 0x0037190C, `construct` 0x005BB918, `destruct` 0x005BBC70, `delete` 0x005BBCB8, `preDraw` 0x005BBAFC, `update` 0x005BBAEC
- **LoopTrip**: `destruct` 0x005EE1A4, `delete` 0x005EE1C8, `onPreDraw` 0x005EE814, `onUpdate` 0x005EE71C
- **MagnetCameraEntity**: `create` 0x0037C5E8, `construct` 0x005E6B48, `destruct` 0x005E7374, `delete` 0x005E73E4, `onTouch` 0x005E7340, `preDraw` 0x005E7018, `draw` 0x005E7144, `interact` 0x005E713C (src/auto/auto_005E.c), `update` 0x005E6E94
- **MatTriggerEntity**: `construct` 0x005E8AA0, `destruct` 0x005E9880, `delete` 0x005E994C, `query` 0x005E8EEC, `getMatrix` 0x005E97D0, `onTouch` 0x005E8F34, `preDraw` 0x005E8FF0, `draw` 0x005E9418, `update` 0x005E950C
- **MGSBikkuriManEntity**: `create` 0x002BDEBC, `construct` 0x00543A98, `destruct` 0x00543CB8, `delete` 0x00543CD0, `draw` 0x00543CF8, `update` 0x00543E0C
- **MGSBombEntity**: `create` 0x002BFD48, `construct` 0x00544CBC, `destruct` 0x00544E48, `delete` 0x00544ECC, `onHit` 0x005452B8, `preDraw` 0x00544FAC, `interact` 0x00545008, `update` 0x00545218
- **MGSBossProcEntity**: `create` 0x002C0B80, `destruct` 0x005452E8, `delete` 0x00545358, `preDraw` 0x005453D0 (src/auto/auto_0054.c), `interact` 0x005453D8, `update` 0x005454F0
- **MGSDogTagEntity**: `create` 0x002C39A4 (src/m2c/002C/object_factories_002c.c), `construct` 0x005456BC, `destruct` 0x00545AC0, `delete` 0x00545B3C, `preDraw` 0x00545BC0, `interact` 0x00545D0C, `update` 0x00545E30
- **MGSGenBombEntity**: `create` 0x002C3FA4 (src/m2c/002C/object_factories_002c.c), `construct` 0x00545FBC, `destruct` 0x00546068 (src/auto/auto_0054.c), `delete` 0x00546078, `preDraw` 0x00546098 (src/auto/auto_0054.c), `interact` 0x005460A0 (src/auto/auto_0054.c), `update` 0x005460A8
- **MGSGeneratorEntity**: `create` 0x002BE0C0, `construct` 0x0054434C, `destruct` 0x005444E4, `delete` 0x00544574 (src/cpp/0054/MGSGeneratorEntity_destruct.cpp), `onTouch` 0x00544608, `preDraw` 0x00544644, `update` 0x00544660
- **MGSGrenadeEntity**: `create` 0x002C4048 (src/m2c/002C/object_factories_002c.c), `construct` 0x005462F8, `destruct` 0x005464A0, `delete` 0x0054651C, `onHit` 0x00546E8C (src/auto/auto_0054.c), `preDraw` 0x005465A0, `interact` 0x0054673C, `update` 0x00546CAC
- **MGSHostageEntity**: `construct` 0x00546E94, `destruct` 0x00547254, `delete` 0x005472B8, `onHit` 0x00547320 (src/auto/auto_0054.c), `preDraw` 0x00547328, `interact` 0x005473B8, `update` 0x00547578
- **MGSItemanEntity**: `create` 0x002C4810, `destruct` 0x00547890, `delete` 0x00547954, `preDraw` 0x00547B68, `interact` 0x00547CD0 (src/auto/auto_0054.c), `update` 0x00547CD8
- **MGSMetalEntity**: `create` 0x002C9E3C, `construct` 0x00548724, `destruct` 0x00548E74, `delete` 0x00548F34, `getMatrix` 0x00548FFC, `onHit` 0x00549734, `preDraw` 0x00549074, `draw` 0x00549198 (src/auto/auto_0054.c), `interact` 0x005491A0, `update` 0x0054959C
- **MGSMineEntity**: `create` 0x002CA4A0, `destruct` 0x0054A7BC, `delete` 0x0054A838, `onHit` 0x0054AC28, `preDraw` 0x0054A8BC, `interact` 0x0054A930, `update` 0x0054ABF8
- **MGSMMissileEntity**: `create` 0x002C9F7C (src/m2c/002C/object_factories_002c.c), `construct` 0x00549958, `destruct` 0x00549C0C, `delete` 0x00549CD8 (src/m2c/0054/MGSMMissileEntity_destruct.c), `onHit` 0x0054A7B4, `preDraw` 0x00549DAC, `draw` 0x0054A05C (src/auto/auto_0054.c), `interact` 0x0054A064, `update` 0x0054A2BC
- **MGSMonicaEntity**: `create` 0x002CA608, `destruct` 0x0054B1E0, `delete` 0x0054B2C0, `onHit` 0x0054B3A8, `preDraw` 0x0054B54C, `interact` 0x0054B5C8, `update` 0x0054B620
- **MGSPlayerEntity**: `create` 0x002EA4D8, `construct` 0x0054F7E4, `destruct` 0x005508DC, `delete` 0x0055098C, `query` 0x00550A40, `getMatrix` 0x00550A88, `onHit` 0x00550CB8, `preDraw` 0x00550D90, `draw` 0x00550FD4, `interact` 0x00551238, `update` 0x005516D0
- **MGSRadarEntity**: `create` 0x002CC9CC, `construct` 0x0054C6B0, `destruct` 0x0054CA2C (src/auto/auto_0054.c), `delete` 0x0054CA3C, `preDraw` 0x0054CA5C (src/auto/auto_0054.c), `interact` 0x0054CA64, `update` 0x0054D91C
- **MGSSnakeEntity**: `create` 0x002D2E58, `construct` 0x0054ED90, `destruct` 0x0054EEC8, `delete` 0x0054EF24, `getMatrix` 0x0054EF84 (src/vu0/0054/MGSMetalEntity_getMatrix.cpp), `onHit` 0x0054EFFC, `preDraw` 0x0054F204, `interact` 0x0054F224, `update` 0x0054F2EC
- **MissileEntity**: `create` 0x00238F88 (src/m2c/0023/object_factories_0023.c), `construct` 0x004F36A4, `destruct` 0x004F75CC, `delete` 0x004F7618, `query` 0x004F695C, `getMatrix` 0x004F6E78, `onKill` 0x004F74F8, `onHit` 0x004F6F28, `preDraw` 0x004F6A3C, `interact` 0x004F6BD0, `update` 0x004F7000
- **MonkeyEntity**: `construct` 0x005714B0, `destruct` 0x00571D0C, `delete` 0x00571D8C, `query` 0x005717FC, `getMatrix` 0x005719AC, `onHit` 0x00571AA4, `preDraw` 0x00571834, `interact` 0x005718CC, `update` 0x00571904
- **MovingDirState**: `destruct` 0x005E0EBC, `delete` 0x005E0EE0, `onUpdate` 0x005E0FDC, `onFirstUpdate` 0x005E0F6C
- **NinjaChildEntity**: `create` 0x0032DD38, `construct` 0x00593268, `destruct` 0x0059349C, `delete` 0x005934E4, `onHit` 0x0032F3E0, `preDraw` 0x0032E4A0, `update` 0x0032E764
- **ObjspawnEntity**: `create` 0x0037F8B0, `construct` 0x005ED9DC, `destruct` 0x005EDD9C, `delete` 0x005EDDF8, `preDraw` 0x005EDD6C, `draw` 0x005EDD84, `update` 0x005EDD54
- **ParalyzerEntity**: `create` 0x0023920C (src/m2c/0023/object_factories_0023.c), `construct` 0x004F506C, `destruct` 0x004FA940, `delete` 0x004FA97C, `query` 0x004FA170, `onKill` 0x004FA85C, `preDraw` 0x004FA690, `interact` 0x004FA4C8, `update` 0x004FA270
- **PersonalPhoneEntity**: `create` 0x003813EC, `construct` 0x005EF340, `destruct` 0x005EFFEC, `delete` 0x005F0054 (src/m2c/deleting_destructors/PersonalPhoneEntity_destruct.c), `getMatrix` 0x005EFE48, `onHit` 0x005EFA74, `preDraw` 0x005EFC8C, `update` 0x005EFD8C
- **PieceEntity**: `create` 0x002215E0, `construct` 0x004E7D4C, `destruct` 0x004E8C94 (src/m2c/004E/PieceEntity_delete.c), `delete` 0x004E8D24, `preDraw` 0x004E8DB8, `update` 0x004E8E24
- **PlatformEntity**: `create` 0x00381598, `construct` 0x005F1A40, `destruct` 0x005F6588, `delete` 0x005F6760 (src/cpp/005F/PlatformEntity_destruct.cpp), `query` 0x005F28B8, `getMatrix` 0x005F4DE8, `onTouch` 0x005F29C8, `preDraw` 0x005F5920, `draw` 0x005F52E0, `update` 0x005F5CC4
- **PlayerEntity**: `create` 0x0034A70C, `construct` 0x005B0258, `destruct` 0x005B05CC, `delete` 0x005B0694, `query` 0x0034A014, `getMatrix` 0x0034A21C, `onHit` 0x0034A1B8, `preDraw` 0x00349F9C, `interact` 0x00349FE4, `update` 0x00349FFC
- **PrepareState**: `destruct` 0x005E2B5C, `delete` 0x005E2B80, `onPreDraw` 0x005E2BE4 (src/auto/auto_005E.c), `onUpdate` 0x005E2BEC, `onDraw` 0x005E2CEC
- **RAfterCamEntity**: `create` 0x00382904, `construct` 0x0060F51C, `destruct` 0x0060F8E4, `delete` 0x0060F970, `query` 0x0060F894, `onTouch` 0x0060F69C, `preDraw` 0x0060F7BC, `update` 0x0060F6CC
- **RangeCameraEntity**: `create` 0x00381D98, `construct` 0x005F7808 (src/vu0/005F/paired_link_init.cpp), `destruct` 0x005F90EC, `delete` 0x005F91E8, `query` 0x005F8FD8, `onTouch` 0x005F8A38, `preDraw` 0x005F87C0, `draw` 0x005F8BC8 (src/cpp/005F/debug_part_shapes.cpp), `interact` 0x005F8AC8, `update` 0x005F8B64
- **RangeSwitchEntity**: `create` 0x00381F8C, `construct` 0x005FA378, `destruct` 0x00603274, `delete` 0x006033C4 (src/m2c/0060/RangeSwitchEntity_destruct.c), `query` 0x005FC000, `getMatrix` 0x00602DC8 (src/vu0/0060/snap_matrix_lookup.cpp), `onTouch` 0x005FEFE8, `preDraw` 0x0060190C, `draw` 0x00602740, `interact` 0x00603228, `update` 0x0060228C
- **RCCarEntity**: `construct` 0x0059FE80, `destruct` 0x0059FA88, `delete` 0x0059FAD0, `query` 0x00338C68, `onHit` 0x00338C38, `preDraw` 0x003380D0, `interact` 0x00338224, `update` 0x00338350
- **ReturnBulletEntity**: `create` 0x00239290 (src/m2c/0023/object_factories_0023.c), `construct` 0x004F5444, `destruct` 0x004FB7A0, `delete` 0x004FB7EC, `query` 0x004FA9BC, `getMatrix` 0x004FB2A8, `onKill` 0x004FB83C, `onHit` 0x004FB358, `preDraw` 0x004FAA9C, `interact` 0x004FAC40, `update` 0x004FAE2C
- **ReviveEntity**: `create` 0x0038209C, `destruct` 0x006076C4, `delete` 0x00607744 (src/m2c/deleting_destructors/ReviveEntity_destruct.c), `query` 0x00607698, `onTouch` 0x0060748C, `preDraw` 0x0060753C, `draw` 0x00607648, `update` 0x00607640 (src/auto/auto_0060.c)
- **ReviveExEntity**: `create` 0x00376720, `destruct` 0x005D9AE0, `delete` 0x005D9B20, `query` 0x005D9ABC, `onTouch` 0x005D9A50, `preDraw` 0x005D99D4, `update` 0x005D9A40
- **RollerHandleEntity**: `construct` 0x00607A24, `destruct` 0x00608F00, `delete` 0x00608FEC, `query` 0x00607FC8, `getMatrix` 0x00608020, `onTouch` 0x00607FEC, `onHit` 0x00608478, `preDraw` 0x006085BC, `update` 0x00608B40
- **RollerHandlePathBehavior**: `destruct` 0x005EE2AC, `delete` 0x005EE2D0, `onPreDraw` 0x005EEAE0 (src/auto/auto_005E.c), `onUpdate` 0x005EEA7C
- **RopeEntity**: `create` 0x00382828, `construct` 0x006092F8, `destruct` 0x0060CB98, `delete` 0x0060CD4C (src/cpp_fno_exceptions/0060/RopeEntity_destruct.cpp), `query` 0x0060C4F0, `getMatrix` 0x0060C4A0, `onTouch` 0x0060C3E4, `preDraw` 0x0060B6C0, `draw` 0x0060C3DC (src/auto/auto_0060.c), `interact` 0x0060C080, `update` 0x0060B5B0
- **RoundCameraEntity**: `create` 0x003828C0, `construct` 0x0060E6F0, `destruct` 0x0060EE90, `delete` 0x0060EEFC, `onTouch` 0x0060EB58, `preDraw` 0x0060EA7C (src/auto/auto_0060.c), `draw` 0x0060EBB0, `interact` 0x0060EB70 (src/auto/auto_0060.c), `update` 0x0060EB78
- **RoundTripPathBehavior**: `destruct` 0x005EE09C, `delete` 0x005EE0C0, `onPreDraw` 0x005EE584, `onUpdate` 0x005EE40C
- **SaruCar2Entity**: `create` 0x0037E66C, `construct` 0x005E9B78, `destruct` 0x005EB910, `delete` 0x005EBA00 (src/m2c/deleting_destructors/SaruCar2Entity_destruct.c), `query` 0x005EB24C, `onTouch` 0x005EA98C, `onHit` 0x005EAA3C, `preDraw` 0x005EAB9C, `interact` 0x005EB294, `update` 0x005EA54C
- **ScalesEntity**: `create` 0x00382E28, `construct` 0x00610110 (src/vu0/0061/named_resource_actor.cpp), `destruct` 0x00610F98, `delete` 0x00611060, `query` 0x00610F74, `getMatrix` 0x00610F24, `onTouch` 0x00610EF0, `preDraw` 0x006108B0, `draw` 0x00610ED8, `interact` 0x00610E88, `update` 0x00610804
- **ScreenLauncherEntity**: `construct` 0x0061798C, `destruct` 0x006181A4, `delete` 0x00618234 (src/cpp_fforce_addr/0061/ScreenLauncherEntity_destruct.cpp), `query` 0x006188C8, `preDraw` 0x0061883C, `update` 0x006188EC
- **Seesaw**: `construct` 0x00602164, `destruct` 0x00606004, `delete` 0x00606064, `onPreDraw` 0x00605F00, `onUpdate` 0x00605ACC, `onInteract` 0x00605EE8, `onTouch` 0x00605F50
- **ShockWaveEntity**: `create` 0x00239114 (src/m2c/0023/object_factories_0023.c), `construct` 0x004F4924, `destruct` 0x004F8F3C, `delete` 0x004F9034, `onKill` 0x004F989C, `onTouch` 0x004F9364, `preDraw` 0x004F9134, `draw` 0x004F95AC, `interact` 0x004F93EC, `update` 0x004F980C
- **State_cooldown**: `destruct` 0x006061AC, `delete` 0x006061D0, `onUpdate` 0x00606BAC
- **State_dash_ball**: `construct` 0x005FEB50, `destruct` 0x00604CF8 (src/m2c/0060/State_dash_ball_delete.c), `delete` 0x00604D70, `onPreDraw` 0x00604DEC, `onUpdate` 0x00605130, `onInteract` 0x00605128 (src/auto/auto_0060.c), `onTouch` 0x00605398
- **State_dependdoor**: `destruct` 0x005FBE10, `delete` 0x005FBE34, `onUpdate` 0x005FE6E0, `onFirstUpdate` 0x005FE67C
- **State_eaves**: `destruct` 0x005FCE04, `delete` 0x005FCE5C, `onPreDraw` 0x005FCF84, `onUpdate` 0x005FCF34, `onDraw` 0x005FCF9C (src/auto/auto_005F.c), `onTouch` 0x005FCEB8
- **State_eaves_single**: `destruct` 0x005FD13C, `delete` 0x005FD194, `onPreDraw` 0x005FD264, `onUpdate` 0x005FD208, `onDraw` 0x005FD27C (src/auto/auto_005F.c), `onTouch` 0x005FD1F0
- **State_enemyspawn**: `construct` 0x005FD284, `destruct` 0x006044FC (src/m2c/0060/State_enemyspawn_delete.c), `delete` 0x00604568, `onPreDraw` 0x006047C0, `onUpdate` 0x00604738, `onDraw` 0x0060497C
- **State_energycharger**: `destruct` 0x005FE23C, `delete` 0x005FE31C, `onPreDraw` 0x005FE1C4, `onFirstPreDraw` 0x005FE03C, `onUpdate` 0x005FE00C, `onDraw` 0x005FE024
- **State_expand**: `destruct` 0x005FBC00, `delete` 0x005FBC24, `onUpdate` 0x005FD420, `onFirstUpdate` 0x005FD400
- **State_falling**: `destruct` 0x00606154, `delete` 0x00606178, `onFirstPreDraw` 0x00606628 (src/auto/auto_0060.c), `onUpdate` 0x00606524, `onTouch` 0x00606630 (src/auto/auto_0060.c)
- **State_in_006B6718**: `destruct` 0x00603658, `delete` 0x0060367C, `onFirstPreDraw` 0x0060402C, `onUpdate` 0x00603F48, `onTouch` 0x0060406C (src/auto/auto_0060.c)
- **State_in_006B6860**: `destruct` 0x00606204, `delete` 0x00606228, `onUpdate` 0x00606D78, `onInteract` 0x00606E0C, `onTouch` 0x00606E04 (src/auto/auto_0060.c)
- **State_included**: `destruct` 0x006060FC, `delete` 0x00606120, `onUpdate` 0x0060633C
- **State_including_for_inrange**: `destruct` 0x006035A8, `delete` 0x006035CC, `onFirstPreDraw` 0x00603A8C, `onUpdate` 0x00603B60
- **State_kite**: `construct` 0x005FCC20, `destruct` 0x00603600, `delete` 0x00603624, `onUpdate` 0x00603D34
- **State_majin_stage**: `destruct` 0x005FC778, `delete` 0x005FC7D0, `onPreDraw` 0x005FC6B4, `onUpdate` 0x005FC69C, `onTouch` 0x005FC6F8
- **State_none_006B44B8**: `destruct` 0x005BFB08, `delete` 0x005BFB2C
- **State_none_006B4948**: `destruct` 0x005D0384, `delete` 0x005D03A8, `onUpdate` 0x005D0414 (src/auto/auto_005D.c)
- **State_none_006B64E8**: `destruct` 0x005FB9F0, `delete` 0x005FBA14, `onUpdate` 0x005FC118
- **State_omen**: `destruct` 0x006036B0, `delete` 0x006036D4, `onFirstPreDraw` 0x00604124 (src/auto/auto_0060.c), `onUpdate` 0x00604074, `onTouch` 0x0060412C (src/auto/auto_0060.c)
- **State_out_006B6360**: `destruct` 0x005FBB50, `delete` 0x005FBB74, `onFirstPreDraw` 0x005FCD48, `onUpdate` 0x005FCD88, `onTouch` 0x005FCCC4
- **State_out_006B6578**: `destruct` 0x006037B8, `delete` 0x006037DC, `onTouch` 0x00605A54
- **State_rotpanel**: `destruct` 0x005BFB60, `delete` 0x005BFB84, `onUpdate` 0x005BFBF0
- **State_scene_particle**: `destruct` 0x005FC488, `delete` 0x005FC4AC, `onUpdate` 0x005FC18C
- **State_spawn_item**: `construct` 0x005FDF64, `destruct` 0x00603708, `delete` 0x0060372C, `onFirstPreDraw` 0x00604984 (src/auto/auto_0060.c), `onUpdate` 0x0060498C
- **State_stg_sts**: `destruct` 0x005FBA48, `delete` 0x005FBA6C, `onPreDraw` 0x005FC4E0 (src/auto/auto_005F.c), `onUpdate` 0x005FC4E8, `onTouch` 0x005FC690
- **State_turnfloor**: `destruct` 0x005FBF18, `delete` 0x005FBF3C, `onUpdate` 0x005FEA38, `onTouch` 0x005FEB48 (src/auto/auto_005F.c)
- **State_waitfortouch**: `destruct` 0x005FBBA8, `delete` 0x005FBBCC, `onFirstPreDraw` 0x005FD028, `onUpdate` 0x005FD0A4, `onTouch` 0x005FCFA4
- **State_waiting_for_inrange**: `destruct` 0x005FBAA0, `delete` 0x005FBAC4, `onPreDraw` 0x005FC82C (src/auto/auto_005F.c), `onUpdate` 0x005FC834, `onTouch` 0x005FCA54
- **State_warpout**: `destruct` 0x00603550, `delete` 0x00603574, `onPreDraw` 0x006038B4, `onUpdate` 0x00603944, `onFirstUpdate` 0x006038E8, `onTouch` 0x006038AC (src/auto/auto_0060.c)
- **State_watching_trigger**: `destruct` 0x005FBD08, `delete` 0x005FBD2C, `onFirstPreDraw` 0x005FDE64, `onUpdate` 0x005FDE74
- **StationCameraEntity**: `create` 0x00383338, `construct` 0x006113DC (src/vu0/0061/aim_controller_construct.cpp), `destruct` 0x00611F14, `delete` 0x00611FB0, `query` 0x00611EF0, `onTouch` 0x00611EE8 (src/auto/auto_0061.c), `preDraw` 0x00611E20, `draw` 0x00611E68, `interact` 0x00611E60 (src/auto/auto_0061.c), `update` 0x00611D5C
- **Stone**: `create` 0x003835CC, `construct` 0x00612A7C, `destruct` 0x006137B0, `delete` 0x006138A4, `query` 0x006136F4, `onTouch` 0x006134A8, `preDraw` 0x00613084, `interact` 0x00613218, `update` 0x00613000
- **StoneEntity_006AEA10**: `create` 0x00239090 (src/m2c/0023/object_factories_0023.c), `construct` 0x004F4154, `destruct` 0x004F8EB0, `delete` 0x004F8EF4, `query` 0x004F8258, `getMatrix` 0x004F8AF4, `onKill` 0x004F8E08, `onHit` 0x004F8BA4, `preDraw` 0x004F8368, `interact` 0x004F8530, `update` 0x004F8884
- **StrDemoLauncherEntity**: `create` 0x0022D144, `construct_base` 0x0022CD08, `construct` 0x0022CE44, `destruct_base` 0x0022CF80, `destruct` 0x0022CFCC, `delete` 0x0022D018, `query` 0x004EFD44, `preDraw` 0x0022D068, `update` 0x0022D074
- **SubCameraEntity**: `create` 0x0038395C, `construct` 0x00614D7C, `destruct` 0x0061561C (src/m2c/0061/object_cleanup.c), `delete` 0x006156D0 (src/m2c/0061/object_cleanup.c), `query` 0x006155D4, `onTouch` 0x00615590, `preDraw` 0x006154AC, `update` 0x006155CC (src/auto/auto_0061.c)
- **TexScrollEntity**: `create` 0x00373F40, `construct` 0x005D3D0C, `destruct` 0x005D4764, `delete` 0x005D4774, `preDraw` 0x005D442C, `update` 0x005D4474
- **TieEntity**: `create` 0x003839BC, `construct` 0x006157CC, `destruct` 0x00616890, `delete` 0x00616940, `query` 0x00616700, `getMatrix` 0x00616748, `onTouch` 0x00616544, `onHit` 0x0061654C, `preDraw` 0x00615EB4, `draw` 0x006163BC, `interact` 0x006163B4, `update` 0x00615E50
- **tmpEntity**: `create` 0x00382C14, `destruct` 0x0060FC70 (src/auto/auto_0060.c), `delete` 0x0060FC80, `onHit` 0x0060FCA0, `preDraw` 0x0060FECC, `update` 0x00610108
- **TrapSingleEntity**: `create` 0x0037D310, `construct` 0x005E7F5C, `destruct` 0x005E8648, `delete` 0x005E8738, `query` 0x005E8470, `draw` 0x005E8640 (src/auto/auto_005E.c), `update` 0x005E8558
- **TravelDemoManagerEntity_006B7120**: `create` 0x00387CEC, `construct_base` 0x003857F4, `construct` 0x00385964, `destruct_base` 0x00385AD4, `destruct` 0x00385B94, `delete` 0x00385C54, `query` 0x00617CCC, `preDraw` 0x00386E14, `interact` 0x00617CF0, `update` 0x00385E08 (src/vu0/0038/demo_stage_0038.cpp)
- **TravelDemoManagerEntity_006B7198**: `construct` 0x00617D90, `destruct` 0x00618AC4, `delete` 0x00618B20, `query` 0x00618B80, `getMatrix` 0x00618BA4, `preDraw` 0x00618C94, `update` 0x00618CBC
- **TriggerPathBehavior**: `destruct` 0x005EEBA4, `delete` 0x005EEBFC, `onPreDraw` 0x005EEC70 (src/auto/auto_005E.c), `onUpdate` 0x005EEC58
- **TutoControllerEntity**: `create` 0x00291180, `construct` 0x00523C44, `destruct` 0x00524F1C, `delete` 0x00524FB4 (src/m2c/deleting_destructors/TutoControllerEntity_destruct.c), `preDraw` 0x005245A4, `update` 0x00524B44
- **VBeginShaking**: `destruct` 0x005D71B8, `delete` 0x005D71DC, `onPreDraw` 0x005D73B8 (src/m2c/005D/member_calls.c), `onUpdate` 0x005D7210
- **VBindingState**: `construct` 0x0060A848, `destruct` 0x0060D30C, `delete` 0x0060D3E0 (src/vu0/0060/VBindingState_destruct.cpp), `onPreDraw` 0x0060D56C, `onUpdate` 0x0060D89C, `onDraw` 0x0060DF98, `onTouch` 0x0060D4BC
- **VBrokenState**: `destruct` 0x005C1F48, `delete` 0x005C1F84, `onPreDraw` 0x005C2598, `onFirstPreDraw` 0x005C22F8 (src/m2c/005C/name_dispatch.c), `onUpdate` 0x005C2364, `onFirstUpdate` 0x005C21B8
- **VDeactiveState**: `destruct` 0x004DBDDC, `delete` 0x004DBE00
- **VDemoState**: `destruct` 0x004DC9C4 (src/m2c/004D/VDemoState_delete.c), `delete` 0x004DCA34, `onPreDraw` 0x004DC8D8, `onFirstPreDraw` 0x004DC884, `onUpdate` 0x004DC9BC (src/auto/auto_004D.c)
- **VDragging**: `destruct` 0x005D5FBC, `delete` 0x005D5FE0, `onPreDraw` 0x005D64B4, `onUpdate` 0x005D61BC, `onFirstUpdate` 0x005D6128
- **VehicleEntity**: `construct_base` 0x003A5AD0, `construct` 0x003A5B7C, `destruct` 0x003A6080 (src/auto/auto_003A.c), `delete` 0x003A6090, `virtual_2C` 0x003A60B0 (src/auto/auto_003A.c), `virtual_30` 0x003A60B8 (src/auto/auto_003A.c), `virtual_34` 0x003A60C0 (src/auto/auto_003A.c)
- **VehicleEntity_006B7328**: `create` 0x0039F9CC, `construct_base` 0x0039B8C0, `construct` 0x0039BEEC, `destruct_base` 0x0039C518 (src/m2c/0039/release_embedded_entries.c), `destruct` 0x0039C5CC (src/m2c/0039/release_embedded_entries.c), `delete` 0x0039C680 (src/m2c/0039/release_embedded_entries.c), `query` 0x0039CA98, `onTouch` 0x0039DF68, `onHit` 0x0039C94C, `preDraw` 0x0039E3C0, `interact` 0x0039DFD8, `update` 0x0039DA9C, `virtual_2C` 0x0039E1EC, `virtual_30` 0x0039E304
- **VehicleEntity_boat**: `create` 0x00394248, `construct_base` 0x0039161C, `construct` 0x00391B2C (src/vu0/0039/VehicleEntity_boat_construct_base.cpp), `destruct_base` 0x0039203C (src/m2c/0039/VehicleEntity_boat_delete.c), `destruct` 0x003920BC (src/m2c/0039/VehicleEntity_boat_delete.c), `delete` 0x0039213C, `query` 0x00392220, `onTouch` 0x00392244, `preDraw` 0x003939E4 (src/vu0/0039/walker_update_0039.cpp), `interact` 0x00394024, `update` 0x003937FC, `virtual_2C` 0x003922B4, `virtual_30` 0x00392380
- **VehicleEntity_car**: `create` 0x0039A8E8, `construct_base` 0x00395084, `construct` 0x00395894, `destruct_base` 0x003960AC (src/m2c/0039/VehicleEntity_car_delete.c), `destruct` 0x00396144 (src/m2c/0039/VehicleEntity_car_delete.c), `delete` 0x003961DC, `query` 0x00396278, `onTouch` 0x0039629C, `preDraw` 0x00399734, `interact` 0x0039A4E4, `update` 0x003984C8, `virtual_2C` 0x0039630C, `virtual_30` 0x0039685C
- **VehicleEntity_tank**: `create` 0x003A4604, `construct_base` 0x003A0E9C (src/vu0/003A/VehicleEntity_tank_construct.cpp), `construct` 0x003A13B4, `destruct_base` 0x003A18CC (src/m2c/003A/VehicleEntity_tank_delete.c), `destruct` 0x003A1948 (src/m2c/003A/VehicleEntity_tank_delete.c), `delete` 0x003A19C4, `query` 0x003A1AC8, `getMatrix` 0x003A1D8C, `onTouch` 0x003A1A44, `onHit` 0x003A1AEC, `preDraw` 0x003A3BA8 (src/vu0/003A/turret_update_003A.cpp), `interact` 0x003A4384, `update` 0x003A2D98 (src/vu0/003A/mech_update_003A.cpp), `virtual_2C` 0x003A1BE8, `virtual_30` 0x003A1C70, `virtual_34` 0x003A1DE0
- **VFalling_006B4DA8**: `destruct` 0x005D5F64, `delete` 0x005D5F88, `onUpdate` 0x005D6014
- **VFalling_006B4EA0**: `construct` 0x005D73E4, `destruct` 0x005D74C8, `delete` 0x005D74EC, `onPreDraw` 0x005D77C0 (src/m2c/005D/member_calls.c), `onUpdate` 0x005D7548, `onInteract` 0x005D7520
- **VFix**: `destruct` 0x005D4E64, `delete` 0x005D4E88, `onPreDraw` 0x005D50A4 (src/auto/auto_005D.c), `onUpdate` 0x005D50AC, `onFirstUpdate` 0x005D5060, `onInteract` 0x005D4F7C
- **VFlowState**: `construct` 0x005C5804, `destruct` 0x005C5A1C, `delete` 0x005C5A40, `onPreDraw` 0x005C5A74, `onUpdate` 0x005C5C04
- **VIdleState_006B4540**: `destruct` 0x005C3150, `delete` 0x005C3174, `onPreDraw` 0x005C31A8 (src/auto/auto_005C.c), `onUpdate` 0x005C31B0 (src/auto/auto_005C.c)
- **VIdleState_006B5E68**: `create` 0x005F9E0C, `destruct` 0x005F7D60, `delete` 0x005F7D84, `onPreDraw` 0x005F8558 (src/m2c/005D/member_calls.c), `onUpdate` 0x005F8494, `onDraw` 0x005F8584 (src/cpp/005F/VIdleState_006B5E68_destruct.cpp)
- **VIdleState_006B6AD8**: `destruct` 0x0060A030, `delete` 0x0060A054, `onUpdate` 0x0060A444
- **VInitState**: `create` 0x005C54C4, `destruct` 0x005C5614, `delete` 0x005C5638, `onUpdate` 0x005C566C
- **VInrangeButNotAcute**: `destruct` 0x005F9340, `delete` 0x005F9364, `onPreDraw` 0x005F9B34 (src/m2c/005D/member_calls.c), `onUpdate` 0x005F9B60 (src/vu0/005F/inrange_idle_state.cpp)
- **VInterpolate**: `destruct` 0x005BB51C, `delete` 0x005BB540, `onPreDraw` 0x005BB910 (src/auto/auto_005B.c), `onUpdate` 0x005BB7EC, `onFirstUpdate` 0x005BB7B8
- **VLocalIdleState**: `destruct` 0x005C0390 (src/m2c/005C/VLocalIdleState_delete.c), `delete` 0x005C03D8, `onPreDraw` 0x005C0218, `onUpdate` 0x005BFD14
- **VMove**: `destruct` 0x005EF010, `delete` 0x005EF034, `onUpdate` 0x005EF2A8
- **VProhibitState**: `destruct` 0x00607EA8, `delete` 0x00607ECC, `onUpdate` 0x00607F30
- **VReleaseJumping**: `destruct` 0x0060E02C, `delete` 0x0060E050, `onPreDraw` 0x0060E084, `onUpdate` 0x0060E390
- **VSleepState**: `destruct` 0x004DADD8, `delete` 0x004DADFC, `onPreDraw` 0x004DB9FC, `onUpdate` 0x004DB79C
- **VSnow**: `destruct` 0x005DAD10, `delete` 0x005DAD4C, `onPreDraw` 0x005DAE0C, `onUpdate` 0x005DADE4, `onDraw` 0x005DAE24
- **VStop_006B4210**: `destruct` 0x005BAD08, `delete` 0x005BAD2C, `onPreDraw` 0x005BB01C, `onUpdate` 0x005BAEFC, `onFirstUpdate` 0x005BAE18
- **VStop_006B5A18**: `destruct` 0x005EE304, `delete` 0x005EE328, `onUpdate` 0x005EEAE8
- **VThrowingState**: `destruct` 0x0060A088, `delete` 0x0060A0AC, `onUpdate` 0x0060A4F4
- **VWaitingForDamage**: `destruct` 0x006090E0, `delete` 0x00609104, `onUpdate` 0x00609138
- **VWaitingForEscape_006B5210**: `destruct` 0x005DE890, `delete` 0x005DE8B4, `onUpdate` 0x005DE900, `onFirstUpdate` 0x005DE8E8
- **VWaitingForEscape_006B5788**: `destruct` 0x005E7458, `delete` 0x005E747C, `onUpdate` 0x005E7510
- **VWaitingForEscape_006B65B0**: `destruct` 0x00603760, `delete` 0x00603784, `onPreDraw` 0x00605578 (src/cpp/0060/VWaitingForEscape_006B65B0_destruct.cpp), `onUpdate` 0x006054A8
- **VWaitingForEscape_006B6DC0**: `destruct` 0x00611130, `delete` 0x00611154, `onFirstPreDraw` 0x00611188, `onUpdate` 0x006111E0
- **VWaitingForEscape_006B6E90**: `destruct` 0x006120C8, `delete` 0x006120EC, `onUpdate` 0x0061263C
- **VWaitingForTouchState_006B51C0**: `destruct` 0x005DD670, `delete` 0x005DD694, `onPreDraw` 0x005DD818 (src/auto/auto_005D.c), `onUpdate` 0x005DD6C8
- **VWaitingForTouchState_006B5750**: `destruct` 0x005E6D54, `delete` 0x005E6D78, `onPreDraw` 0x005E6E8C (src/auto/auto_005E.c), `onUpdate` 0x005E6DAC
- **VWaitingForTouchState_006B6018**: `destruct` 0x005FBF70, `delete` 0x005FBF94, `onPreDraw` 0x005FEE14 (src/cpp/005F/VWaitingForTouchState_006B6018_destruct.cpp), `onUpdate` 0x005FED54
- **VWaitingForTouchState_006B6B10**: `destruct` 0x00609FD8, `delete` 0x00609FFC, `onPreDraw` 0x0060A43C (src/auto/auto_0060.c), `onUpdate` 0x0060A3A0, `onFirstUpdate` 0x0060A374 (src/m2c/005D/member_calls.c), `onTouch` 0x0060A248
- **VWaitingForTouchState_006B6C20**: `destruct` 0x0060E92C, `delete` 0x0060E950, `onPreDraw` 0x0060EA64 (src/auto/auto_0060.c), `onUpdate` 0x0060E9B4, `onDraw` 0x0060EA6C (src/auto/auto_0060.c)
- **VWaitingForTouchState_006B6D70**: `destruct` 0x0061059C, `delete` 0x006105C0, `onPreDraw` 0x006107FC (src/auto/auto_0061.c), `onFirstPreDraw` 0x0061062C, `onUpdate` 0x00610684
- **VWaitingForTouchState_006B6E30**: `destruct` 0x00611B60, `delete` 0x00611B84, `onPreDraw` 0x00611D54, `onUpdate` 0x00611C18
- **VWaitingIdle_006B4CE8**: `destruct` 0x005D4EBC, `delete` 0x005D4EE0, `onUpdate` 0x005D51B0
- **VWaitingIdle_006B4E18**: `destruct` 0x005D69E8, `delete` 0x005D6A0C, `onPreDraw` 0x005D6A80, `onUpdate` 0x005D6A78 (src/auto/auto_005D.c)
- **VWater**: `destruct` 0x005DAD8C, `delete` 0x005DADB0
- **VWorking**: `destruct` 0x0060EF6C (src/m2c/0060/VWorking_delete.c), `delete` 0x0060EFBC, `onPreDraw` 0x0060F50C, `onUpdate` 0x0060F070, `onFirstUpdate` 0x0060F010, `onDraw` 0x0060F514 (src/auto/auto_0060.c)
- **WaitingForComeInState**: `destruct` 0x005F7D08, `delete` 0x005F7D2C, `onPreDraw` 0x005F8058, `onUpdate` 0x005F8168, `onDraw` 0x005F8230 (src/cpp/005F/WaitingForComeInState_destruct.cpp)
- **WaitingForGetOut**: `construct` 0x005F841C, `destruct` 0x005F92E8, `delete` 0x005F930C, `onPreDraw` 0x005F960C, `onUpdate` 0x005F9850, `onFirstUpdate` 0x005F9538, `onDraw` 0x005F9948 (src/cpp/005F/WaitingForGetOut_destruct.cpp), `onInteract` 0x005F9588
