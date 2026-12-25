# Building and using ez80math

Use GNU Make, Python 3 and agondev 0.23. Run from the source root:

```sh
export PATH="/opt/agondev-0.23/bin:$PATH"
make lib-clean
make lib
ez80-none-elf-ar t lib/libez80math.a
ez80-none-elf-nm -g lib/libez80math.a
sha256sum lib/libez80math.a
```

`make lib` also works on a fresh checkout. `tools/gen-lib.py` selects and
renames the assembly entries in `build-lib/`; Signed12 assembles directly.
`ez80-none-elf-as -march=ez80+full` uses the sources' ADL directives.
`ez80-none-elf-ar rcsD` creates a fresh indexed archive in fixed member
order with normalized metadata. Repeat the clean build with the same tools
and compare hashes. `lib-clean` only removes library outputs.

## Consumer build

Optimized AGONZONE builds use a writable `../ez80math` tree beside the
game, alongside `../agonvec` (`AGONVEC_DIR`) and `../agonruntime-addon`
(`AGONRUNTIME_ADDON_DIR`). Override `EZ80MATH_DIR` with an absolute path
for another location. AGONOIDS does not use this library. Neither of the
other two libraries is needed to build the math archive.

The consumer checks `EZ80MATH_VERSION` in [public/ez80math.h](public/ez80math.h)
for `0.1.10`. Pin the full Git commit ID of each required component in
the consumer build record and compare it with `git rev-parse HEAD` in
each clean checkout. The version alone cannot identify a revision.
For distribution, export the complete game and library trees separately
with `git archive` at the recorded commits. Supply their IDs, archive
hashes and agondev 0.23 settings with the build instructions. Keep both
[MIT notices](README.md#license) with the sources and library.

Unpack the trees as siblings. Run `make -C ../ez80math lib` before
linking, or invoke the same target from the game build. For example:

```make
EZ80MATH_DIR ?= ../ez80math
CFLAGS := -I$(EZ80MATH_DIR)/public $(CFLAGS)
LIBS += $(EZ80MATH_DIR)/lib/libez80math.a
```

Place the archive after the application objects in the link. Put `public/`
ahead of any older game-local header. The library's `include/ez80math.h`
is for the test executable only. Rebuild from source
when changing tools or snapshots. Check the [observed ABI](docs/ABI.md)
on the target. No startup code, engine, runtime add-on or tests are linked
into the archive.

## Tests

`make host-test` uses host `cc` with C11, `-O2 -Wall -Wextra -Werror
-fsanitize=undefined`. It checks C models against references and compares
checksums. Host timings do not represent target performance.

```sh
make clean
make V=
```

The default agondev target builds `bin/ez80math.bin`. It uses the SDK
makefile with `-O2` instead of `-Oz`, `-target ez80-none-elf`, `-DAGONDEV`,
`-Wa,-march=ez80+full`, `-mllvm -z80-gas-style` and
`-mllvm -z80-print-zero-offset`. Argument processing and exit handling
are enabled. `V=` shows the complete commands.

Copy the binary to the SD root and run `RUNBIN /ez80math.bin all test`.
Groups: `all`, `project`, `q14`, `mul16`, `fused`, `signed12`. Modes:
`test`, `bench`, `both` (defaults: `all both`). The target harness calls
candidate symbols and wrappers; check archive linkage separately in a consumer.
