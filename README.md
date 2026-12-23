# FRIENDS — Sunday at Eight

**Three friends. Three cities. One promise.**

![Beach Road gameplay](docs/screenshots/beach-road.png)

FRIENDS — Sunday at Eight is an original, single-player 3D narrative adventure set in contemporary India. Follow Rohit, Amal and Gopal as they leave college, take jobs in different cities, and discover what it takes to keep their friendship alive. Explore a Chennai-inspired coastal neighbourhood, make choices, drive vehicles, meet the people around you and experience the story through playable scenes and in-engine cinematics.

The game runs as a standalone Windows x64 application, built with C and a custom OpenGL renderer.

**Project status:** Playable short-story prototype · December 2026

## Play the game

1. Obtain the published Windows release archive, `FRIENDS_Sunday_at_Eight_Windows_x64.zip`, from the repository's Releases section once uploaded.
2. Extract the entire archive to a writable folder.
3. Open `FRIENDS.exe` and press **Enter**.

Keep `Beach.dat` beside the executable. No Unreal Editor, game launcher, installer or internet connection is required for play. Use a desktop GPU driver supporting OpenGL 3.3. The game saves locally and offers subtitles, with speech through Windows system voices when available.

See the [player guide](docs/START_HERE.txt) for controls and tips. The [chapter walkthrough](docs/STORY_HELP.txt) contains story spoilers.

## What you can play

| System | Available in this build |
| --- | --- |
| Story | Five chapters, three linked character stories, cinematic dialogue, timed objectives and two ending choices |
| World | Authored Chennai-inspired district with fourteen shops, coastal streets and separate airport, lodging and workplace interiors |
| Characters | Three playable protagonists, pedestrians and shopkeepers, with different faces, outfits and articulated movement |
| Travel | Airport departure and arrival scenes, moving traffic and three drivable vehicles including an auto-rickshaw |
| Navigation | Local minimap, destination markers, walkable routes around fixed obstacles and a selectable map |
| Interaction | Conversations, shops, money, room selection, workplace choices and an optional photography assignment |
| Environment | Time of day, rain, heat, puddle effects and contact-based dirt and wetness |
| Activities | Play a 36-turn board game with property purchases, rent and dice rolls |
| Persistence | Local save and resume, a group phone, story journal and persistent story choices |

### A story about friendship

| Chapter | Premise |
| --- | --- |
| A borrowed board | Three school-age friends imagine their future around a board game. |
| One last evening | The friends have passed their exams and must prepare for separate journeys. |
| Gate eight | Their promises are tested as they leave Chennai. |
| Three first shifts | Play each friend's arrival and early workplace decisions. |
| Four cups of tea | Return to the original neighbourhood and resolve the promise they made. |

The story takes place across different periods of the characters' lives. Decisions about calls, expenses, work and the final dedication carry forward into later scenes.

## Screenshots

All screenshots below are frames rendered directly by the game.

| Map and navigation | The story journal |
| --- | --- |
| ![Interactive street map](docs/screenshots/navigation.png) | ![Chapter journal and choices](docs/screenshots/journal.png) |
| **The old ledger** | **The reunion** |
| ![In-engine ledger close-up](docs/screenshots/ledger.png) | ![Character dialogue scene](docs/screenshots/reunion.png) |

## Controls

| Key | Action |
| --- | --- |
| WASD / Mouse | Move / look |
| E | Interact and advance dialogue |
| Shift | Run |
| Space | Jump or climb, brake when driving |
| F | Enter or leave a parked vehicle |
| V | Switch first- and third-person views |
| M | Map and navigation |
| F2 | Story journal |
| P | Phone |
| 1 / 2 / 3 | Select a friend when the story permits |
| O | Open the board game |
| R / T | Cycle weather / advance the clock on the street |
| U | Step clear of an obstacle on foot |
| F8 / F11 | Render quality / display mode |
| Esc | Close panel or pause |

Press **F6** to restore hidden HUD prompts, and **H** to toggle the tips. Save progress before restarting the story.

## Technology and repository layout

| Technology | Role |
| --- | --- |
| C (C11) | Gameplay simulation, story state, collision, Windows host and renderer |
| OpenGL and GLSL | Real-time 3D rendering, material shaders, lighting and post-processing |
| Python | Asset generation, shader embedding and validation scripts |
| C++ / OpenMP | Offline sky and lighting calculations |
| GCC / GNU binutils | Compilation and Windows x64 executable linking |
| EGL / Mesa | Headless rendering and tests on Linux |

```text
friends-sunday-at-eight/
├── README.md
├── CHANGELOG.md
├── CONTRIBUTING.md
├── LICENSE_STATUS.md
├── src/
│   ├── win.c                Windows entry point and save storage
│   ├── sim.c                Shared game simulation
│   ├── journey.h            Story objectives and progression
│   ├── guide.h              Walkable navigation routes
│   ├── film.h               Cinematic cameras
│   ├── render.c / ui.c      Graphics and interface
│   ├── *.glsl               Shader source
│   ├── make.py / shade.py   Asset and shader generation
│   └── *_test.*             Game and rendering verification
├── docs/                   Guides, screenshots and project notes
├── tools/                  Release preparation and local smoke tests
└── .github/                CI workflow and issue templates
```

## Build from source

Development builds are prepared on x86-64 Linux using GCC and GNU binutils with the `i386pep` linker target. The release includes the prepared runtime assets. To use those assets with this source snapshot, obtain the corresponding Windows ZIP and run the following commands from the repository root.

```bash
python3 tools/prepare_release.py /path/to/FRIENDS_Sunday_at_Eight_Windows_x64.zip
cd src
python3 shade.py
bash build.sh
```

The resulting Windows executable and runtime data are placed in the repository root. The large generated runtime data file and executable are excluded from Git history. The required source texture inputs are included in `src/`.

To regenerate the geometry, shaders and baked lighting, see [development and build instructions](docs/DEVELOPMENT.md). Source-only navigation and save tests can be run without the release archive.

```bash
bash tools/smoke.sh
```

For a broader regression run with the matching prepared data in place, run `bash src/regress.sh` from the repository root.

## Verification and known limitations

The December 2026 release passed development checks on Linux covering all six orders of the three character stories, both ending choices, route geometry, traffic and rig geometry, contact effects, dialogue and save restoration. The Windows executable was cross-compiled, and its host code was exercised using a simulated Windows environment and real offscreen OpenGL. Native Windows launch, speech, GPU frame rates and long-session stability have yet to be verified on physical Windows hardware.

The current episode uses handcrafted local scenes, procedural geometry and fictional portrait textures. It remains an independent prototype with a much smaller scope than the planned 24-hour city simulation.

The next goals are richer character animation, more varied environment art, larger linked city areas, additional story chapters, improved traffic and pedestrian behaviour, and native Windows testing. See the [roadmap](docs/ROADMAP.md) for the distinction between current features and future development.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for development and bug-report guidelines. Use screenshots, reproduction steps and the relevant story chapter when reporting a problem.

## Credits and licensing

FRIENDS is an original game project developed with AI assistance. Fictional character portrait textures were generated for this project and the 3D game renders its geometry, materials and lighting live. See [credits and dependencies](docs/CREDITS.md) and [license status](LICENSE_STATUS.md). A distribution or open-source license has not yet been selected.

---

*Same table. Sunday. Eight.*
