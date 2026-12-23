# GRIDLOCK '02

New York City, fall 2002. Skate through Hell’s Kitchen, take a cab through Midtown, or cross the bridge into New Jersey. There are twelve jobs to play through and a whole city to explore between them.

<p align="center">
  <a href="hells-kitchen.jpg"><img src="hells-kitchen.jpg" width="49%" alt="Skating toward a block party in Hell’s Kitchen"></a>
  <a href="midtown.jpg"><img src="midtown.jpg" width="49%" alt="Driving a yellow cab through Midtown at dusk"></a>
</p>

This is the game from Bijan Bowen’s Claude Opus 5.6 test. The entire game lives in [`gridlock.cpp`](gridlock.cpp). It generates the streets, vehicles, people, sound effects and music at startup.

## Build with SDL3 on Windows, Linux or macOS

CMake builds the SDL3 version. It uses the same game, controls, graphics settings and save files as the native builds below. It adds gamepad input and uses SDR output. For HDR on supported Windows or Linux systems, use the native instructions.

Install CMake 3.22 or newer, Ninja, Git, a C++17 compiler and OpenGL development files. On Windows, use MinGW-w64 with POSIX threads. CMake looks for SDL3, SDL3_ttf and OpenAL and fetches missing libraries by default.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --target gridlock
./build/gridlock
```

On Windows, run `./build/gridlock.exe` from the same compiler environment. To use only installed dependencies, add `-DGRIDLOCK_FETCH_FALLBACK=OFF` to the configure command. For the full set of typefaces, install DejaVu fonts or set `GRIDLOCK_FONT_DIR` to the folder containing their TrueType files.

Press **F11** or **Alt+Enter** to toggle full screen. On a gamepad, use the left stick or D-pad to move, the right stick to look, Start to confirm and Back to pause.

## Run it on macOS

You’ll need Apple’s Command Line Tools. If you don’t have them, run `xcode-select --install` in Terminal first.

Choose **Code → Download ZIP**, unzip the folder, then open Terminal in the folder containing `gridlock.cpp` and run

```sh
clang++ -std=c++17 -O2 gridlock.cpp -o gridlock \
  -framework Cocoa -framework OpenGL -framework CoreText \
  -framework CoreGraphics -framework AudioToolbox
./gridlock
```

The game uses macOS frameworks and needs no extra assets or libraries.

## Run it on Linux

Use Clang or GCC with OpenGL 4.1 core, X11 (or XWayland), ALSA and Cairo. On Debian or Ubuntu you can install the dependencies and build with

```sh
sudo apt install clang libx11-dev libgl-dev libasound2-dev libcairo2-dev fonts-dejavu-core fonts-liberation
clang++ -std=c++17 -O2 gridlock.cpp -o gridlock -pthread -lX11 -lGL -lasound -lcairo
./gridlock
```

Press **F11** to toggle full screen. Movement uses physical key positions, so WASD works as ZQSD on a French keyboard.

For optional HDR10 output, install `libvulkan-dev` and add `-DGRIDLOCK_VULKAN_HDR -ldl` at the end of the build command. The game loads Vulkan when it checks for HDR support. Without the Vulkan loader it starts in SDR. Enable HDR in your compositor first. The game checks for an HDR10 surface and a single GPU that supports sharing memory and semaphores between OpenGL and Vulkan. A regular X11 desktop usually reports SDR.

## Run it on Windows

Use the 64-bit POSIX-thread build of MinGW-w64 and an OpenGL 4.1 graphics driver on Windows 10 or 11. For example, install GCC in an MSYS2 UCRT64 terminal and run

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-gcc
g++ -std=c++17 -O2 -Wa,-mbig-obj gridlock.cpp -o gridlock.exe -static -mwindows -Wl,--stack,16777216 -lopengl32 -lgdi32 -lgdiplus -lole32 -lavrt -lwinmm -ld3d11 -ldxgi
./gridlock.exe
```

Press **F11** or **Alt+Enter** for full screen. The first launch can take a while as the driver compiles the shaders. The game uses Win32, GDI+ and WASAPI directly.

For HDR, turn on **Use HDR** in Windows display settings. The game checks the active monitor and uses a floating-point scRGB surface on drivers that support `WGL_NV_DX_interop2`.

## Picture settings

Open **Options → Graphics** to choose how the city is rendered. The menus and instruments stay at the window resolution.

