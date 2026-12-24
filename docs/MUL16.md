# MUL16 experiments

Historical notes through 0.1.6. The current archive uses C (the third assembly variant); see [handover](../HANDOVER.md).
For unsigned 16-bit operands split into low and high bytes, compute p00=aL*bL, T=(p00>>8)+aL*bH+aH*bL, H=aH*bH+(T>>8). Product bytes are p00 low, T low, H low, H high. T fits 17 bits, H fits 16 bits. Each MLT uses a zero-initialized BC upper byte. Scratch at IY-3/-6 stores operands, -9 stores p00, -12 stores T. IY references original SP; restore SP before return. IX untouched. Return E:HL.

A forms 16-bit magnitudes (including 0x8000 for INT16_MIN), then negates the packed 32-bit product when signs differ. B treats operands as unsigned and subtracts the opposite unsigned operand from H for each negative input; only low 16 bits of H matter. No runtime calls. Separate implementations for direct timing.

Host models validate arithmetic, not target instruction execution. Boundary sweep samples every 17th bit pattern against 23 special operands in both orders, plus all 23x23 combinations. Four new deterministic sign-quadrant benchmarks; existing RNG sequence unchanged. All timings include harness overhead. Repeat on Console8 before release.

## ASM C (0.1.6)
Keep p00 in DE; accumulate cross products and carry in HL, using BC. Push the 24-bit cross sum once; form high word in HL and correct modulo 65536. Repack the scratch slot into the low 24 return bits and pop HL, with E holding the high byte. Three bytes scratch, no runtime calls. Host model tested; actual instructions pending target validation.
