# Porting the RG DS Plus changes

## Start with your own BananaOS setup

The target is **RG DS Plus, RK3568**. Do not apply this to a regular RG DS. Use [BananaOS's original instructions](https://github.com/Bananalinux/BananaLinux) to set up or recover the device. This kit does not create an update, reproduce the exact firmware, or replace someone else's OS. For one feature on a newer revision, start below at “Choose a feature.”

For the matching patch, prepare **disposable upstream source** with these checkout names and pinned commits. Check out each commit directly (not the default branch):

| Location relative to work root | Upstream revision |
|---|---|
| `os/` | [BananaLinux v0.6.0.1](https://github.com/Bananalinux/BananaLinux/tree/26cd684dece12c90ddc5c71165a98c95085d9d6b) |
| `bf/` | [BananaFront](https://github.com/Bananalinux/BananaFront/tree/1e087ab262b0eacf093eb20a7061b620ce7d7e43) |
| `ds/` | [SuperDrastic (BananaDS)](https://github.com/Bananalinux/SuperDrastic/tree/b735f96b3acf8bfaba12004c7a7d53a3e95d5355) |
| `ds/melonds/` | [melonDS](https://github.com/melonDS-emu/melonDS/tree/906e9ebb27da8c6a715cd7abab4abfe8a8d29427) |

Use sources you supply, not firmware. The common work root is not itself a Git checkout. If starting from raw upstream checkouts, follow the same stock patch order as BananaOS with GNU patch from the work root. Do not repeat this step if using sources already prepared by Buildroot. The three BananaOS patches at the pinned tag are 0002, 0010 and 0011; its BananaFront has no stock patch set here.

```sh
set -eu
export LC_ALL=C
for p in os/buildroot/patches/bananads/*.patch; do
  patch --batch --forward --fuzz=0 -d ds -p1 < "$p"
done
for p in ds/bananads/patches/melonds/*.patch; do
  patch --batch --forward --fuzz=0 -d ds/melonds -p1 < "$p"
done
```

From the work root, set `KIT` to the absolute path to this repo. The four diffs are separated by component for reading; some depend on each other. Run this in a disposable shell so a failed check stops before the header copy:

```sh
set -eu
set -- "$KIT/patches/banana-ui.patch" "$KIT/patches/session.patch" \
  "$KIT/patches/banana-ds.patch" "$KIT/patches/banana-front.patch"
git apply --check "$@"
git apply "$@"
for dir in ds/bananads/src bf/src; do cp os/ui/pause/gallery_*.h "$dir/"; done
```

If preflight fails, stop. Inspect the version and existing changes; use the map below for a forward port, not a forced patch. Discard the disposable source copy to undo the changes. The intended scope is UI, session and emulator source, not updates, partitioning or board firmware.

## Choose a feature

- **Home tile:** `Library::rememberDs` in `os/ui/src/library.cpp` stores one relative DS library key atomically. A marker is not a command or a path to run; the existing library must resolve it. Check `gameReturnedNormally` in `launch.h`. A failure or signal must leave the old tile alone. Connect the entry in `layout.cpp` and preserve the normal folder list and launches. Don't add history or seed a game at first boot.
- **Slot 1:** `SlotOne::take` in `os/ui/src/slot1.h`, the existing launch/save helpers and the BananaDS startup must agree. Check save-name ambiguity and availability before resuming. No Slot 1 or an eligible archive can use ordinary launch; an invalid state or duplicate save name must not bypass the guard. If the target lacks the full chain, port the tile with normal launch and leave state handling alone until the entire path is tested. Library A stays normal; Library L3 is the protected manual action on the reference UI.
- **Home cover:** Optional. In your own theme, reuse the existing library box renderer only when `=!lib && sys.id == 'last-ds' && sys.resumeBox != ''`. Read cover art from `=sys.resumeBox` and keep the title and other folders on their current paths. Respect the existing theme lookup order. This requires the Home-source changes that supply those fields; use your existing theme and art, not a new asset pack.
- **Pause and screen handoff:** Shared inputs, target rate and save notices live in `os/ui/pause`, `bf/src` and `ds/bananads/src`. For display changes follow the KMS queues and restore paths in `os/ui/src/kms.cpp`, `bananads/src/kmsframes.h` and the emulator callers. Black during a handoff is acceptable; old panels resurfacing is not. The daemon changes support those transitions; keep the target's normal power policy and hardware support.

## Check without a card

From the prepared, patched work root, run these focused C++17 tests in an isolated Linux environment. They do not need ROMs or a firmware image:

```sh
set -eu
out=$(mktemp -d)
trap 'rm -r "$out"' EXIT
for test in launch civil-clock time-zones; do
  c++ -std=c++17 -Ios/ui/src "os/ui/tests/$test-test.cpp" -o "$out/$test"
  "$out/$test"
done
c++ -std=c++17 -Ids/bananads/src ds/bananads/tests/kmsframes_test.cpp -o "$out/frames"
"$out/frames"
c++ -std=c++17 -Ids/bananads/src "$KIT/checks/rate-test.cpp" -o "$out/rate"
"$out/rate"
```

On the pinned public sources, patch replay and all five checks passed, as did syntax checks of the changed launcher entry points and daemon. These checks do not build an update, boot an OS or test a handheld. For a handheld follow-up on a spare setup, use expendable progress: no state vs an invalid state, duplicate save names, normal vs interrupted DS exit, a non-DS exit, Home and folders, both screens through pause/wake, and shutdown. A system slot switch does not restore shared saves. Do not make firmware changes just to try a theme or Home tile.
