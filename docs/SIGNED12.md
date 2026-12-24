# Signed12 (0.1.10)
Imported from AGONZONE 0.1.23 with Tobias Erichsen's authorization for MIT licensing. The assembly body is unchanged; only the exported symbol and SPDX identifier changed. No runtime source is included in this file. The [original Signed12 notice](LICENSE-SIGNED12.txt) remains in effect. The [MIT License](../LICENSE) covers all of ez80math.

`int ezm_project_signed12(int v, unsigned int z)` uses native 24-bit ADL arguments at SP+3 and SP+6 and returns HL. Preconditions: -1023 <= v <= 1023, 128 <= z <= 0xffffff. Exact truncation toward zero of v*256/z. No range checks. Validate full-width values before narrowing. On hosts int is normally 32 bits; the test model is not a production host library. IX untouched; IY scratch as in existing observed ABI; target ABI validation pending.

Run `RUNBIN /ez80math.bin signed12 test` for 102379 vectors: all v at 15 selected depths, quotient-zero transitions and deterministic random values. The host checks a restoring division model against the reference, generic wrapper and native division.
