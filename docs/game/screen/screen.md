# The picture

Sources: [screen.h](../../../include/game/screen/screen.h), [screen.cpp](../../../src/game/screen/screen.cpp).

How a finished picture comes to the television. `theScreen` (0x00649DC0) points to the one `Screen`: the numbers of the buffers and ready packets for the graphics processor (GS). `theSubScreen` (0x0064ADF0) points to the one `SubScreen`, for small pictures that go back to main memory.

## The buffers

The picture is 512 pixels wide and `pictureHeight` lines high: 448, or 512 on PAL. Other games change between two buffers. Here each one has a fixed role: everything is drawn into the draw buffer at page 0, and the television always shows the display buffer behind it. At the head of each frame the last picture is copied from the one to the other as a textured sprite. The copy is the place where the picture is changed as a whole:

| Function | Effect |
|---|---|
| `screen_setShare` | mixes the new picture with the one that is shown |
| `screen_setMixByAlpha` | the same, with a share for each pixel; for a slow change between two pictures |
| `screen_setFlickerFilter` | mixes each line with the next one; off for most films |
| `screen_setPictureColor` | multiplies the picture with a color; has no caller |

## A round of the main loop

1. `screen_beginFrame` sends the copy, the draw environment and the clear into the first drawing list.
2. The game draws. `screen_isPictureDropped` tells the drawing functions when they can return at once.
3. `screen_present` waits until the drawing is done and the television begins a new half picture, then writes the display registers. The option `screen_displace` moves the picture on the television.
4. `screen_waitForDrawing` waits for the mark at the end of the drawing lists.

## When the game is too slow

`ScreenOptions` (0x00649DD0) say what happens. In a stage `mayDropPictures` is set:

- A picture that is a little late is shown at once, without waiting for the television.
- One that takes more than about 1.16 frames begins the half rate: from then on only every second picture is drawn. With `blendsDropped` the frames between get a mixture of the old and the new picture.
- After more than 50 frames of it, a picture in less than about 1.08 frames ends the half rate. For at least 200 pictures after that (`framesInTime` counts them, and goes back by 5 for a late one) every second one is still mixed with the one before, less and less, so that the change is not seen.

The films wait for every second frame of the television and begin in the odd half picture. `screen_ignoreDelay` is for the pause menu and others: the next frame counts as one frame long at most, so it cannot begin the half rate.

## Small pictures

`subScreen_begin` lets two drawing lists draw a picture of up to 256 x 224 pixels into the corner of the draw buffer, before the picture itself. `subScreen_addRequest` gives a mark for the end of the second list. The mark stops the transfer of the lists and calls an interrupt handler, which wakes a thread; the thread reads the pixels into an image in main memory and lets the lists go on. Eight can be under way.

## Settings

| Name | Address | Meaning |
|---|---|---|
| `wide_screen_flag` | a value of the game | the option for 16:9; `isWideScreen` (0x00649DC8), which the cameras read |
| `my:prefer_wide` | 0x006354FD | 16:9 from the start |
| `my:pseudo_wide` | 0x006354FE | the picture is shown with 3/4 of its height; the borders are painted grey once |
| `my:overscan_dtv` | 0x00635500 | wider pixels in the mode 480p (`my:use_dtv`) |

The names with `my:` belong to a list of settings for tests.

## What is surprising

- Wide screen changes nothing here: the picture keeps its 512 pixels, the television stretches it, and the cameras see more to the sides.
- The four times for the half rate are a table for 60 or 50 pictures in a second. The Japanese version has rounded constants in the code in its place.
- `SubScreenCopy`, a packet that shows the small picture in the lower right quarter, is made but never sent.
- The switches for leaving out the copy and the clear are never set in the finished game.
