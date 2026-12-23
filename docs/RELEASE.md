# December 2026 Windows release

**FRIENDS — Sunday at Eight**

Use the game archive `FRIENDS_Sunday_at_Eight_Windows_x64.zip`. Source and asset-generation inputs are tracked in Git, and the ready-to-play archive is intended as a downloadable Release asset.

## Runtime files

| File | Bytes | SHA-256 |
| --- | ---: | --- |
| FRIENDS.exe | 346112 | `4e2c24dc115e5bcb47051822dc21fdf6c48beda8ee25c8c6bb066dabc774f493` |
| Beach.dat | 204594984 | `04888630bc912352e683eb8f6ae16908a4d2b5f0ba494561bcf3571bc6e801a4` |

The game archive contains both files, the player guide, story help, source and a per-file checksum manifest. The Windows executable targets x64 and needs a compatible OpenGL driver. The story is a standalone short episode.

## Release notes

The five-chapter story follows three friends across their final semester, separate jobs and reunion. This build adds guided navigation, an interactive journal, enhanced character and vehicle detail, and a playable final chapter with a dedication and ending choice.

The release was cross-built on Linux and exercised in a simulated Windows host with actual offscreen rendering. Direct Windows hardware tests and performance profiling remain outstanding.

Suggested first tag for this repository: `v0.8.0` (a proposed repository tag for the existing build, not a new executable version).
