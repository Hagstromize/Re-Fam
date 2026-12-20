# Re-Fam

**A Reset for the Moog DFAM** – a plugin for the [4ms MetaModule](https://metamodule.info).

The DFAM has no Reset input. Re-Fam adds one: it drives the DFAM's *Advance* input, keeps track of the sequencer position, and on Reset rewinds the sequencer to step 1 by sending a quick burst of Advance pulses.

**Manual (English / Deutsch): [docs/manual.md](docs/manual.md)**

> **Status:** basic function confirmed on a MetaModule with a DFAM. Loop lengths below 8 were corrected afterwards and are so far only covered by simulation tests.

Download `ReFam.mmplugin` from [Releases](https://github.com/Hagstromize/Re-Fam/releases).

## Build

Requirements: [metamodule-plugin-sdk](https://github.com/4ms/metamodule-plugin-sdk) (cloned next to this repo with `--recursive`), CMake ≥ 3.22, Ninja, `arm-none-eabi-gcc` 12.3 or 15.3.

```bash
git clone --recursive https://github.com/4ms/metamodule-plugin-sdk ../metamodule-plugin-sdk
cmake --fresh -B build -G Ninja
cmake --build build
```

The `.mmplugin` file ends up in `metamodule-plugins/`; copy it to your MetaModule (see the SDK's [developer drive docs](https://github.com/4ms/metamodule-plugin-sdk/blob/main/docs/developer-drive.md)).

Tests (native, no hardware):

```bash
g++ -std=c++20 -O1 test/test_engine.cc -o /tmp/t_engine && /tmp/t_engine
g++ -std=c++20 -O1 -I. -I../metamodule-plugin-sdk/core-interface -I../metamodule-plugin-sdk/cpputil test/test_module.cc -o /tmp/t_mod && /tmp/t_mod
```

Regenerate the graphics with `python3 tools/make_assets.py` (needs Pillow).

## License

GPL-3.0-or-later (the MetaModule plugin SDK is GPL-3). Not affiliated with Moog Music or 4ms Company.
