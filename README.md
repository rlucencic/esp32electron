<h1 align="center">esp32electron</h1>

<p align="center">
  <b>An Acorn Electron on a 7-inch ESP32-S3 touch-screen board or an M5Stack Tab5.</b><br>
  A 6502 with the ULA's 2 MHz ROM and 1 MHz RAM timing and its screen contention,<br>
  display modes 0-6, BBC BASIC II and the Electron's MOS.
</p>

<p align="center">
  <img alt="ESP32-S3" src="https://img.shields.io/badge/ESP32--S3-N16R8-e7352c">
  <img alt="ESP32-P4" src="https://img.shields.io/badge/ESP32--P4-M5Stack%20Tab5-e7352c">
  <img alt="ESP-IDF" src="https://img.shields.io/badge/ESP--IDF-v5.5-blue">
  <img alt="LVGL" src="https://img.shields.io/badge/LVGL-9.4-5e48e8">
  <img alt="6502" src="https://img.shields.io/badge/CPU-6502-555">
  <img alt="MIT licence" src="https://img.shields.io/badge/licence-MIT-green">
</p>

<p align="center">
  <b>Tested on both boards:</b> BBC BASIC, display, sound, keyboard, UEF cassette
  playback and recording, Acorn Plus 3 ADFS and ACP 1770 DFS floppy disks, and Plus 1 ROM
  cartridges.
</p>

<p align="center">
  <img alt="The Electron's power-on screen on the Tab5: Acorn Electron and its bell, BASIC, the prompt" src="docs/images/tab5-boot.png" width="49%">
  <img alt="Mode 2 on the Tab5: a fan of lines in the Electron's eight steady colours, drawn by a BASIC program" src="docs/images/tab5-mode2.png" width="49%">
  <br>
  <img alt="The MaTouch running a BASIC program typed in: PRINT 6*7 gives 42, a FOR loop prints 1 to 3" src="docs/images/matouch-basic.png" width="49%">
  <img alt="Mode 1 on the MaTouch: three filled triangles in red, yellow and white, each labelled with its colour number" src="docs/images/matouch-mode1.png" width="49%">
  <br>
  <sub>The power-on screen and a fan of lines in mode 2 on the Tab5; BASIC typed in and mode 1's
  colours on the MaTouch. Screenshots from the boards.</sub>
</p>

esp32electron turns the Makerfabs MaTouch ESP32-S3 Parallel TFT with Touch 7",
or an M5Stack Tab5, into an Acorn Electron. A setup screen on the touch panel,
and a web page on your network, handle the machine and its files on the
microSD card.