| Mode | What changes |
| --- | --- |
| Adaptive | Adjusts scene resolution as GPU load changes, targeting 60 frames per second. On a GPU, starts with at most as many pixels as 2560 × 1440. |
| Native | Uses the full window resolution and all effects. Try this for screenshots. |
| Performance | Simplifies distant detail and reduces reflections. On a GPU, starts with at most as many pixels as 1280 × 720. |

Adaptive and Performance preserve the window’s aspect ratio. On a 3440 × 1440 ultrawide display, Adaptive starts at about 2967 × 1242 and Performance at 1483 × 621. With software rendering, both modes use a smaller pixel budget.

On Windows and HDR-enabled Linux builds, **HDR output** shows which format Auto selected. If the driver, compositor or monitor cannot use HDR, the game keeps running in SDR. You can also switch HDR off. To calibrate highlights, set `GRIDLOCK_HDR_PEAK` in nits before launch. The default is the display's reported peak when available, otherwise 1000. `GRIDLOCK_PAPER_WHITE` sets the brightness of white lettering and other diffuse whites, initially 203 nits.

Press **F3** during play or a replay to check the current resolution, output format and frame times. The graph covers the last 120 frames, with a white line at 16.67 ms (60 FPS). P99 shows the time that 99% of frames fit within. GPU time appears when supported.

## Lott Demolition

Go east along West 47th Street from the starting park. Look for the **Lott Demolition** sign on the north side. Walk up to the bench to pick up a rocket launcher and a chain saw for free.

| Key | Action |
| --- | --- |
| 5 | Equip the rocket launcher |
| 6 | Equip the chain saw |
| Q or right mouse | Aim |
| J or left mouse | Fire, or hold to cut |

Try cutting a doorway in a brick wall, then walk through. Wood, metal and masonry respond differently. Repeated hits can bring down smaller buildings. The launcher reloads between shots. The saw's counter shows seconds of fuel.

## First ride

Press **G** to grab your skateboard, **W** to push and **Space** to ollie. Land a trick or wreck a car, then hit **Z** to watch the replay.

### IFONE

Press **F2** during play to lift and unfold the phone. On a Mac keyboard with brightness on the function row, press **Fn+F2**. The city keeps moving, so pull over first. Move the mouse to position the pointer, left-click to tap or drag, and right-click or press **Esc** to go back. Press **F2** to put the phone away. Use **Read Me** on the home screen for a tour.

**Try turning the skyline into music.** Take a photo in Camera. Tap the moving band at the top and choose **Put it on**. Open **Sublevel**, tap the band again, and select the photo. Press **Space** to hear the result. The Strip takes the brightness of sixteen columns in the picture and turns them into a bar of music. It also lets a beat grow into a garden in Snake Cubed.

| App | Try this |
| --- | --- |
| Gridlock Mini | Use the arrows or WASD to move around the island. Press Enter beside a car to take the wheel. Find all six jobs. |
| Snake Cubed | Steer with the arrow keys or WASD. Cross an edge to continue on the next face. |
| Camera | Drag the viewfinder to aim. Use the slider to zoom. Click the shutter or press Space. |
| OOrwell Maps | Pick a destination and follow the route on the city map. |
| Mail | Write to a local character, save a draft or send something from The Strip. All mail stays in the game. |
| Calculator | In DEG mode, type `sin(30)` and press **Enter** to get `0.5`. Tap **AC** to clear. Send a result to Sublevel to set the tempo. |
| Sublevel | Choose a kit, draw a pattern, chain bars and adjust the mix while it plays. Music continues with the phone folded. |
| Walls | Pick a moving wallpaper and make it react to your beat. |

The phone stores settings, mail and music in `ifone.txt` alongside the game save. Camera keeps a twelve-picture album and writes bitmap files to **IFONE Photos** in the same folder. If it cannot write there, a warning appears and the new pictures last only until you quit. IFONE also warns you if it cannot save changes to mail, settings or music. Removing a picture from the album leaves its exported file on disk.

### Controls

| Key | Action |
| --- | --- |
| WASD or arrow keys | Move or steer |
| Mouse | Look around |
| F | Get in or out of a vehicle |
| Shift+C | Freeze a scene from the driver's seat for a photo |
| G | Get on or off the skateboard |
| Space | Jump, ollie, hop or use the handbrake |
| Shift | Sprint, manual or wheelie |
| E | Talk, buy something or answer the phone |
| M | Open the city map |
| F2 | Unfold IFONE or put it away |
| Z | Replay the last trick, stunt or crash |
| Tab | Show all controls |
| F3 | Toggle the frame time graph |
| Esc | Pause |

