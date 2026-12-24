# Fused Q14 operations (0.1.7)

Historical notes. The current archive uses fused assembly; see [handover](../HANDOVER.md).
All operands are signed 16-bit. Compute exact ab, ab+cd or ab-cd, then divide by 16384 with truncation toward zero. The only signed 32-bit sum overflow is +2147483648 (all operands -32768); return +131072 in that case. Difference always fits signed 32 bits. No saturation or wrapping semantics.

The assembly candidates inline the validated MUL16 C kernel once or twice. IY addresses the original argument slots (3,6,9,12); the second product uses a scratch slot below the saved first result. For subtraction compute cd first, then ab, subtract saved cd. Carry/borrow from the low 24-bit operation is propagated to the high byte across POP BC. Shared scaling tail packs E:HL into two stack slots and extracts Q14, correcting negative nonzero remainder. No runtime calls. This is a first fused candidate, not a fully register-only implementation. Target assembly and timing are pending.

Tests compare independent C reference (64-bit sum/difference), composed validated primitives, public API and candidate. 16^4 boundary tuples and 65536 deterministic random tuples; all three operations per tuple. Benchmark 65536 calls each, same 128 tuples for all implementations. Host models do not execute assembly. Existing benchmark data unchanged.

Keep raw numerators when later offsets must be added before rounding.
