# ez80math 0.1.10

Integer projection and fixed-point arithmetic for eZ80 ADL. Build from
source with agondev 0.23: `make lib`. Include `<ez80math.h>` from `public/`
and link `lib/libez80math.a` after the calling objects. See the
[consumer build](BUILD.md#consumer-build) for source pins and integration.

## API

[public/ez80math.h](public/ez80math.h) defines `EZ80MATH_VERSION` and the
seven C entry points. The same-named [private header](include/ez80math.h)
includes the public one and adds references, experimental variants and
test wrappers for the standalone executable. Do not select `include/`
in an application. Signed division truncates toward zero.

| Function | Result | Inputs |
|---|---|---|
| `ezm_project(m, z)` | floor(m × 256 / z) | unsigned 16-bit m, 16 ≤ z ≤ 0xffffff |
| `ezm_project_signed12(v, z)` | v × 256 / z | native int −1023…1023, unsigned int z 128…0xffffff |
| `ezm_q14(x)` | x / 16384 | signed 32-bit x |
| `ezm_mul16(a, b)` | a × b | signed 16-bit operands |
| `ezm_mul_q14(a, b)` | ab / 16384 | signed 16-bit operands |
| `ezm_madd_q14(a, b, c, d)` | (ab + cd) / 16384 | signed 16-bit operands |
| `ezm_msub_q14(a, b, c, d)` | (ab − cd) / 16384 | signed 16-bit operands |

Check projection bounds **before narrowing**. Neither path checks inputs.
Outside Signed12, use `ezm_project` on the magnitude and restore the sign
if its bounds hold; otherwise use a wider calculation in the caller.
Fused operations scale only once. Four −32768 inputs to `ezm_madd_q14`
produce +131072.

## Validation

See [BUILD.md](BUILD.md#tests) for the separate host, target and archive
checks and [HANDOVER.md](HANDOVER.md) for their status. The
[emulator measurements](docs/BASELINE.md) cover earlier versions.

## License

Copyright (C) 2026 Tobias Erichsen. [MIT](LICENSE), including Signed12.
Retain the copyright and permission notices, including the
[Signed12 notice](docs/LICENSE-SIGNED12.txt), with copies or substantial
portions, including static library distributions.