In photo mode, orbit with the mouse or A and D, zoom with W and S, and raise or lower the aim point with E and Q. **C** steps through five angles. **Space** cycles through 28, 50 and 85 mm lenses. **R** switches depth of field. Hide the guides with **Tab**, use your system's screenshot shortcut, then press **Esc** to continue the drive.

| System | Saved game |
| --- | --- |
| macOS | `~/Library/Application Support/GRIDLOCK 02/save.txt` |
| Linux | `$XDG_DATA_HOME/GRIDLOCK 02/save.txt` if set to an absolute path, otherwise `~/.local/share/GRIDLOCK 02/save.txt` |
| Windows | `%APPDATA%\GRIDLOCK 02\save.txt` |

## The West 46th meet

From the starting park, head one block south to West 46th Street between 10th and 9th Avenue. Look along the south kerb for a Civic Type R, S2000, NSX, Prelude Type SH and a lowered Prelude with a carbon hood. All five are unlocked. Press **F** to get in, **Shift+C** to take a closer look, or **Z** after a crash to replay it.

Look for the stock cars around the city as well. Half the Honda paint draws are Milano Red. Other vehicles keep their own palettes, including when you respray them.

## What this branch adds

- **Autumn on the streets.** The leaf particle system finally does its job: leaves let go of the street trees, ride the gusts down the avenues and settle on the pavement. Kick through a pile on the board and they burst.
- **Six grabs instead of two.** Hold **N** or **M** to grab as before; hold **W** or **S** with them to take the nose or the tail. New grabs score more: Nosegrab, Tailgrab, Crail Grab, Stalefish.
- **Switch tricks have their name on them.** Tricks ridden switch now say so - "Switch Kickflip" - and pay 10% more, matching the SWITCH badge on the score.
- **Style is worth money.** A banked skate combo of 500+ pays a cut when no job is running, and BMX style at the wheel pays like car style.
- **A bicycle-courier side job.** Ride to the **Courier Depot by Bryant Park** with anything on two wheels. A package waits at a kerb; run it across town before the clock runs out. Wipeouts dent the package and dent the fee; on-time runs in a row build a streak bonus. **E** ends the shift.

## What the follow-up branch adds

- **The seasons turn.** A Season option (Summer, Autumn, Winter, Spring) drives the street trees: autumn leaves as shipped; winter is the same flutter slower and white, settling into drifts that burst under the board; spring is a light green-gold fall; summer is quiet. The skate plaza follows along.
- **Wet weather plays.** Rain bites: pushes carry 12% less, braking slips, rolling drag rises - and wet rails run fast. Grip Tape softens all of it.
- **A nose manual.** Hold **W** as the manual starts: own name and pay (+100), a slightly faster balance fight, its own lost-manual message.
- **Grab polish.** A held grab beats a buffered flip, and the lean keys steer the hand while the grab is held.
- **Three new options.** Season, Leaf fall (none, sparse, full, double) and a High-contrast HUD (heavier pure-black outlines with a drop).
- **A daily challenge.** One small task rolls over with the in-game day - bank a 1,000 combo, land 3 switch tricks, or two on-time courier runs in a row. The SPONSOR announces it at midnight, it ticks under the score, and it pays $150.
- **Two walk-in interiors.** Stand at the marked door and press **E**: **SECOND DECK** by the skate plaza and the **Courier Depot Office**. Real rooms with counter, shelves, dispatch desk, wall map and radio. The keeper and dispatch are pinned pedestrians who talk; the wall board reads out your numbers; the radio toggles the music.
- **A gear shop.** Two decks, two wheel sets and grip tape - buy once, swap free, with small honest stat changes to push, braking, drag, grind speed, manual balance and spin rate. All of it persists.
- **More stats, all saved.** Tricks landed and courier streaks join the STATS page; options, gear, counters and the challenge day ride save.txt with append-only keys, so old saves keep loading.
- **Courier review fixes.** E ends the shift anywhere; the delivery clock and the package-dent check run even off the bike; route setup is a one-shot pending flag; cars are rejected mid-shift; switch naming and the +10% apply only on the board.
