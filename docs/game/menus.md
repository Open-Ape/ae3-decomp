# The menus

How the menus are built, how the game gets from the start to the first stage, all settings, and what a saved game looks like.
All addresses are from the NTSC-U version unless a table says something else. Names of types and fields are ours, except where
a source says that a name is original.

## How a menu is built

A menu is a list of tasks with pictures and choices. [parts.h](../../include/game/menus/parts.h) describes the parts and says
what the shared functions do.

| Part | What it does |
| --- | --- |
| `MenuTaskList` | the base class of most menus: runs its tasks once in every frame; without a task the menu is finished |
| `MenuTask` | a method with a step number: open, wait for the player, close, delete itself |
| `UiLayout` | a group of pictures that was laid out with an editor, with animations; its parts have names |
| `UiAnimator` | 32 slots for layouts or single parts of them, each with its own time |
| `MenuGrid` | a table of choices with the pointer; knows walls, cells to skip, and going round at the edge |
| `MenuPad` | turns the buttons into "up", "accept", "cancel" and so on, with repetition |
| `UiSprite` | one flat picture in one of the layers of sprites |

Not all menus work like this. The pause menu and the choice of the character have one step for all, a plain function that
sets the next one (`PauseStep`), and the menu of the memory card has a `switch` over its state.

Places on the screen are parts of its width and height, from 0 to 1. Times are often counted in frames, so that many
animations run more slowly in the PAL version, which has 50 frames per second in place of 59.94.

## From the start to the first stage

A scene is an object with functions to begin, to run one frame, and to end. The function for the frame returns the next
scene, or 0 to stay. `startScene_create` chooses the first one, and `MpegDemoScene_createNext` what follows after a film.

1. `MemoryCardCheckScene`: looks at the memory card and warns if there is none or if it is full. Before it, the later
   versions can show the choice of the language.
2. `PublisherLogoScene`: the logo of the publisher, then the films "dolby_pl2" and "advertise".
3. `TitleField`, the scene of the title. Its task `Title_run` goes from the logo to "press start" and the title menu.
   After 30 seconds without a button a film is shown ("play01" to "play06", with "advertise" in between), and then the title again.
4. What the player chose (`TitleResult`):
   - a new game: the film "scene01", the choice between the boy and the girl (`CharacterSelectScene_create`), the stage "zero_a";
   - continue: `savedGame_continue` applies the loaded game and returns the next scene: the travel station
     "travel_a", for a survival game its present stage, and once the film "scene09" after the last boss;
   - survival: the choice between the boy and the girl, with the state of a new survival game.

## The settings

The settings have names, not addresses. They are in the table that `getGameValues()` returns, which is also part of a saved
game. `Variables_getNumber(table, name)` reads a number and `Variables_setNumber(table, name, number)` sets it; `Variables_getText` and
`Variables_setText` do the same for a name or a vector.

| Name | Values | After a reset | In the menu |
| --- | --- | --- | --- |
| `ruby_flag` | 1 small kana above Chinese characters | 1 | general, only in Japan |
| `subtitle_flag` | 1 subtitles | 1; 0 for the European languages | general |
| `vibration_flag` | 1 vibration | 1 | general |
| `quick_costume_flag` | 1 quick change of the costume | 0 | general |
| `quick_mecha_flag` | 1 quick choice of the gadgets | 1 | general |
| `sound_output_method` | "stereo", "monaural", "dolby" | "stereo" | sound |
| `bgm_volume` | 0.0 to 1.0, music | 0.7 | sound |
| `se_volume` | 0.0 to 1.0, sounds | 0.7 | sound |
| `listen_point` | "camera", "player": where the ear is | "camera" | sound |
| `reverse_vaxis_flag` | 1 up and down change places for camera and aiming | 0 | screen |
| `wide_screen_flag` | 1 widescreen 16:9 | 0 | screen |
| `screen_displace` | vector, x and y from -0.8 to 0.8: moves the picture | 0, 0 | screen |
| `screen_brightness` | a number that nothing reads | 1.0 | none |

