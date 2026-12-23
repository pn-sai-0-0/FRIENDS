# FRIENDS / Sunday at Eight

The Windows program is already compiled. Run FRIENDS.exe from the parent directory. The source here is optional. This is a standalone C and desktop OpenGL game. The city is an authored approximation and the three destinations use interiors and short case stories. The full 24-hour world, production art and complete city simulation remain outside this build. The fictional head textures originated from AI-generated portraits. The game renders its 3D scenes in real time.

## Developer checks

Use a copy of the folder for development. From src on Linux, run bash build.sh to rebuild the Windows binary with GCC, Python and GNU ld with i386pep support. The generated assets.h and shaders.h are present. Bash regress.sh regenerates the shaders, builds the Windows binary and runs the tests, including the mocked Windows host using EGL. The hardware, Windows sound APIs and desktop integration need separate Windows verification. The test binaries are Linux programs.

Use bash sanitize.sh to run address and undefined-behaviour checks. After regression, EGL_PLATFORM=surfaceless ./framecheck g h renders the guided story at 1920 by 1080 and writes PPM files. The game reads ../Beach.dat.

The Python generators use Pillow, FontTools and system fonts including DejaVu and Noto Sans Tamil. Caveat is optional. Rebuilding all geometry and lighting with python make.py also requires g++, OpenMP, ample RAM and the included material inputs. It writes ../Beach.dat and assets.h. Use python shade.py and bash build.sh afterward. The sky cache regenerates from the C++ code. ledger.py defines the bound register, the two alternate inscriptions and their vector lettering. guide.h builds walkable paths. film.h and opening_lens.h direct the story cameras. The game uses local save format 0x5150534.
