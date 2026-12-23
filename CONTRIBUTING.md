# Contributing to FRIENDS

The project is currently an independent prototype. Before contributing, check the project's [license status](LICENSE_STATUS.md) and coordinate with the repository owner.

## Report a bug

Include the game build, your operating system and GPU, the chapter and objective, steps to reproduce, expected and observed behaviour, and a screenshot or clip if available. Indicate whether a new game or an existing local save was used. Do not include private data or upload personal save files without checking their contents.

## Develop locally

1. Create a branch in a local copy of the repository.
2. Read [the development guide](docs/DEVELOPMENT.md).
3. Keep changes focused and preserve compatibility between generated runtime data and the source header that describes it.
4. Run `bash tools/smoke.sh` and the appropriate checks in `src/`. Describe any untested behaviour.
5. Keep generated executables, runtime archives, logs and local saves outside Git history. Keep controlled input textures and checked-in generated headers with the source.
6. Open a pull request with a description, the tests you ran, and real before-and-after captures for graphics changes.

Use original assets or materials with suitable permissions. Record relevant dependency and asset attribution.
