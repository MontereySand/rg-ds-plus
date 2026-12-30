# Porting for RG DS Plus

Read [README.md](README.md) and [PORTING.md](PORTING.md) first. Confirm `rgds-plus` (RK3568) and the reader's BananaOS, BananaDS and BananaFront versions. Reuse behavior upstream already implements; don't replace stock installers, themes, display defaults or power policy to bring over a UI change.

- Pick one feature and map all of its callbacks first. For Home, resolve a relative title key through the current library, never as a command or filesystem path. Change it only after a normal DS exit, with no tracking beyond that one key.
- Keep Library A and L3 semantics. If the target lacks the full slot-1 save-protection chain, port the tile with ordinary launch first. Never bypass validation or guess save compatibility.
- Use a disposable checkout, synthetic fixtures and patch preflight. Test both screen transitions for display edits. Stop on a preflight conflict and port the code, rather than forcing a patch. Do not access attached media, fetch proprietary files, or use personal libraries or progress.
- Report what you rebuilt and tested separately from what requires a handheld. Stop at a tested source change; don't flash, install or push for the reader.
