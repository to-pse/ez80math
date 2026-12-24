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

Pin a submodule revision or copy a complete source snapshot. Run
`make -C third_party/ez80math lib` before linking. For example:

```make
EZM := third_party/ez80math
CFLAGS += -I$(EZM)/public
# Link order: application objects, then $(EZM)/lib/libez80math.a
```

Alternatively use `-Lthird_party/ez80math/lib -lez80math` after objects.
Use only `public/` for the consumer include path. Rebuild from source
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
