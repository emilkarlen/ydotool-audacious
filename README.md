Tool for global keyboard short cuts related to the
[Audacious](https://audacious-media-player.org/)
media player, using
[ydotool](https://github.com/ReimuNotMoe/ydotool).


Quick and dirty tools, for my personal needs.


# Audacious

Speaks with Audacious via `audtool` (packaged on my system together with Audacious).

# ydotool

Generates keyboard typing via `ydotool`.

Some adjustments are needed since `ydotool` is hard coded to assume a us keyboard (whereas I have a se/pc105 keyboard).

Only the characters needed by me are adjusted
(see src/transl-keyboard.c).
