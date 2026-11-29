# containment

> **AI-assisted project.** This codebase was created with [Claude](https://claude.com/claude-code)
> (Anthropic), directed and reviewed by a human author. As of v0.1.1 it's had its **preset
> menu checked in Arena 7.29 on macOS**, which sets values and reads them back rather than
> looking at the plasma; nothing has watched it run there. On Windows v0.1.0 ran in Arena on
> software rendering; v0.1.1 on Windows: this release's build passed the same gate (Arena 7.27.1, software rendering): all 42 controls as declared, 32 shown moving the picture (two of them once Temperature Tint or Field Lines is up), the three audio controls skipped, and all 9 presets listed and recalled exactly.
> Everything else was measured by an offline harness that drives the
> real plugin class, and the shaders it actually compiles, without a host. It checks the solver
> against the textbook (a shock tube, an Alfvén wave, Rayleigh–Taylor growth, the bubble's
> pressure balance, the cusp angles, the open boundary, conservation), and against wrong models
> that every one of those checks has to catch. The numbers, and the list of things I haven't
> tried yet, are under [Status](#status).

A ball of plasma in a magnetic bottle, as an FFGL effect for Resolume Arena and Avenue. Your
clip is what the plasma's made of. It swells against the field, rings, writhes, leaks out
through the cusps and breaks into fingers, and when the coils quench it goes up as a fireball.
So it does all the things fusion engineers lose sleep over, on purpose, on a layer.

![A luminous green ball of plasma in a black void, writhing, with glowing filaments and tendrils leaking out of it](docs/green-orb.png)

<sub>The Green Orb preset (`docs/green-orb.preset`) about two Alfvén times
after ignition: the Aurora ramp, a six-pole cusp turning slowly, curvature and
stirring just past marginal stability, the glare, and field lines lit by the
plasma on them. Rendered by the plugin's offline harness (`cttest`) rather
than captured from Resolume. There's a 13-second reel (a pellet, a quench, a
fresh ball) in `docs/demo.mp4`.</sub>

<!-- downloads:start -->

## Download

**[v0.1.0](https://github.com/stoatworks-labs/containment/releases/tag/v0.1.0)** — prebuilt for macOS and Windows. Pick your platform:

<details>
<summary><b>macOS</b> — Universal (Apple Silicon + Intel)</summary>

| Build | Download | Size |
| --- | --- | --- |
| Universal (Apple Silicon + Intel) · .dmg disk image | [`containment-0.1.0-macos-universal.dmg`](https://github.com/stoatworks-labs/containment/releases/download/v0.1.0/containment-0.1.0-macos-universal.dmg) | 296 KB |
| Universal (Apple Silicon + Intel) · .zip archive | [`containment-macos-universal.zip`](https://github.com/stoatworks-labs/containment/releases/latest/download/containment-macos-universal.zip) | 250 KB |

</details>

<details>
<summary><b>Windows</b> — x64</summary>

| Build | Download | Size |
| --- | --- | --- |
| x64 · .exe installer | [`containment-0.1.0-windows-x86_64-setup.exe`](https://github.com/stoatworks-labs/containment/releases/download/v0.1.0/containment-0.1.0-windows-x86_64-setup.exe) | 251 KB |
| x64 · .zip archive | [`containment-windows-x86_64.zip`](https://github.com/stoatworks-labs/containment/releases/latest/download/containment-windows-x86_64.zip) | 147 KB |

</details>

All builds, checksums and release notes: [github.com/stoatworks-labs/containment/releases](https://github.com/stoatworks-labs/containment/releases).

macOS builds are signed and notarised and open normally. The Windows builds are unsigned, so SmartScreen warns once.

<!-- downloads:end -->

[![Containment — a ball of plasma in a magnetic bottle, for Resolume](docs/video-thumb.png)](https://www.youtube.com/watch?v=r5BGDU6JjoI)

*[Watch it](https://www.youtube.com/watch?v=r5BGDU6JjoI) (80 seconds): a ball lit from
the clip, the four-, six- and eight-pole stars, the guide field taken away and the ball
draining through the cusps, Fuel refilling it, Cusp Leak's jets, Rayleigh–Taylor fingers,
pellets, the quench fireball, and the Green Orb with its field lines. It's all the plugin's own
output. An FFGL plugin doesn't have a window to film, so the footage comes from this repo's
offline harness (`cttest --pipe`, driven by a cue sheet) rather than a screen recording, and
the clips are Resolume's bundled demo media.*

## The one idea

**The picture is a ball of hot plasma held in a magnetic bottle, and the
plasma obeys ideal magnetohydrodynamics.** The clip's colour is frozen into
the plasma and goes wherever the plasma goes, and nothing is drawn. The solver
is compressible, 2.5-D ideal MHD on the GPU (2.5-D meaning the field and flow
have a component along the axis): MUSCL–Hancock, the HLLD Riemann solver and
GLM divergence cleaning. The bottle is the closed-form field of real coils
standing outside the frame.

Each part of the idea is one term in the equations:

- **A ball of plasma.** A hot, dense region. It glows as ρ²√T, the way an
  optically thin plasma radiates (bremsstrahlung), so the tenuous gas round
  it is nearly black.
- **Trying to expand.** Its pressure pushes out. The plasma is diamagnetic:
  it shoves the field aside and piles it up round itself.
- **Constrained by an electromagnetic field.** Magnetic pressure B²/2 and
  field-line tension push back. The ball settles where its edge sits at β ≈ 1,
  and rings at the fast-wave speed on the way.
- **Trying to decompose.** Curvature acts as a gravity pointing out of the
  ball, and a dense ball held up by a light field is Rayleigh–Taylor unstable.
  The edge breaks into fingers, and the field's tension decides which
  wavelengths get to grow. A multipole cusp leaks along the N field lines that
  lead out of it, and the plasma squirts out there as jets.

What falls out of that without anyone arranging it:

- **The six-pointed star** of a hot ball in a six-pole cusp, right at the
  angles the coils predict.
- **The hard, glowing edge** where the plasma meets the field it pushed aside.
- **Fingers that grow only above a cut-off.** Short wavelengths along the
  field are held by tension, and across it nothing holds them.
- **The fireball.** Quench the coils and the ball free-expands. Its front
  moves at the speed of the exact Riemann solution and never faster than the
  vacuum escape speed 2c_s/(γ−1).
- **Fuel.** A Pellet drops cold, dense plasma into the middle, and the ball
  has to share its motion with it. A steady Fuel puff keeps a leaking ball
  topped up, so an open bottle doesn't just run down.

## Controls

- **Preset:** Custom, or one of six whole bottles: Clip Orb (the defaults),
  Green Orb, Guide Field Bubble, Cusp Leak, Rayleigh-Taylor, Quench
  Fireball. A preset lays its values over the controls it owns (the
  inspector keeps showing your own), and choosing one re-ignites. The same
  six in Resolume's own preset menu move the sliders too; see
  [below](#presets-in-resolumes-preset-menu).
- **Ball:** Ignite lays down a fresh ball of the given size and position.
  Temperature is its β against the reference field, 0.1 to 50. Profile is
  Gaussian or top hat. Pellet adds cold fuel. Feed is how fast the live clip
  keeps flowing into the ball's footprint (at 0 the ball keeps the frame it
  was lit with). Clip Heats: bright parts of the picture push harder. Fuel
  tops the ball's footprint back up with fresh gas, so a leaking ball stays
  up instead of running down.
- **Bottle:** Field is the cusp's strength at the frame's inscribed circle.
  Guide Field is the uniform axial field, as a multiple of Field. Poles is 0,
  4, 6, 8 or 12 line currents of alternating sign. Coil Radius, Coil Spin
  (the coils turn slowly, and the plasma has to follow), Curvature (the
  "decompose" knob), and Quench (the coils let go, and come back when
  released). Boundary: *Wall* (the default) is a perfectly conducting vessel that
  nothing crosses; *Open* is a window onto a bigger bottle, where what leaks
  leaves (Cusp Leak and Quench Fireball use it). Open simulates a hidden margin
  round the frame and costs more: see the table below.
- **Plasma:** Speed is Alfvén crossing times per second (0 freezes it).
  Resistivity lets the field diffuse into the ball, a slow containment
  failure. Cooling is bremsstrahlung losses, so a ball dims and shrinks.
  Detail is the grid, 128 to 1024 cells on the short side. Drive is a slow,
  divergence-free random stirring about the ball, with Drive Scale its
  wavelength.
- **Audio:** Audio (Resolume's FFT buffer). Audio Heat heats the ball with the
  level. Audio Pellets fires a pellet on each onset, and its setting is how
  sensitive the detector is.
- **Light:** Exposure. Temperature Tint blends the clip's colours towards a
  temperature Ramp: *Hot* (deep red → violet → white) or *Aurora* (the green
  557.7 nm oxygen line, white-green when hot). Glow is a camera's glare that
  moves light out of the core without adding any. Field Lines and Field
  Line Count draw contours of the in-plane flux, lit only where plasma sits
  on them. View shows the Picture, or Density, Pressure, |B|, β, Speed or
  ∇·B. Mix.

Simulated time runs in Alfvén crossings, and each frame can take up to 48
substeps. If a frame needs more than that (a very strong Field at a high
Speed), **simulated time runs slow rather than going unstable**, and the
diagnostics log says so.

## Presets in Resolume's preset menu

**Resolume's own preset menu** (the dropdown at the top of the effect's panel) has nine from
v0.1.1. Six are the Preset control's whole bottles, Clip Orb, Green Orb, Guide Field Bubble,
Cusp Leak, Rayleigh-Taylor and Quench Fireball: each sets the Preset control to the same
bottle, so it re-ignites as choosing it there does, and writes the bottle's 24 values onto the
sliders as well, so the inspector shows the bottle you're looking at. Three the control doesn't
have set the sliders with Preset on Custom. **Twelve Pole Star** is a 12-coil bottle with 24 of
its field lines lit; **Clip Burst** lets the clip's bright parts burst out and keep heating, so
by about 15 seconds hot streaks fill the bottle; **Dying Ember** cools resistively with no fuel
and fades to a red wisp over about 15 seconds, until Ignite relights it. If Preset was already
on Custom, one of these three doesn't re-ignite, so the old ball keeps its shape until you
press **Ignite**.

There's nothing to install: the first time Arena or Avenue loads Containment, it writes them
into `Documents/Resolume Arena/Presets/Video Effects/SW Containment/` (Avenue's own folder in
Avenue) before Resolume reads that folder. Loaded anywhere but Resolume, it writes nothing.
Like the Preset control, they leave Ball X, Ball Y, Detail, Speed, the three audio controls,
View, Mix and Arena's own Opacity alone. Containment only replaces a preset it wrote and you
haven't changed: edit one and yours stays, delete one and it stays gone. Delete the folder to
get all nine back, or set `STOATWORKS_ARENA_PRESETS=off` to stop it writing anything.

## Status

**v0.1.1, and still early days.** v0.1.0 came out on 2026-09-24. v0.1.1 adds the
[preset menu](#presets-in-resolumes-preset-menu) and fixes what Resolume's way of drawing did
to it:

- **The same plasma in every view, and extra draws almost free.** Resolume draws each instant
  more than once (the output, the preview, the thumbnails). In v0.1.0 the stirring, the field
  lines and the audio moved on with every draw, so the three showed different plasma, and each
  extra draw cost about a quarter of a frame (2.2 ms). Now a draw at the same host time, to
  within half a millisecond, shows the last picture again with the current Mix and Exposure and
  advances nothing, for 0.006 ms. More than eight in a row is taken as a stopped clock.
- **Audio Heat and Audio Pellets no longer jump.** The extra draws made the audio response drop
  straight to the current level instead of easing off, and pellets could fire on beats that
  weren't there. It eases off at its set rate now.
- **Logging works with an apostrophe** in your user folder's name, and adding the effect no
  longer starts a background process.
- **Resolume's drawing settings are handed back** exactly as it left them: the shader, the
  framebuffers and the texture slots, in InitGL as well as every frame.

On macOS, **Resolume has only checked the preset menu**. In Arena 7.29 all nine presets are
listed, and adding the effect with each one gives exactly the values `presets/arena.json` asks
for (`arena_presets.py check`, through Arena's REST API). That check sets values and reads them
back; the presets were drawn there as stills, not watched moving, and the fixes above are
checked in the harness, not in Resolume. `oxbow probe` reads
the bundle the way a host does and finds `SW Containment` / `CT01` / effect,
and the physics has only been measured on macOS (Apple Silicon, M4 Max).
**v0.1.1 on Windows:** this release's build passed the same gate (Arena 7.27.1, software rendering): all 42 controls as declared, 32 shown moving the picture (two of them once Temperature Tint or Field Lines is up), the three audio controls skipped, and all 9 presets listed and recalled exactly.
**On Windows** (2026-09-24), a CI build of v0.1.0 loads, registers and
renders in Resolume Arena 7.27.1 on win-lab (Mesa llvmpipe, no GPU): all 42
host controls match what the plugin declares, all 32 testable controls move
the picture and Arena's log stays clean, which is 9 of the fleet gate's 9
checks, in two runs (the three audio controls can't be tested there).
Software rendering says nothing about a GPU or about speed. There's a
[user guide](https://stoatworks-labs.com/software/containment/guide/) and a
[browser demo](#browser-demo) that runs the plugin's own solver in WebGL2.
There's no OpenFX port.

What's measured, on this Mac:

| | |
| --- | --- |
| Brio–Wu | along x and y, at Detail 256 and 512: every wave within **0.8 / 0.2 cells** of a double-precision reference (a different solver, 8192 cells, whose fast heads match the closed form); plateaus within **1.25% / 0.14%**; the contact **4 cells** wide (HLL makes it 6) |
| Alfvén wave | circularly polarised, oblique, ρ = 2: speed B/√ρ to **0.07% / 0.02%**; B⊥ a quarter turn from Bz and v anti-parallel to it; amplitude loss converging at order **3.2** |
| conservation | Wall, 600 frames: mass to **4.5×10⁻⁸**, energy to **5.4×10⁻⁶** (round-off bound 4.6×10⁻⁴) |
| ∇·B | turbulent run: max \|∇·B\|Δx/\|B\| **0.024**, rms **0.0006** at Detail 256; **0.15** with GLM off |
| balance | the diamagnetic bubble: p + B²/2 flat to **0.02%**; Bz inside = √(B₀² + 2p_out − 2p_in) to **0.02%**; the edge (the ball's volume) **0.03 / 0.09 cells** from where flux conservation puts it, at Detail 256 / 512; β = 1 inside the edge layer. The released ball's edge fingers (Rayleigh–Taylor while it rings), which is why the edge is measured by volume |
| Rayleigh–Taylor | B ⊥ k: **0.44%** from √(gkA) at Detail 512; B along the interface below cut-off: **0.66%**; above it: does not grow |
| cusp leaks | N = 4, 6, 8: the leaks within **0.4°** of the predicted cusp angles; with the coils turning they follow (**1.9°**, where the unturned angles miss by 8°) |
| frozen flux | Bz/ρ against the tracer carried with the mass: correlation **0.9987** |
| quench | front speeds against the exact Riemann shock within **2 cells**, never above escape speed; the coils decay as exp(−t/τ_q) exactly |
| resistivity | a field bump diffuses as the diffusion equation says to **0.06%** |
| the open boundary | a cylindrical wave leaves: its one echo (~12%, as the old boundary's) is gone two crossings later to **0.7%**, where the old boundary kept 9%; the default look runs 20 Alfvén times with \|B\| never past the coils' own field (the old boundary: 29×) |
| floors | fire on **none** of the default look's cell-steps; without them a Mach 30 double rarefaction blows up |
| the light | Mix 0 is the input **bit for bit**; each glare stage holds the emission's light to **10⁻⁸** |
| GL state | viewport, vertex array, array buffer, program, draw and read framebuffers, pack and unpack alignment, 2D textures on units 0–15, blend, scissor, clear colour all as the host left them, InitGL included (v0.1.0's code: 50 wrong) |
| repeats | each instant drawn twice and three times, at 480×270 and 320×180, is the plugin's own one-draw picture **bit for bit** (v0.1.0's code: 388,702 of 518,400 values differ); a repeat costs **0.006 ms** (2.2 ms before); verify also films 120 frames once and three times and compares the bytes |
| clock | a milliseconds host, paced like Resolume: **0 of 40** repeat draws move simulated time (4 before) |
| audio | audio updates with no time passed move nothing: Level and Kick exactly as with none (before, Level off by up to 0.650 and Kick by 1.0) |
| diag | the log folder is made under a path with an apostrophe (`O'Brien`), with no background process |
| presets | `tools/arena_presets_table.py --check` holds `presets/arena.json` to `source/Presets.h`, and the preset kit's `build . --check` holds the compiled-in XML to `presets/arena.json` |
| negative controls | **20** deliberately wrong models, **all 20** detected; a one-character change to the shipped limiter fails two checks |
| two rasters | every check at its own raster and at 320x180; the physics reads the same numbers at both, and the Alfvén wave the same on Apple's software renderer |
| dead controls | **33** parameters, all live |

Render cost (`cttest --bench`, the default look), ms per frame:

| Detail | 720p | 1080p | 4K |
| --- | --- | --- | --- |
| 128 | 3.5 | 3.3 | 3.4 |
| 256 (default) | 8.1 | 8.1 | 8.4 |
| 512 | 58 | 54 | 55 |
| 1024 | 205 | 209 | 215 |

The cost comes from the grid rather than the raster. The default holds 60 fps
at 1080p with half the frame to spare (22 substeps a frame). Detail 512 and
1024 aren't real-time here, and at 1024 the 48-substep cap bites as well, so
simulated time runs slow too. Open costs more than Wall: its hidden margin adds
a third more cells and puts the grid's corners near the coils, so the default
look under Open measured 13–16 ms at 1080p. That's why Wall is the default.

What **isn't** verified yet:

- **Open echoes once.** About 12% of a slow wave meeting the edge at a slant
  comes back before it leaves, as it did before the absorbing margin. The
  long run that shows Open holding is 20 Alfvén times, not an evening.
- **Some terms are modelling choices rather than textbook ideal MHD.** The
  low-β background takes its pressure from an entropy equation (a
  dual-energy switch), and GLM's cleaning gives back the magnetic energy it
  changes. With a cusp, total energy therefore drifts by 0.2% over 600
  frames. The coils' slow changes are carried through the vessel rather than
  diffusing in from its surface, and Open's margin relaxes towards a still
  ambient plasma. Fuel is a source term. Curvature's gravity scales with
  temperature. AGENTS.md says why each is there.
- **2.5-D.** Nothing varies along the axis: no kinks, no sausage modes, no
  tokamak.
- **Brio–Wu's reference is computed**, by an independent solver in the
  harness. There wasn't a machine-readable published table to hand.

## Browser demo

**[containment-demo.stoatworks-labs.com](https://containment-demo.stoatworks-labs.com/)**
runs the plugin's own GLSL solver in the browser: every shader piece in
`source/Shaders.cpp`, unedited and assembled into the same fourteen programs,
on RGBA32F state in WebGL2 (it needs `EXT_color_buffer_float`). The CPU half
(the control conversions, the coils, the stirring, the presets, the substep
plan and the frame sequence) is ported to JavaScript, and only a person
reading it checks that port. It isn't the plugin, and it says so: it **starts
at Detail 128** rather than the plugin's 256, so a browser keeps up (256 and
above are on the dropdown), and the audio controls are missing because a
browser hasn't got an FFT buffer. The page lists every other difference at
the bottom. `demo/tools/check_shaders.py`, run by `tools/verify.sh`, fails if
the page's copy drifts by one character.

## Build

C++17 + GLSL 4.10, CMake, FFGL 2.1 (SDK vendored as a submodule). macOS
builds are universal (arm64 + x86_64); Windows needs GLEW via vcpkg.

    git clone --recursive https://github.com/stoatworks-labs/containment
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build
    cmake --install build          # into Resolume's Extra Effects

## Building and testing

The offline harness renders the real plugin class without a host:

    ./build/cttest --out /tmp/frame.png --frames 300     a frame of the default look
    ./build/cttest --preset docs/green-orb.preset --out /tmp/orb.png
    ./build/cttest --briowu        the shock tube, both axes, two Details
    ./build/cttest --alfven        the Alfvén wave: speed, rotation, order
    ./build/cttest --conserve      mass and energy with Walls
    ./build/cttest --divb          div B on a turbulent run
    ./build/cttest --balance       the diamagnetic bubble
    ./build/cttest --rt            Rayleigh–Taylor growth, three cases
    ./build/cttest --cusp          the leaks at the cusp angles, and following the coils
    ./build/cttest --frozen        Bz/rho carried with the fluid
    ./build/cttest --quench        the fireball's front and the coils' decay
    ./build/cttest --resist        diffusion on L^2/eta
    ./build/cttest --floors        rare, and needed
    ./build/cttest --still         Mix 0 is the identity
    ./build/cttest --glow          the glare makes no light
    ./build/cttest --state         the host's GL state comes back
    ./build/cttest --repeats       two and three draws an instant are one draw's picture
    ./build/cttest --clock --diag  the clock from Resolume-like draws; the log folder
    ./build/cttest --audio         no time passed, no audio moved (no GL)
    ./build/cttest --repeat 3 ...  any render or film, every instant drawn 3 times
    ./build/cttest --mutation      the harness drives the shipped shader
    ./build/cttest --open          the boundary: the echo leaves, the long run holds
    ./build/cttest --offline       the checks that need no GL (names, presets, reference, coils, audio)
    ./build/cttest --negative      every check above, against a wrong model
    ./build/cttest --bench         720p through 4K, every Detail
    python3 tools/sweep.py         no control is silently dead
    tools/verify.sh                all of it

Filming uses the fleet's frame format and cue sheets:

    ./build/cttest --film 780 --size 1280x720 --preset docs/green-orb.preset \
      --script docs/demo.cues | ffmpeg -f rawvideo -pix_fmt rgba -s 1280x720 -r 60 -i - demo.mp4

<!-- attributions:start -->
This project is built on other people's work — see [ATTRIBUTIONS.md](ATTRIBUTIONS.md).
<!-- attributions:end -->

## Licence

MIT.

The numerics and the physics are textbook: ideal MHD, MUSCL–Hancock, Miyoshi
and Kusano's HLLD, Dedner's GLM cleaning, the dual-energy switch, the
magnetic Rayleigh–Taylor dispersion relation, and the multipole field of line
currents. Nothing's copied from anyone's source.
