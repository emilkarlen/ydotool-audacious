Tool for global keyboard short cuts related to the Audacious media player.


Quick and dirty tools, for my personal needs.
- Quick and dirty
- personal needs
- [Audacious](https://audacious-media-player.org/)
- ydotool
- non-US keyboard layout (swedish)

Icke-triviala tangentbordsgenvägar för audacious


Triviala tangentbordsgenvägar är t ex

Styra "transporten, t ex spela/paus.
De kan utföras utan `ydotool` genom KDE genvägs-kommando som kör `audtool`:

    $ audtool --playback-playpause

En icke-trivial genväg jag vill ha är för att infoga aktuell tid i "nuvarande texteditor".  Sådana försöker jag implementera mha `ydotool`.

# Verktyg

- audtool : skickar kommandon till Audacious
- ydotool : utför fönsteråtgärder (funkar m KDE 260226)
- KDE inställningar/genvägar

## Installerat ydotool

2026-02-26

Följt anvisningar i /usr/share/doc/ydotool/README.Debian

    $ sudo usermod -aG input $USER

Demonen ska sedan kunna köras via systemctl. Kolla med

    $ systemctl --user status ydotool

# Icke-triviala genvägar

## Engångskonfig

KDE inställningar/genvägar: Lägg till kommando som kör programmet som outför åtgärden (t ex `type-timestamp`).

## Användning

För att genvägen ovan ska funka måste `ydotool` servern vara igång.

En, och endast en, instans av Audacious ska köra.

1. Starta ydotool-servern, och låt köra i separat fönster, med:

      $ ./run-server

  Denna kräver root, så lösen måste anges.

2. Använd Audacious-genvägarna

3. Stoppa ydotool-servern

  Ctrl-C.
