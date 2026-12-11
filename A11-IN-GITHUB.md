# A11 is paused and kept in GitHub

A11 is **not** the current target. The Linux player is. A11 remains retrievable
from GitHub for later.

## What was removed, and from where

- **Phone (requested):** A11 runtime removed on 2026-12-11:
  `system/a11`, `/accounts/devuser/a11art`, the three `a11art*.tar` files, and
  `/var/log/a11artprobe.core`. No A11 processes remain. The stock 4.3 player
  is still running and its `system/bin/init` matches the pre-A11 backup.
  The pre-A11 stock backup is kept at
  `/var/rootdata/stock_player_backup_20261206.tar`.
- **Local working tree:** A11 files are omitted to save space. The deletions
  are **unstaged** on purpose. Do not commit them together with Linux work.

## Where A11 lives

- Remote: `https://github.com/stanw47/Blackberry-Passport-Research.git`
- Branch: `main`
- Verified: local `main` and `origin/main` are both at `f146578`; the A11
  commits (including `5f67760`, `fc55ad9`) are on `origin/main`.
- Tracked A11: `tools/a11-player` — 309 files, 45.7 MiB; A11 notes are
  tracked too. These are in GitHub and recoverable.

## What is not in GitHub

The **10.2 GiB of untracked A11 build artifacts** under `tools/a11-player`
were deleted locally to free space. They were never tracked and are not in
GitHub. Only the tracked source/notes are recoverable. If those large
artifacts are needed later, they must come from another backup (for example
the A11 build area on another disk).

## Retrieval later

```sh
git restore --source=origin/main -- tools/a11-player
git restore --source=origin/main -- 'notes/a11-*'
git restore --source=origin/main -- notes/ACTUAL-GOAL.md \
    notes/player-architecture-map.md notes/post-reflash-container-runbook.md \
    notes/runtime-full-map.md notes/session101-unsigned-player-method.md \
    notes/session102-permanent-root.md notes/session103-battery-and-cutover.md \
    notes/session100-a11-player-first-frame.md notes/session104-a11-real-app.md \
    notes/session106-a11-real-binder.md notes/session107-a11-player-durable.md \
    notes/session107-a11-player-proof.md notes/session109-a11-container.md \
    notes/session38-a11-chain-runs-on-passport.md \
    notes/session39-a11-chain-debug-on-passport.md \
    notes/session51-a11-chain-runs-on-device.md \
    notes/session54-app-launch-capability-model-and-a11probe.md \
    notes/session54-wip-a11probe-valid-bar.md notes/session78-a11-image-and-abi.md \
    notes/session81-a11-boot-image-on-qnx.md notes/session82-a11-zygote-on-qnx.md \
    notes/session83-a11-system-server-fork-on-qnx.md \
    notes/session84-a11-packed-relocs-and-androidfw-on-qnx.md \
    notes/session85-a11-relr-conversion-and-runtime-limit.md \
    notes/session86-a11-loader-limit-and-device-loss.md \
    notes/session87-a11-system-server-resources-and-binder.md \
    notes/session88-a11-starts-bootstrap-services.md \
    notes/session89-a11-bootstrap-beyond-watchdog.md \
    notes/session89b-a11-installd-aidl-and-display.md \
    notes/session89c-a11-fake-display-and-packagemanager.md \
    notes/session89d-a11-it-state-fix.md notes/session89e-a11-packagemanager-and-art-races.md \
    notes/session89f-a11-madvise-zeroing-and-binder.md \
    notes/session89g-a11-into-windowmanager.md \
    notes/session90-a11-apex-emulation-and-zygote-socket.md \
    notes/session91-a11-app-child-and-memory-wall.md \
    notes/session92-a11-default-runtime-and-touch.md \
    notes/session96-a11-qnx-isolation-failure.md notes/session98-a11-display-first-light.md
```

Or browse the GitHub commit history and restore a single path.

## Commit rule while Linux work is active

Stage Linux paths explicitly, for example:

```sh
git add tools/linux-player notes/linux-player-plan-2026-12-11.md LINUX-PLAYER.md
git commit -m "linux player: ..."
```

Do **not** use `git add -A` / `git commit -a` until A11 is restored or you
intend to remove it from GitHub.
