# Publish on GitHub

Suggested repository name

```text
friends-sunday-at-eight
```

Suggested description

```text
A 3D narrative adventure set in India, following three friends through college, separate lives and a reunion. Built with C and a custom OpenGL engine.
```

Suggested topics: `game-development`, `3d-game`, `narrative-game`, `opengl`, `glsl`, `c`, `windows`, `indie-game`, `story-driven`, `india`.

## Create and push the source repository

Extract the GitHub source package. Open PowerShell in the friends-sunday-at-eight folder (the folder containing README.md). Create an empty repository under your GitHub account with the suggested name or your preferred name. Choose visibility yourself. A private repository is appropriate while deciding asset and source licensing. If publishing publicly, review the license status and relevant permissions.

For a new empty remote, run:

```powershell
git init -b main
git add .
git status
git commit -m "Initial FRIENDS Sunday at Eight playable prototype"
git remote add origin https://github.com/YOUR_USERNAME/friends-sunday-at-eight.git
git push -u origin main
```

Replace YOUR_USERNAME with your own GitHub username. If Git asks for an identity, set your own name and email for the local repository with `git config user.name` and `git config user.email`. Authenticate with your own GitHub account as prompted.

If an existing repository already has commits or a README, clone that repository first and copy the contents of the extracted package into the clone. Review conflicts before committing. Do not force-push over existing history.

## Publish the playable game

1. In the GitHub repository, create a release and choose your version tag (suggestion: v0.8.0).
2. Use the title **FRIENDS — Sunday at Eight | Windows Playable Episode**.
3. Copy the release summary from [RELEASE.md](RELEASE.md).
4. Attach the original `FRIENDS_Sunday_at_Eight_Windows_x64.zip` as the playable downloadable asset.
5. Publish the release with the visibility and licensing you intend.

The source package is the Git repository. Keep the ready-to-play ZIP as a release attachment. Beach.dat and FRIENDS.exe should remain outside the committed source history. There is no need to check the 195 MiB game data file into the repository.
