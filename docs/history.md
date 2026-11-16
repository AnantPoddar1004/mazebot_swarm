# Demo provenance and cleanup history

The course repository `CS346_Labs/s25-finalproject-mazebot_swarm` retains the
original development history. Its June 10, 2025 commit `31c6610` is titled
`working demo`. All 55 files in its controller and three numbered robot folders
match the personal repository's original `21ea028` commit exactly.

| Original commit | Recorded milestone |
| --- | --- |
| `6044f4e` | Working line following |
| `385cbe8` | Robot transmitting to control center |
| `5db63eb` | Disabled sonar to fix skipped intersections |
| `cbefa8d` | Separate robot firmware folders |
| `7385dac` | U-turns complete |
| `d7dc426` | Half-turn fix |
| `abd85e8` | Button handling |
| `31c6610` | Working demo |

Saved `.hex`, `.elf`, and `.bin` outputs dated June 10 exist locally for the
controller and robots 0 and 1. No `_build` folder was found for robot 2.
Dependency files reference Arm GNU Toolchain 14.2.1 on macOS. These artifacts
show compilation occurred, but do not establish which binaries were flashed.

The original per-app Makefiles and OpenOCD programming rules support `make` and
`make flash` from each app folder. The documented serial baud rate is 38400.
The root shortcuts wrap this workflow; they do not replace the embedded build
system. Folder renames change generated binary names, not navigation behavior.

The personal repository retains its original snapshot and separate cleanup
commits for unused components, example relocation, build helpers, documentation,
and MazeBot naming. These are cleanup revisions, not reconstructed historical
versions. The course repository is left unchanged.

Use `git log --oneline` to inspect cleanup revisions and `git show <commit>` to
review a revision. Useful solver and hardware experiments remain in
[software/examples](../software/examples), outside the default firmware build.