| Address | NTSC-U | PAL | Japan |
| --- | --- | --- | --- |
| the table | 0x0073F810 | 0x0073FC10 | 0x0071C350 |
| widescreen in use (`s32`, 1 or 0) | 0x00649DC8 | 0x0064A188 | 0x00669038 |
| the function that sets it from `wide_screen_flag` | 0x00283EA8 | 0x00284014 | 0x0027D614 |
| the edition: language and kind of disc | 0x006354CC | 0x0063589C | 0x00624F04 |

Whoever changes a setting from outside: a change of `wide_screen_flag` counts only after `screen_readShape`. Which function
reads which setting is in [options.h](../../include/game/menus/options.h), the numbers of the editions are in
[edition.h](../../include/game/menus/edition.h).

## A saved game

[memory_card.h](../../include/game/menus/memory_card.h) has the names of the files and the types. There are six slots, a file
of 0x2800 bytes for each:

| Offset | Type | |
| --- | --- | --- |
| 0x00 | `u32` | CRC-32 of everything behind it |
| 0x04 | `u32` | 0x334753, "SG3" |
| 0x08 | `s32` | 0 for an empty slot |
| 0x0C | `s32` | how many bytes of the data are used |
| 0x10 | 0x27F0 bytes | gzip: the state of the player, and right behind it the table of named values |

The state of the player is the object at 0x00649910 as `PlayerStatus_write` writes it; `PlayerStatus_read` reads it back.

The game is packed when the menu opens, not when the player says "save". To show what is in a slot, the menu loads that slot
into the running game, reads the numbers from there, and puts the packed state back. A game that was really loaded waits as a
`StatusMarshaler` until the next scene applies it.

## The shops

`ScreenLauncherEntity_create` makes the menu of a shop when the player uses its counter. The four menus have a common base class (`ShopMenu` in
[shop_menu.h](../../include/game/menus/shop_menu.h)) and look the same. The tables of the goods are `varietyShop_goods`,
`soundShop_goods`, `bookShop_goods` and `hobbyShop_goods`, with a price in chips for each.

- The variety shop sells things that the player uses up: energy, shells, a life, a longer time for the costumes.
- The other three sell a kind of thing, for example "a song". Which one the player gets is chosen by chance from those that are
  still missing.
- The lottery of the variety shop: a number from 0 to 99 above 50 gives such a thing, if one is missing. If not, the 15 other
  prizes are tried one after the other, each with its own chance, and the last resort is 3 chips.

What is for sale is in [shop.h](../../include/game/menus/shop.h): a thing appears when a stage is passed, in the second round,
with 300 to 380 caught monkeys, or after the player has entered a certain room. Things of a lower rank are sold first.

## The gallery and what the player has collected

[gallery.h](../../include/game/menus/gallery.h) has three layers: a `GalleryMenu` chooses an object in a room, a `GalleryPanel`
opens on it with a field for each thing, and a `GalleryViewer` shows the text, the picture or the hint, or plays the music.

All things that can be collected have one number, the place in `PlayerStatus::collected` (0x00649910 + 0x306, one byte for each):

| First number | Count | Things |
| --- | --- | --- |
| 0 | 30 | cards of enemies |
| 30 | 30 | pictures, file 4 |
| 60 | 20 | pictures, file 2 |
| 80 | 30 | pictures, file 1 |
| 110 | 20 | hints |
| 130 | 3 | looks of the car; the first of the four is always there |
| 133 | 3 | minigames |
| 136 | 20 | texts, file 3 |
| 156 | 20 | texts of the diary |
| 176 | 50 | music |
| 226 | 3 | songs of the genie; the first of the four is always there |
| 229 | 30 | films |

## After a stage and after the story

