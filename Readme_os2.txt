Tile World 2
Version 2.1.0r1
2026-12-31
-------------------
Tile World is an emulation of the game "Chip's Challenge" for the Atari
Lynx, created by Chuck Sommerville, and later ported to MS Windows by
Microsoft (among other ports). This OS/2 version uses Qt 6 and SDL 3.

==Requirements==
- Qt 6: "yum install qt6-qtbase qt6-qtbase-gui libcx"
- The SDL 3 DLL is in the release zip.

==Running==
Run tworld2.exe from its own folder. It comes with the introductory levels.
Put chips.dat (not included, it is copyrighted) or CCLP2.dat in the data
folder to play those level sets.

==Keys==
Arrows move, Enter proceeds, Backspace pauses, Esc leaves the level,
Ctrl+N next level, Ctrl+P previous level, Ctrl+R restart, Alt+Enter full
screen, Ctrl+X quit (it no longer replaces a saved solution).

==Saved games==
%HOME%\.local\share\tworld (an existing %HOME%\.tworld is moved there).

==Building==
compile.cmd (see Makefile.os2). Needs gcc-c++, make, qt6-qtbase-devel and
the SDL3 tree in LIBs/LIB-SDL3 next to this repository.

==Status==
Tried only in an ArcaOS virtual machine: playing an intro level, full screen
and quit. Sound has not been checked by ear and no level has been finished.
Lynx levels show the plain tiles: the animated tile image has no frames for
the last explosion effect.

==License==
GPLv2 or later. Tiles, sounds and intro levels are public domain (see README).

==Credits==
OS/2 port of 2.1.0: Dave Yeo. Qt 6 and SDL 3: OS2World.

==Links==
- https://github.com/Qalthos/Tile-World
- https://github.com/OS2World/GAME-SDL-PUZZLE-Tile-World-2
