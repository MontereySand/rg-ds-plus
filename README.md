# RG DS Plus customizations for BananaOS

Unofficial changes for the **Anbernic RG DS Plus (RK3568)**, based on [BananaOS](https://github.com/Bananalinux/BananaLinux) by JorreFog and contributors. You need a working BananaOS setup already. This kit does not target the regular RG DS (RK3566). Follow BananaOS's own setup instructions for the base system.

These are source changes from the Update 24 work, not the private Update 24 firmware package. See [Porting and checks](PORTING.md) for the matching public source pins, affected components and safe tests. Both screens, launchers and save handling matter; a theme alone cannot implement all of this.

| Change | Where to look | What to check |
|---|---|---|
| Home shows the last DS title that exited normally | [Banana UI](patches/banana-ui.patch): `library.cpp`, `launch.h`, `layout.cpp` | First run has no seeded title. A normal DS exit can update Home; errors, signals and non-DS exits cannot. The ordinary folders remain. |
| Home A can use protected manual slot 1 | [Banana UI](patches/banana-ui.patch), [session](patches/session.patch) and [BananaDS](patches/banana-ds.patch): `SlotOne::take`, launch helpers, emulator startup | No slot goes through ordinary launch; invalid or ambiguous saves must not be loaded or overwritten. Library A stays ordinary launch; Library L3 keeps the protected action. |
| Shared pause controls and rate/save feedback | [Banana UI](patches/banana-ui.patch), [BananaDS](patches/banana-ds.patch), [BananaFront](patches/banana-front.patch) | The real rate is shown separately from its target; save success is not shown for a failed write. |
| Cleaner transitions between launcher and game | [Banana UI](patches/banana-ui.patch), [BananaDS](patches/banana-ds.patch), [BananaFront](patches/banana-front.patch), [session](patches/session.patch) | Both screens may go briefly black on a handoff. Old menu or gameplay frames should not flash back. |

Choose one feature first. For the Home cover, reuse art from your own library and the existing box renderer in your theme. There is no cover pack, seeded title or personal theme in this repo.

**For an agent:** “Read AGENTS.md and PORTING.md. Port the last-DS Home tile to my BananaOS checkout without changing normal library launches. Reuse my theme and existing save guard if present; test clean exit versus interrupted exit off-card.”

No ROMs, BIOS, emulator executables, card images, firmware, real library art, settings backups, or saves are included. [Credits and licenses](NOTICE.md).
