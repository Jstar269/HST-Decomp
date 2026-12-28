# Roadmap

Where the project is heading. The figures are in [PROGRESS.md](PROGRESS.md), and [COMPLETION.md](COMPLETION.md) defines
what 100% means and every tier. This page replaces the tracking issue #2.

**Goal:** strict 100%. Both program files (`EBOOT.BIN` and the Sharing Version, `hstp_trans_main.prx`) and the four Sony
modules rebuild from source to the original bytes, still work when moved to another address, and have been reviewed by a
person.

## Where it stands (2026-12-28)

- **Functions.** What the progress report lists as not recovered is library code: 149 functions of `EBOOT.BIN` and 150
  of the Sharing Version, 149,064 bytes together (`not-yet-recovered` in
  [`objdiff-report.json`](objdiff-report.json)). All but five in each file lie in the library ranges of
  [`sdk-gcc4-units.json`](../data/sdk-gcc4-units.json), which GCC built. Most are in the 3D library.
- **Sources kept out of this repository.** Reconstructions of Sony's SDK and of the sound library match but are not
  published ([why](GUIDE.md#origin-classes-and-the-publish-filter)), so the public "Code matched" figure stops short of 100%.
- **Clean sources.** 1,859 sources still reach a field through a fixed-offset cast, and others carry a marked matching
  idiom (`python tools/hstclean.py --list offset-cast` and `--list match-pending`).
- **Review.** No source has been reviewed by a person, so the strict figure is 0.0%.

## Next stages

1. **The last functions**, in the GCC-built libraries. The same library code often lies in
   [LittleBigPlanet](https://github.com/Jstar269/lbp-psp-decomp) too, so one solution can close it in both games
   ([SDK fingerprint catalogue](GUIDE.md#sdk-fingerprint-catalogue)).
2. **Clean sources:** typed structs instead of fixed-offset casts, natural code instead of matching idioms, and one
   declaration for each symbol.
3. **Data as source:** the data tables ([DATA-TABLES.md](DATA-TABLES.md)) and the BDL indexes
   ([BDL-INDEX-FORMAT.md](BDL-INDEX-FORMAT.md)).
4. **The relocated build** running a documented scenario ([RELOCATION.md](RELOCATION.md)).
5. **Names and review** by a person, source by source (`tools/hstreview.py`).
6. **Nakagawa Recomp:** feed what is learned back into [Nakagawa Recomp](https://github.com/Jstar269/nakagawa-recomp)
   ([PORTING.md](PORTING.md)).
