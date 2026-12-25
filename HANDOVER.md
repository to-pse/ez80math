# ez80math 0.1.10

The [consumer archive](BUILD.md#consumer-build) selects projection D,
Q14 B, MUL16 C, all three fused operations and Signed12. These seven
entries use five objects in order: `project_d.o`, `q14.o`, `mul16_c.o`,
`fused_asm.o`, `project_signed12.o`. Use [public/ez80math.h](public/ez80math.h)
for the version and API. Earlier candidates and the additional declarations
in [include/ez80math.h](include/ez80math.h) belong to the test program.
`src/main.c`, `src/fused_test.c` and `src/signed12_test.c` drive the tests.

Expected counts: 1,038,366 core and boundary tuples, 131,072 fused tuples
and 102,379 Signed12 vectors, plus distribution checks. Historical emulator
results in [BASELINE.md](docs/BASELINE.md) predate the current archive.
The 0.1.7 emulator run passed 1,179,438 tuples before Signed12 was added.

The consolidated 0.1.10 import passed host checks (1,281,817 vectors
plus distribution checks), target compilation and a seven-entry consumer
link. Two clean archive builds with agondev 0.23 produced the same
5,196-byte `lib/libez80math.a`, SHA-256
`984336cd765d4022dff2cfda998a43902003a6f2e69eede61ec59d5fedd21656`.

**Pending target validation:** run `RUNBIN /ez80math.bin all test` on the
current build and record the target, toolchain, revision and result.
Check the compiled caller against the archive separately. AGONZONE uses
four members, so its execution does not cover the fused entries. See
[tests](BUILD.md#tests) and the [observed ABI](docs/ABI.md).
