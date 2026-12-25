# Historical emulator measurements

These results cover 0.1.0 through 0.1.6. For the selected 0.1.10
archive and outstanding target checks, see [HANDOVER.md](../HANDOVER.md).

## 0.1.0 emulator baseline (user session)
4096 calls, -O2; reported ticks ref/C: project 32/18, q14 30/16, mul16 12/12. PASS 4624 vectors. Timer frequency not verified. 0.1.1 uses 65536 calls (16x); checksums wrap modulo 2^32. Host timings not comparable. Original benchmark dataset retained; additional synthetic distributions are not actual AGONZONE traces.

## 0.1.1 emulator measurement
Fab Agon Emulator 1.3.0-beta1, 65536 calls, -O2. PASS 4624.

| Dataset | ref | C | ASM A | checksum |
|---|---:|---:|---:|---:|
| standard | 494 | 286 | 262 | 525842944 |
| uniform | 500 | 288 | 264 | 217600 |
| small z | 490 | 288 | 264 | 3167972352 |
| large z | 500 | 288 | 264 | 136704 |

Q14 ref/C 478/274, checksum 3775510016; MUL16 188/188, checksum 1439771648. Raw MOS ticks, single run; hardware pending.

## 0.1.2 emulator results (Fab Agon 1.3.0-beta1)
65536 calls, MOS ticks, single run; 4624 original and 57840 boundary vectors passed.

| Dataset | Ref | C | A | B | C ASM | Checksum |
|---|---:|---:|---:|---:|---:|---:|
| Standard | 492 | 288 | 264 | 230 | 212 | 525842944 |
| Uniform | 500 | 288 | 264 | 228 | 106 | 217600 |
| Small Z | 490 | 288 | 264 | 232 | 242 | 3167972352 |
| Large Z | 500 | 288 | 262 | 230 | 102 | 136704 |

Q14 ref/C 476/276; MUL16 ref/C 188/188. Hardware validation pending.

## 0.1.3 emulator (65536 calls)
Standard ref/C/A/B/C-ASM/D: 500/294/270/238/220/180 ticks.
Uniform: 508/294/270/236/112/108.
Small Z: 496/294/270/238/250/202.
Large Z: 506/294/270/234/110/108.
Q14 ref/C: 476/274; MUL16 ref/C: 192/192. All 74029 vectors passed. D: 426 bytes. Single run; hardware pending.

## 0.1.4 emulator (65536 calls)
Standard projection ref/C/A/B/C-ASM/D: 496/290/268/234/216/176 ticks.
Q14 ref/C/A/B: standard 472/270/84/80; positive 456/272/78/74; negative 482/270/86/84; exact multiples 470/272/82/78.
MUL16 ref/C: 186/188. All 860461 vectors passed. Q14 B: 61 bytes. Single run; hardware pending.

0.1.5 emulator MUL16 ticks (ref/C/A/B): ++ 188/188/134/134; -+ 186/188/142/136; +- 188/186/142/136; -- 188/188/138/140. Standard B 134. Earlier lines scrolled off.

## 0.1.6 emulator MUL16 (65536 calls)
| Dataset | Ref | C | A | B | ASM C |
|---|---:|---:|---:|---:|---:|
| std |188|188|138|134|120|
| ++ |186|188|136|134|118|
| -+ |186|188|142|138|120|
| +- |188|186|142|136|122|
| -- |188|188|138|138|124|
All 1038366 core/boundary vectors passed per final summary.