It's the sibling of [esp32ste](https://github.com/rlucencic/esp32ste) (Atari
STE), [esp32mac](https://github.com/rlucencic/esp32mac) (Macintosh Plus, SE,
Classic), [esp32mac2](https://github.com/rlucencic/esp32mac2) (Macintosh LC
and II, Tab5 only), [esp32mac3](https://github.com/rlucencic/esp32mac3)
(Macintosh LC II and LC III, Tab5 only),
[esp32oric](https://github.com/rlucencic/esp32oric) (Oric Atmos and Oric-1),
[esp32cpc](https://github.com/rlucencic/esp32cpc) (Amstrad CPC),
[esp32pcw](https://github.com/rlucencic/esp32pcw) (Amstrad PCW 8256 and 8512),
[esp32zx](https://github.com/rlucencic/esp32zx) (ZX Spectrum 128K, +2, +3),
[esp32cbm](https://github.com/rlucencic/esp32cbm) (Commodore 64 and 128),
[esp32xl](https://github.com/rlucencic/esp32xl) (Atari 800XL and 130XE),
[esp32msx](https://github.com/rlucencic/esp32msx) (MSX1 and MSX2),
[esp32gs](https://github.com/rlucencic/esp32gs) (Apple IIGS),
[esp32coco](https://github.com/rlucencic/esp32coco) (Tandy Color Computer 2
and 3), [esp32arc](https://github.com/rlucencic/esp32arc) (Acorn Archimedes,
Tab5 only), [esp32pc](https://github.com/rlucencic/esp32pc) (IBM PC/XT and
PC/AT), [esp32ql](https://github.com/rlucencic/esp32ql) (Sinclair QL) and
[esp32ami](https://github.com/rlucencic/esp32ami) (Amiga 500, 2000, 600 and
1200, Tab5 only); all are built on the shared runtime
[esp32emu](https://github.com/rlucencic/esp32emu), which also holds the 6502
core this one shares with the Commodores and the Atari.

## Status

**Working**
- The 6502A as the ULA runs it: ROM at 2 MHz, RAM at 1 MHz (an access waits
  for the 1 MHz clock), and in modes 0-3 no RAM access while the ULA reads
  a line of the screen. A BASIC loop (`FOR A=0 TO 10000:NEXT`) takes as
  long as on two real Electrons measured on the stardot forum:

  | Mode | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
  |---|---|---|---|---|---|---|---|
  | esp32electron | 14.71 | 14.74 | 14.89 | 11.94 | 7.07 | 7.08 | 7.07 |
  | Electron (two machines) | 14.71 | 14.74 | 14.89-14.90 | 11.92-11.94 | 7.07-7.08 | 7.08 | 7.07-7.08 |

- The ULA: its interrupts (display end, the 50 Hz clock, at their measured
  places in the line), ROM paging, the screen start and hardware scrolling,
  interlaced fields of 312 and 313 lines.
- The display: modes 0-6 (640 x 256 in two colours down to 160 x 256 in
  sixteen; modes 3 and 6 with their blank lines between text rows), the
  palette, the MOS's flashing colours.
- Sound: the ULA's square wave, at the MOS's pitches.
- The keyboard: Bluetooth and USB keyboards (the Tab5 Keyboard too) by
  position; FUNC on Tab and Alt, f1-f9 on F1-F9 and f0 on F10, CAPS LK
  on Caps Lock, COPY on End, BREAK on Pause or F12.
- MOS 1.00 and BBC BASIC II at full speed on both boards (the MaTouch's
  emulation core 44% busy at the prompt, the Tab5's 23%).

- Cassette playback from raw or gzip-compressed UEF images. The MOS
  handles `*CAT`, `LOAD`, `CHAIN` and `*RUN` through the emulated ULA.
  **Fast leaders** shortens silences and carrier tones while keeping data
  at tape speed. Use **Real time** for software that depends on tape timing.
  Blank recording tapes use `.rec.uef` and accept BASIC `SAVE` and
  machine-code `*SAVE`. Standard `.uef` imports stay read-only.

- Acorn Plus 3 with the original ADFS ROM, WD1770 controller and two
  writable floppy drives. The media browser can create formatted ADFS S,
  M and L disks.

- Two Plus 1 cartridge sockets for read-only ROM images, with optional
  Acorn Expansion 1.00 firmware.
- ACP 1770 DFS with writable 40- and 80-track `.ssd` and `.dsd` images.
  The media browser can create formatted disks. Trimmed archive images
  expand as the guest writes new sectors.
- A debugger for the 6502 (breakpoints, steps, memory in every screen mode)
  for the [VS Code extension](https://github.com/rlucencic/esp32emu-vscode),
  on TCP port 6502.

The original software test pass covered cassette, floppy and cartridge
titles, including games and applications that save and reopen data.
See [the test notes](CLAUDE.md#testing) for the archive coverage and
individual workflows.

## Hardware

- **Makerfabs MaTouch ESP32-S3 Parallel TFT with Touch 7"** (ESP32-S3,
  16 MB flash, 8 MB PSRAM, 1024 × 600), or
- **M5Stack Tab5** (ESP32-P4, 1280 × 720).
- A microSD card (FAT32 or exFAT), a Bluetooth keyboard (the Tab5: USB too).

## Getting started

You need ESP-IDF 5.5 and [esp32emu](https://github.com/rlucencic/esp32emu)
cloned next to this repository.

1. Put the ROM images into `roms/` (`os_basic.ic2`, BASIC and the MOS, and
   `adfs.rom` for the Plus 3: see [roms/README.md](roms/README.md)).
2. Build and flash (`flash` also writes the ROMs into their partition):
   ```sh
   # MaTouch
   idf.py build && idf.py -p PORT flash
   # Tab5
   idf.py -B build-tab5 -DIDF_TARGET=esp32p4 -DSDKCONFIG=$PWD/build-tab5/sdkconfig build
   idf.py -B build-tab5 -DIDF_TARGET=esp32p4 -DSDKCONFIG=$PWD/build-tab5/sdkconfig -p PORT flash
   ```
3. Tap Start on the setup screen; the web page is at
   `http://acorn-electron.local`.
4. Type BASIC on a Bluetooth or USB keyboard. The keys are where a US
   keyboard has them; `=` is the Electron's ← key and `[` `]` its ↑ ↓, as
   on the Electron's own keyboard.
5. Copy UEF files to the SD card's `electron/` folder or upload them in
   the web interface. Mount a file in **Tape**, then enter `CHAIN ""`
   for a BASIC loader or `*RUN` with the program name for machine code.
   Press Escape to stop `*CAT`. Eject and reinsert a tape to rewind it,
   or send `W` on the serial console.
   Multi-stage tapes can take several minutes even with **Fast leaders**.
   The **Tape** read counter in the web interface shows whether a tape
   is still loading while the screen stays on a title or loading page.
   To record, use **New** on the **Tape** row in setup, or choose
   **Blank recording tape** in the web media browser and mount the new
   file. Enter `*TAPE` if a disk filing system is active, then use
   `SAVE "NAME"` and press Return at **RECORD then RETURN**. Recordings
   append to the tape. The emulator writes them to SD after recording
   stops. Remount the tape before using `LOAD` or `CHAIN` from the start.
6. To use ADFS disks, set **Disk system** to **Plus 3** in setup or accept
   the offer after inserting an ADFS image. The expansion needs `adfs.rom` from
   flash or from the SD card's `electron/roms/` folder. Mount an image in
   **Drive 0** or **Drive 1** through **Media** or the web interface,
   then enter `*MOUNT 0` or `*MOUNT 1` and `*CAT`. Use `*TAPE` to
   switch back to cassette commands while the Plus 3 is enabled.

The Plus 3 reads and writes raw ADFS S (160 KiB), M (320 KiB) and L
(640 KiB) images. Use `.adf` for S and M (`.ads` and `.adm` also work)
and `.adl` for track-interleaved L images. A 640 KiB `.adf` has all
of side 0 followed by all of side 1. Use **New** to create an empty
formatted disk or run `*EFORM` from the original Welcome disc to format
a mounted image. [Acorn Plus 3 User Guide](https://chrisacorns.computinghistory.org.uk/docs/Acorn/Manuals/Acorn_Plus3UG.pdf)

Some archive `.uef` files contain floppy disks. Mount those in **Drive 0**
or **Drive 1**. Raw and gzip-compressed UEFs with standard ADFS or
DFS disk data mount read-only. [UEF format specification](https://electrem.emuunlim.com/UEFSpecs.htm)

After a rejected save in Acorn ADFS, use `*MOUNT` to reload the disk map.

### ACP 1770 DFS disks

Supply `acpdfs.rom` in `roms/` before flashing or in `electron/roms/`
on the SD card. Select **ACP DFS** under **Disk system** or mount
an `.ssd` or `.dsd` image and accept the offer to switch. The DFS interface
uses cartridge socket SK1. In BASIC, enter `*DRIVE 0` or `*DRIVE 1` and
`*CAT`. Use `*DRIVE 2` for the second side in physical Drive 0, and
`*DRIVE 3` for the second side in physical Drive 1.
[Acorn service manual](https://acorn.huininga.nl/pub/docs/manuals/Acorn/Acorn%20Cambridge%20Workstation/Acorn%20ACW443%20Service%20Manual.pdf)

**New** offers 100 and 200 KiB single-sided SSDs and a 400 KiB
double-sided DSD.
To format both sides of a 40-track DSD in Drive 0, use `*FORM 40 0 2`.

### Plus 1 cartridges

Mount a raw `.rom` or `.bin` image in **Cartridge SK1** or **Cartridge SK2**
in **Media** or the web interface. Reset the Electron after inserting or
removing a cartridge so the MOS rescans its ROMs. Images can be 8, 16 or
32 KiB. A 32 KiB image holds the lower bank followed by the upper bank.
For a TOSEC cartridge split into `[lorom]` and `[uprom]` files, upload
both halves with their original filenames and mount either one in the
desired socket. The emulator loads both 16 KiB banks into that socket.

Add the optional `plus1.rom` to `roms/` before flashing, or put it in
`electron/roms/` on the SD card and restart the emulator. Acorn's
Expansion 1.00 provides cartridge boot and language selection. The
analogue and printer ports expose idle status. [Acorn Plus 1 User Guide](https://chrisacorns.computinghistory.org.uk/docs/Acorn/Manuals/Acorn_Plus1UG.pdf)

## Development

The machine (`components/electron`) is platform independent;
`components/electron/host` builds it for a PC, far faster than real time:

```sh
make -C components/electron/host run      # 300 frames: the BASIC prompt in build/screen.ppm
make -C components/electron/host check    # cassette regression checks (requires zlib)
make -C components/electron/host check-plus1  # cartridge paging and ROM priority
make -C components/electron/host check-plus3  # ADFS save, compact, reload and side selection
make -C components/electron/host check-dfs    # DFS save, reload and format
make -C components/electron/host check-uef-disk  # raw and gzip UEF floppy images
ELK_TYPE='40:PRINT 2+2\n' ./components/electron/host/build/elk_host roms/os_basic.ic2 200 out.ppm
```

`host_main.c` lists its other switches (traces, stops at a PC, watched
writes, keys, memory dumps, disassembly). `docs/electron-hardware.md` holds
the hardware research everything here is written from, with its sources.

## Roadmap

See [TODO.md](TODO.md) for proposed work and how to verify it.

## Credits

- The 6502 core is esp32emu's own.
- The ROMs: Acorn's MOS 1.00 and BBC BASIC II (Sophie Wilson and others).
  Not part of this repository: see roms/README.md.
- The Electron's hardware as the Acorn Electron Advanced User Guide (fifth
  edition, corrected against real machines by the stardot community)
  describes it; hoglet's scope measurements on stardot for the timing; the
  keyboard's layout as MAME's `electron.cpp` (BSD-3-Clause) has it.

## Licence

MIT, see [LICENSE](LICENSE). The ROMs are not covered by it.