`StageClearScene_createNext` in [stage_clear.cpp](../../src/game/menus/stage_clear.cpp) chooses what follows the report: the
next boss, a film, or the travel station "travel_a"; in survival mode the question whether to save.

The last scenes have names too. `SecretScene_create(name)` in [secret.cpp](../../src/game/menus/secret.cpp) knows "round1",
"round1b", "round2", "survival", "mgs", "demo_end" and "demo_ad".

## Tags in the texts

A text can hold tags. Two of them reach other parts of the menus through the object `textTagHandler`: one says who speaks in a
call, the other opens, turns and closes the controller of the tutorial
([tutorial_controller.h](../../include/game/menus/tutorial_controller.h)).

## The sources

Each original file is one source. Functions that need another option of the compiler, or that did not match inside the whole
file, are in a folder with the same name.

| Source | What is in it |
| --- | --- |
| [title_field.cpp](../../src/game/menus/title_field.cpp) ([header](../../include/game/menus/title_field.h)) | the scene of the title: camera, passes of drawing, the films without input |
| [title.cpp](../../src/game/menus/title.cpp) ([header](../../include/game/menus/title.h)) | logo, "press start", title menu, password input, options and saved games from there |
| [language_select.cpp](../../src/game/menus/language_select.cpp) ([header](../../include/game/menus/language_select.h)) | the choice of the language, the settings for each language, the restart of demo discs without input |
| [publisher_logo.cpp](../../src/game/menus/publisher_logo.cpp) ([header](../../include/game/menus/publisher_logo.h)) | the logo at the start; which costumes, gadgets and collected things a stage brings |
| [memory_card.cpp](../../src/game/menus/memory_card.cpp) ([header](../../include/game/menus/memory_card.h)) | check, save and load; the scene that looks at the card |
| [options.cpp](../../src/game/menus/options.cpp) ([header](../../include/game/menus/options.h)) | the three pages of the options, and the screens for the position and the brightness |
| [pause.cpp](../../src/game/menus/pause.cpp) ([header](../../include/game/menus/pause.h)) | the pause menu with the rings of gadgets and costumes |
| [gadget_buttons.cpp](../../src/game/menus/gadget_buttons.cpp) ([header](../../include/game/menus/gadget_buttons.h)) | the four gadgets on the buttons, and the warp gate, where the next stage is chosen |
| [gadget_select.cpp](../../src/game/menus/gadget_select.cpp) ([header](../../include/game/menus/gadget_select.h)) | sets of layouts with animations and a pointer that several menus share (not only for gadgets) |
| [query_window.cpp](../../src/game/menus/query_window.cpp) ([header](../../include/game/menus/query_window.h)) | the window with a question and its answers |
| [status_display.cpp](../../src/game/menus/status_display.cpp) ([header](../../include/game/menus/status_display.h)) | the display during a stage: chips, monkeys, names of caught monkeys, robots, clock |
| [status_energy.cpp](../../src/game/menus/status_energy.cpp) ([header](../../include/game/menus/status_energy.h)) | the energy and the stocks of the costumes in the display |
| [rest_player.cpp](../../src/game/menus/rest_player.cpp) ([header](../../include/game/menus/rest_player.h)) | the lives, and the object that owns all parts of the display |
| [travel.cpp](../../src/game/menus/travel.cpp) ([header](../../include/game/menus/travel.h)) | questions about the progress and the mode of the game, aiming and sight (the name of the file is a guess that did not hold) |
| [monkey_book.cpp](../../src/game/menus/monkey_book.cpp) ([header](../../include/game/menus/monkey_book.h)) | the book of the caught monkeys |
| [monkey_camera.cpp](../../src/game/menus/monkey_camera.cpp) ([header](../../include/game/menus/monkey_camera.h)) | the name, the birthday and the marks around a monkey that a stage introduces |
| [shop_menu.cpp](../../src/game/menus/shop_menu.cpp) ([header](../../include/game/menus/shop_menu.h)) | the menu of the shops |
| [shop.cpp](../../src/game/menus/shop.cpp) ([header](../../include/game/menus/shop.h)) | what the shops have for sale and when, and the pictures of the goods |
| [stage_clear.cpp](../../src/game/menus/stage_clear.cpp) ([header](../../include/game/menus/stage_clear.h)) | the report after a stage, with the number of monkeys or the time and its medal |
| [gallery.cpp](../../src/game/menus/gallery.cpp) ([header](../../include/game/menus/gallery.h)) | the gallery of the station: books, cards, music, films and minigames that the player has, and the menu of the training |
| [costume_menu.cpp](../../src/game/menus/costume_menu.cpp) ([header](../../include/game/menus/costume_menu.h)) | the choice of a costume during play, a ring of eight places |
| [tutorial_controller.cpp](../../src/game/menus/tutorial_controller.cpp) ([header](../../include/game/menus/tutorial_controller.h)) | the model of a controller that the texts of the tutorial show and turn |
| [phone.cpp](../../src/game/menus/phone.cpp) ([header](../../include/game/menus/phone.h)) | the picture of a call on the telephone: two windows for the two who speak |
| [secret.cpp](../../src/game/menus/secret.cpp) ([header](../../include/game/menus/secret.h)) | the pictures after the end of the story and of the survival mode, and the end of a demo disc |
| [status_marshaler.cpp](../../src/game/game/status_marshaler.cpp) | packs and applies the state of the player for a saved game; recordings of the controller for demos |

