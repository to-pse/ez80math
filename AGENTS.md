# Working on ez80math

- Treat `src/`, `tools/gen-lib.py` and the Makefile as build inputs. Never edit
  generated assembly or commit build outputs.
- Keep consumer declarations in `public/ez80math.h`. `include/ez80math.h`
  extends it for tests only. Preserve ADL argument widths and return registers.
- Keep independent references, boundary sweeps and deterministic inputs intact.
  Run the relevant checks in [BUILD.md](BUILD.md). Distinguish model, link and
  target execution results.
- Keep source snapshots self-contained and retain both MIT notices.
