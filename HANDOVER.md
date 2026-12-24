# ez80math 0.1.10

The archive selects projection D, Q14 B, MUL16 C, all three fused
operations and Signed12. Earlier candidates remain in the test program.
`src/main.c`, `src/fused_test.c` and `src/signed12_test.c` drive the tests.

Expected counts: 1,038,366 core and boundary tuples, 131,072 fused tuples
and 102,379 Signed12 vectors, plus distribution checks. Historical emulator
results in [BASELINE.md](docs/BASELINE.md) predate the current archive.
The 0.1.7 emulator run passed 1,179,438 tuples before Signed12 was added.

Host checks, target builds and a seven-entry consumer link passed with
the current sources. Target execution of this build remains to be verified.
See [BUILD.md](BUILD.md) and [ABI.md](docs/ABI.md).