The state of the player that all of them show is described once, in [player_status.h](../../include/game/menus/player_status.h).

## What surprised

- **A new costume keeps the background of a locked one** in the ring of costumes until the next stage: the colors are only set
  when a stage begins (`CostumeIcons_construct`).
- **The report after a stage** stands in the list of original files under "shop", but it has its own constants and its own static
  objects: it was a file of its own (`stage_clear.cpp`).
- **Demo discs are in every version.** The end of a trial with its screenshots (`TrialEnding`) and an advertisement
  (`NoticeScreen`) are in all three programs.
- **The controller of the tutorial can be turned by hand** with the directional buttons of the second controller, but
  nothing switches that on. It could also move back to its start when it closes, but `tutoController_close` removes it
  before the flag for that is set.
- **The book of the monkeys can save its picture**: R3 writes a screenshot to `capture/bookshot`, while `game_buildKind` is 0.
- **Looking at a slot loads it.** The menu of the memory card really loads a slot into the running game to show its numbers, and
  puts the old state back afterwards.
- **"Cancel" in the options brings back only the position of the picture.** All other changes stay.
- **`screen_brightness` does nothing.** It is reset, saved and loaded, but no function reads it and no menu changes it.
- **Hidden controls in the title.** L1, L2, R1 and R2 held at the start choose the backdrop, and the second controller moves the
  camera. They work while `game_buildKind` is 0. It is 0 in the executable, but `game_setVersion` sets it to 2 at the start.
- **The password input** opens in the title menu with L1, L2, R1, R2 and START together.
- **The logo of the title swings only in the Japanese version.**
- **Names in the pause menu test the wrong place.** `CostumeName_show` and `GadgetName_show` count from 0 but look into a list
  that counts from 1, so that they test the thing before the right one. Probably a mistake of the original.
- **`StatusValues_setRestPlayer` adds lives**; it does not set them. Its message asks `printf` for a number that it does not pass.
- **The fourth digit of the chips** stands at the height of the third: the same offset is used twice.
- **Input inside drawing.** `LayoutSet_draw` also reads the controller, through `PointCursor_update`.
- **A tool of the makers is still there:** `PlayDemo` records what the player presses and plays it again.
- **Demo discs** go back to their start after 180 seconds without input.
- Two names of pictures are misspelt: "wondow" and "frag_fr".
