# Re-Fam – Manual

*[English](#english) · [Deutsch](#deutsch)*

## English

Re-Fam gives the Moog DFAM a Reset. It drives the DFAM's *Advance* input, keeps count of the step, and on Reset rewinds the sequencer to step 1 with fast pulses.

### Install

Copy `ReFam.mmplugin` into the `metamodule-plugins` folder on an SD card or USB stick and load it on the MetaModule under *Settings → Plugins*.

### Patch

| From | To |
|---|---|
| your clock | Re-Fam **Clock** |
| your reset | Re-Fam **Reset** |
| Re-Fam **Advance** | DFAM **Adv/Clock** |
| Re-Fam **Trig** | DFAM **Trigger In** |

### Start

1. Stop the DFAM's own sequencer (*Run/Stop*). Only Re-Fam may advance it.
2. Set **Steps** to the loop length.
3. Bring the DFAM to step 1 with its *Advance* button, then press **Sync**.
4. Start your clock. Every Reset now brings the DFAM back to step 1.

### Controls

| Control | Function |
|---|---|
| **Steps** | Loop length 1–8. Below 8, the remaining DFAM steps are skipped with fast pulses. |
| **Rewind** | Time between fast pulses, 1–10 ms. |
| **Park** | Up: Reset puts the DFAM on step 1. Down: it puts it on step 8, so the next clock plays step 1. |
| **Sync** | Tells Re-Fam that the DFAM is on the park position now. |
| **Step LEDs** | Where Re-Fam thinks the DFAM is. |
| **Rew Gate** | High while fast pulses are running. |

### Trouble

- **DFAM misses steps:** set *Rewind* slower.
- **The first beat after Reset plays step 2:** set *Park* down.
- **LEDs and DFAM disagree:** repeat step 3.
- **Reset does nothing:** Re-Fam already is on the park position.

## Deutsch

Re-Fam gibt dem Moog DFAM einen Reset. Es steuert den *Advance*-Eingang des DFAM, zählt die Schritte mit und spult bei Reset mit schnellen Pulsen auf Schritt 1 zurück.

### Installieren

`ReFam.mmplugin` in den Ordner `metamodule-plugins` auf SD-Karte oder USB-Stick kopieren und am MetaModule unter *Settings → Plugins* laden.

### Verkabeln

| Von | Nach |
|---|---|
| deine Clock | Re-Fam **Clock** |
| dein Reset | Re-Fam **Reset** |
| Re-Fam **Advance** | DFAM **Adv/Clock** |
| Re-Fam **Trig** | DFAM **Trigger In** |

### Start

1. Den eigenen Sequencer des DFAM stoppen (*Run/Stop*). Nur Re-Fam darf ihn weiterschalten.
2. **Steps** auf die Länge der Schleife stellen.
3. Das DFAM mit dem *Advance*-Taster auf Schritt 1 bringen und **Sync** drücken.
4. Clock starten. Jeder Reset bringt das DFAM nun auf Schritt 1 zurück.

### Bedienelemente

| Element | Funktion |
|---|---|
| **Steps** | Schleifenlänge 1–8. Unter 8 werden die restlichen DFAM-Schritte mit schnellen Pulsen übersprungen. |
| **Rewind** | Abstand der schnellen Pulse, 1–10 ms. |
| **Park** | Oben: Reset stellt das DFAM auf Schritt 1. Unten: auf Schritt 8, sodass der nächste Takt Schritt 1 spielt. |
| **Sync** | Sagt Re-Fam, dass das DFAM jetzt auf der Park-Position steht. |
| **Step-LEDs** | Wo Re-Fam das DFAM vermutet. |
| **Rew Gate** | High, solange schnelle Pulse laufen. |

### Probleme

- **Das DFAM verpasst Schritte:** *Rewind* langsamer stellen.
- **Nach Reset kommt zuerst Schritt 2:** *Park* nach unten.
- **LEDs und DFAM stimmen nicht überein:** Schritt 3 wiederholen.
- **Reset tut nichts:** Re-Fam steht schon auf der Park-Position.
