# Observed calling convention

agondev 0.23, Clang 15.0.7, `-O2`, ADL=1. These observations describe
the tested toolchain, not a cross-project binary compatibility guarantee.

The return address occupies three bytes. The 16-bit operands occupy
three-byte slots at SP+3, +6, +9 and +12 as applicable. General projection
reads the magnitude at SP+3 and the low 24 bits of `uint32_t z` at SP+6.
Signed12 instead takes two native 24-bit values and returns HL. The other
functions return 32 bits in E:HL (E high). Assembly treats IY as scratch
and leaves IX untouched. Full register preservation rules are unverified.

Historical projection A uses the SDK's `__idivu` in the test executable.
The archive selects D and has no external runtime references.
