# Re-Fam

**A Reset for the Moog DFAM** – a plugin for the [4ms MetaModule](https://metamodule.info).

The DFAM has no Reset input. Re-Fam adds one: it is the only source of the DFAM's *Advance* clock, counts every step it sends, and on Reset rewinds the sequencer to step 1 by sending a quick burst of Advance pulses.

*Deutsch: siehe [unten](#deutsch).*

> **Status:** the logic is unit-tested (simulated DFAM, native tests) and `plugin.cc` compiles for ARM. It has **not yet been tested on real hardware**: whether the DFAM's Advance input accepts the fast rewind pulses, and which "Park" setting you need, depends on your unit. Feedback welcome.

## Patching

```
Clock ──► Re-Fam CLOCK            Re-Fam ADVANCE ──► DFAM Advance
Reset ──► Re-Fam RESET            Re-Fam TRIG    ──► DFAM Trigger
```

1. Put the DFAM's **Run/Stop** and tempo out of the picture: Re-Fam must be the *only* thing advancing the sequencer. Do not use the DFAM's internal clock and do not press its Advance button while playing.
2. Set **Steps** to the number of steps your DFAM sequence uses (1–8).
3. Bring the DFAM to step 1 once, then press **Sync** (or Reset) so Re-Fam's counter matches the DFAM.
4. Every Reset now brings the DFAM back to step 1.

## Panel

| Control | Function |
|---|---|
| **Steps** | Sequence length, 1–8. Counter wraps here. |
| **Rewind** | Time between rewind pulses, 1–10 ms (default ≈ 2 ms). Slower if the DFAM misses steps. |
| **Park** | `1` (up): rewind until the DFAM *is on* step 1. `<1` (down): rewind until it is on the *last* step, so the next clock lands on step 1. Use this if the first beat after a Reset plays step 2. |
| **Sync** | "The DFAM is on the park position right now" – re-aligns the counter. Use after power-up or after pressing Advance on the DFAM by hand. |
| **Step LEDs** | Where Re-Fam thinks the DFAM is. |
| **REW LED / Rewind Gate out** | High while rewinding (~14 ms max). Use it to mute the VCA if you hear blips. |
| **Clock in / Reset in** | Gates, rising edge above ~2 V. |
| **Advance out** | 5 V pulses, 2 ms for normal clocks, fast pulses while rewinding. |
| **Trig out** | 5 V, 5 ms, one per clock (not while rewinding). A clock that arrives during a rewind is delayed, not lost; one that arrives together with Reset is swallowed. |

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

---

## Deutsch

**Reset für den Moog DFAM.** Das DFAM hat keinen Reset-Eingang. Re-Fam ist die einzige Quelle für den **Advance**-Takt, zählt jeden gesendeten Schritt mit und spult bei **Reset** per schneller Pulsfolge zurück auf Schritt 1.

**Verkabelung:** Clock → Re-Fam *Clock*, Reset → Re-Fam *Reset*, Re-Fam *Advance* → DFAM *Advance*, Re-Fam *Trig* → DFAM *Trigger*.

1. Das DFAM darf nicht selbst takten, und der Advance-Taster am DFAM wird beim Spielen nicht gedrückt, sonst läuft der Zähler weg.
2. **Steps** auf die Schrittzahl der Sequenz stellen (1–8).
3. Das DFAM einmal auf Schritt 1 bringen und **Sync** drücken.
4. Jeder Reset bringt das DFAM nun zurück auf Schritt 1.

**Park:** oben = das DFAM wird *auf* Schritt 1 gestellt; unten = auf den *letzten* Schritt, sodass der nächste Takt Schritt 1 spielt. Wenn nach dem Reset zuerst Schritt 2 erklingt, stelle auf unten. **Rewind** regelt das Tempo des Rücklaufs (langsamer stellen, wenn das DFAM Schritte verpasst). Der **Rewind-Gate**-Ausgang ist während des Rücklaufs high und kann den VCA stummschalten.

**Hinweis:** Auf echter Hardware noch ungetestet.
