# Subtitles and credits

Sources: [subtitle.h](../../../include/game/screen/subtitle.h), [text_handle.h](../../../include/game/screen/text_handle.h), [subtitle.cpp](../../../src/game/screen/subtitle.cpp), and two functions in the folder [subtitle](../../../src/game/screen/subtitle/).

Two classes that put texts on the screen while a film runs. Both work in the same way: the owner makes the object, opens it with a folder and a name, and calls `..._setTime` in every frame with the seconds since the beginning of the film. The texts follow the film and not a clock of their own.

## Subtitles

One line at a time. The owners are the player of the films (`MpegDemoScene_update`, folder `/movie`) and the player of the demos (`DemoPlayer`, folder `/demo`).

A `SubtitleTrack` loads two files:

| File | Contains |
|---|---|
| `<name>.sbt` | the table: a head with the number of lines and the end of the track, then for each line the number of its text, an event, begin and end in seconds |
| `<name>.bin` | a text file with the texts `subtitle_<number>` |

In the European languages `_<language>` is added to the name, so each of them has times of its own.

`Subtitles_setTime` removes a line whose time is over, looks for the one that belongs to the new time, and makes its text with the style `subtitle` of `font_desc.exdb`. It returns false after the end of the track.

The option `subtitle_flag` is read when a track is opened. If it is off, the lines still come and go, but their texts have the color 0 and cannot be seen. The PAL version can overrule the option: in the European languages it always shows the subtitles of one demo, `s016a_c`.

## Credits

The staff roll, the text file `credit` in `/etc/credit`. Each text of the file is one line; an empty text is an empty line. The duration (120 seconds, given by the player of the films) and the number of texts give the speed.

`Credits_setTime` lets a line begin at the lower edge of the screen and moves all lines upwards. There are 22 handles for texts; line n uses number n modulo 22. With a height of 23.4 pixels for a line, it has left the screen when its handle is needed again.

## What is surprising

- Each line of a track has an event, and three functions answer with the event of the line that begins, is shown or ends. Nobody calls them. `Subtitles_advance` and `Credits_advance`, which have a clock of their own, have no caller either.
- The roll ends when its last line has just come into the picture at the lower edge. The text file needs empty lines at its end, or the last names would not reach the top.
- Only the Japanese version uses the size of the letters that the object keeps (0.75); the later ones always take 0.7. The styles have other names there: `demo` for subtitles and `default` for the credits.
- The Japanese version cannot hide a text: with the option off it makes none.
