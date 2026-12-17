# Building firmware

On Debian 12 or 13, the build uses `make`, `gcc`, `g++`, `pkg-config`, `bison`,
`flex`, `libboost-dev`, `patch`, `bzip2`, `curl`, `xxd`, `jq`,
`python-is-python3`, `libjson-c-dev` and `zlib1g-dev`. The first build downloads
and builds the project's patched SDCC toolchain. Later builds reuse it.

Choose a target from the [machine target list](machine_targets.md) after
checking the PCB marking. For example, the command below builds the FP board
reported for one Sirivision SR-S25G2206F unit.

```sh
make MACHINE=SIRIVISION_S25G2206FP_V1_1
```

The standard image is written under `output/<MACHINE>/`. The default build also
updates `output/rtlplayground.bin` to refer to the most recently built image.
Check the target and output path when building several boards.

The build embeds `config.txt` by default. A different startup configuration can
be selected with `CONFIG=<file>`. The standard image is used with a programmer
or an existing RTLPlayground Web updater. Some original Web updaters need a
separate OEM upgrade image built with `make -C installer`. Check device-specific
compatibility before using that image. See the [flashing notes](flashing.md).
