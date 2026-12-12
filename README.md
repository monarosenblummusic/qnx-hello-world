# QNX 8.0 Hello-World Toolchain Proof

A minimal end-to-end proof that the QNX Software Development Platform (SDP) 8.0
toolchain works: a small C program is compiled with the QNX `qcc` compiler,
packaged into a bootable QNX OS image with `mkifs`, and booted on real
QNX Neutrino 8.0 under QEMU, where it runs and prints its greeting together
with the live `uname` data of the running system.

This project was built as an entry for the QNX Global Hackathon.

## What it is

- `hello.c` — a tiny C program that prints two lines and reports the running
  system's `sysname`, `release`, `version`, and `machine` via `uname(2)`,
  plus its own process ID.
- `hello.build` — the `mkifs` buildfile that assembles a bootable x86-64
  QNX 8.0 image (multiboot format, `startup-x86`, `procnto-smp-instr`) with
  the program placed in `/proc/boot`; the startup script runs it right after
  boot.
- `boot-output.txt` — the actual console output captured from a verified
  boot of the image built exactly as described below.

## Prerequisites

- **QNX SDP 8.0** — installed with the QNX Software Center under the free
  non-commercial license available through
  [QNX Everywhere](https://www.qnx.com/products/everywhere/) (a myQNX account
  and license key are required). This proof used SDP baseline
  `com.qnx.qnx800` version 8.0.0.
- **QEMU** — `qemu-system-x86_64` (verified with QEMU 8.2.2).
- A Linux host for the build (the SDP host tools used here are the Linux
  x86-64 ones).

## Build steps

From the directory containing `hello.c` and `hello.build`, with the SDP
installed (default location shown; adjust to your install):

```sh
# 1. Set up the QNX SDP environment
source ~/qnx800/qnxsdp-env.sh

# 2. Compile the program for QNX Neutrino x86-64 (statically linked)
qcc -V gcc_ntox86_64 -static -o hello hello.c

# 3. Build the bootable OS image (hello.ifs)
mkifs hello.build hello.ifs
```

## Run steps

Boot the image in QEMU:

```sh
qemu-system-x86_64 -cpu max -m 512 -kernel hello.ifs
```

The QNX console output appears on the emulated display. Add
`-nographic -serial stdio` if you prefer the serial console in your terminal.

## Expected output

After the firmware and kernel boot messages, the startup script runs the
program, which prints:

```
QNX-8.0 BOOTED - running hello-world:
HELLO FROM QNX: hello-world is running
HELLO FROM QNX: sysname=QNX release=8.0.0 version=2026/10/30-09:10:05EDT machine=x86pc pid=2
HELLO-WORLD FINISHED
```

(The `version` timestamp and `pid` may vary; the two `HELLO FROM QNX` lines
are the proof.) See `boot-output.txt` for the full captured console log of a
real run.

## Practical findings

Two things worth knowing if you reproduce this:

1. **QEMU needs `-cpu max`.** With QEMU's default CPU model the QNX 8.0
   kernel does not come up far enough to run the startup script; `-cpu max`
   gives it the CPU features it expects.
2. **The program is linked statically on purpose.** `qcc ... -static` makes
   the proof independent of the runtime loader/library setup inside the
   minimal boot image, so the greeting you see comes from QNX itself, not
   from a partially configured userland.

## License

MIT — see [LICENSE](LICENSE). The QNX SDP itself is licensed separately by
BlackBerry QNX under its own terms; this repository contains only the
original hello-world source, the image buildfile, and the captured boot log.
