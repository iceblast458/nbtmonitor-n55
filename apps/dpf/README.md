<!-- SPDX-License-Identifier: GPL-3.0-only -->
<!-- what the N55 pages show, where each value comes from, how it is built and what is not verified -->

# NBTmonitor for NBT Classic — N55 fork

This is the app folder of an unofficial N55 fork of [NBTmonitor](https://github.com/hu-craft1/NBTmonitor) by HUCraft.
The seven toolbar buttons are **Welcome**, **Engine**, **Turbo**, **Injection**, **Battery**, **Gearbox** and
**Fault codes**. The DPF and Statistics pages are removed. The app opens on Welcome and remembers the last page chosen.
Back returns to Vehicle information.

All pictures in this repository are previews composed from the installed images and the models and texts the page code
selects. They are not readings or photos from a car. See the [main README](../../README.md) for the gallery.

## Pages

| Page | What it shows |
|---|---|
| Welcome | car seen from above with doors, bonnet, trunk, lights, indicators, interior light and tyre pressures |
| Engine | coolant, fuel and oil temperatures, engine speed, oil pressure and target, oil level |
| Turbo | boost and target, air mass, intake and charge air temperatures, ambient pressure; turbo speed is not available on this DME and shows `--` |
| Injection | injected quantity, fuel flow, rail pressure and target, fuel temperature, lambda, and six per-cylinder roughness values |
| Battery | voltage and engine voltage, current, temperatures, alternator current, state of charge |
| Gearbox | clutch A–E fill pressures in mbar and rapid fill times in ms |
| Fault codes | five stored DME codes per screen with code, English short text and status; read-only |

A value shown as `--` is missing or was refused. The last reading normally stays up to a minute while the page is open;
Welcome and Gearbox keep their readings as described by upstream. Correction values use green up to ±2.50 1/s² and
amber beyond. These colours are a reading aid, not a BMW limit.

The **Welcome** and **Gearbox** pages are inherited from upstream NBTmonitor. Welcome uses CDS for lights, indicators,
doors, bonnet and trunk, the tyre-pressure unit (address 0x20, blocks `DCD5`–`DCD8`) for tyres, and the FRM (0x72,
`D57C`) for the interior light. Gearbox reads `413A` and `4140` from the EGS (0x18). The upstream notes and cautions
about these pages still apply; they were not re-verified on the N55 car for this fork.

### Fault codes

The DME is read with `19 02 0C`. The page cycles through the codes five at a time when its toolbar button is pressed
again; after the last screen it returns to the first. Status is **Active** when bit 0 is set, otherwise **Stored** when
bit 3 is set, otherwise **Pending**.

This fork contains the 1378 MEVD172Y entries from the `FORTTEXTE` table of the EdiabasX SGBD documentation. Each has an
English short text translated from the German description. The whole set was manually reviewed against the German in
eight batches: 205 machine-translation issues were corrected and 138 embedded labels changed, including 76 on-screen
harmonisations. Longer texts are shortened at a word boundary with `...` to fit one line (1054 labels after review);
the complete reviewed wording is in the [searchable review table](../../docs/review/revue-libelles-defauts-n55.html) and its
[CSV export](../../docs/review/revue-libelles-defauts-n55.csv), in French. A code outside the table shows
`No short text for this code`.

The page is strictly **read-only**. The bin icon, confirmation notice, `14 FF FF FF` request, `dpf-clear` file and all
clearing state were removed from both the page and the reader. No request from this app erases a fault memory.

## Values and their sources

The scales below come from the MEVD172Y SGBD documentation (`mevd172y.prg`), data services 22 and 2C. They are
programmed in `reader/table.hpp` and repeated in `dids.cfg`; they were not measured against another diagnostic tool.

| Page | Value | DID | Bytes | Conversion as stored |
|---|---|---|---|---|
| Engine | Coolant temperature | 4300 | 1 | raw × 0.75 − 48 °C |
| Engine | Fuel temperature | 4AD5 | 1 | raw × 0.75 − 48 °C |
| Engine | Engine speed | 4807 | 2 | raw × 0.25 rpm |
| Engine | Oil pressure / target | 4436 / 5862 | 2 | raw × 0.01 bar |
| Engine | Oil level | 4409 | 1 | raw × 0.29296875 mm |
| Engine | Oil temperature | 4402 | 2 | raw × 0.75 − 48 °C |
| Turbo | Boost pressure | 4205 | 2 | raw × 0.078125 hPa; shown in bar above ambient |
| Turbo | Boost target | 4AB0 | 2 | raw × 0.0390625 hPa; shown in bar above ambient |
| Turbo | Air mass | 5812 | 2 | raw × 0.1 kg/h |
| Turbo | Intake air temperature | 580F | 1 | raw × 0.75 − 48 °C |
| Turbo | Charge air temperature | 59D4 | 2 | raw × 0.0234375 − 273.15 °C |
| Turbo | Ambient pressure | 4201 | 2 | raw × 0.0390625 hPa |
| Injection | Injected quantity | 4522 | 2 | raw × 0.2119478 → tenths of a mg |
| Injection | Fuel flow | 4ABF | 2 | raw × 0.0389105 → tenths of a l/h |
| Injection | Rail pressure | 58EF | 2 | raw × 0.005 bar |
| Injection | Rail pressure target | 4AC4 | 2 | raw × 0.005 bar |
| Injection | Lambda | 5889 | 2 | raw × 0.024414 → hundredths (1.00 = 100) |
| Injection | Fuel temperature | 4AD5 | 1 | same reading as Engine |
| Injection | Cylinder 1–6 roughness | 4A30–4A35 | 2 signed | raw × 0.631593 → hundredths of 1/s² |
| Battery | Voltage | 586A | 2 | raw × 0.0025 + 60 → tenths of a V |
| Battery | Voltage at engine | 58CD | 1 | raw → tenths of a V |
| Battery | Current | 5852 | 2 | raw × 0.02 − 200 A |
| Battery | Battery temperature | 5854 | 1 | raw × 0.75 − 48 °C |
| Battery | Alternator current | 4604 | 2 signed | raw × 0.125 A |
| Battery | Outside temperature | 5817 | 1 | raw × 0.75 − 48 °C |
| Battery | State of charge | 460F | 1 | raw × 0.390625 % |

The cylinder values are running-smoothness (Laufunruhe) readings, not injector trims. Fuel flow is read directly from
4ABF; the old four-cylinder diesel calculation was removed. Boost is reduced by ambient pressure (1013 hPa if ambient is
missing) and clamped at zero. Turbo speed `4D67` belongs to the diesel table and is not read on this profile.

`dids.cfg` lists the identifiers of the engine unit and can be edited on the head unit. A line is
`name did[/did[/did]] width signed mul add`, or `name off`; up to three alternatives can be given per value. A malformed
line stops the reader so it never shows an incorrectly scaled value. The tyre blocks, lamp and clutch replies are
built in.

### Reader behaviour

The reader talks to the engine control unit at diagnostic address 0x12 through the MOST diagnostic tunnel and runs only
while the page is on screen. It keeps the shared reader lock and stays five minutes after the page is left without
asking anything. It uses the engine unit's temporary value lists (`2C 03 F302` empty, `2C 01 F302` add, `22 F302` read,
and the F303 second list); a list holds five values, so a page with more uses several list fills. Values the unit does
not accept through a list are requested one by one with `22`. An unusable reply is logged and the next request is
slowed. If the engine refuses values, the reader can ask for extended diagnostic session `10 03` and returns to `10 01`;
no setting is written and no regeneration is started. No clear-fault service request exists in the code.

Fault codes use `19 02 0C` at the DME, every three seconds while that page is open. Tyres, interior light and gearbox
requests go to their own units as listed under Pages. The reader log is `/fs/ram3/dpf-reader.log`; it records each
first value (`nbt_dpf got name=value`), each refused identifier and each list request. A one-time survey of all
identifiers exists in source but is switched off.

## What is not verified

- **This fork has not been driven or tested on a car.** The C++ host suite, the generated layout and the image checks
  pass on a PC. The QNX reader, page library and archives were built with QNX SDP 6.5, but the head-unit framework
  libraries were not present locally: `libDpf.so` was linked with temporary stubs exporting the same 17 framework
  symbols as upstream v1.0. Its 66 imports and their provider map are identical to upstream's `symbols.txt`, and the
  stubs are not shipped. A run on QNX and a car test are still required.
- **All MEVD172Y DIDs and scales come from the SGBD documentation**, not from a live MEVD172Y exchange. A wrong or
  refused reading shows `--`; check `/fs/ram3/dpf-reader.log` (`got`, `skipped=denied`, `skipped=width`,
  `skipped=out-of-range`).
- **The fault texts are a translation.** All 1378 entries were manually reviewed against the German SGBD and corrected,
  but they remain this fork's English wording and are not BMW's official ISTA text. Use the review report for the
  complete wording; long lines in the firmware table are shortened for display. Check ISTA when a code appears.
- **Fault-code reading** uses the same UDS request that the MEVD172Y SGBD lists for `FS_LESEN`; it was not yet tried on
  the car. Fault clearing is deliberately unavailable.
- **Welcome, Gearbox and the car drawing** are unchanged upstream features. Their original notes (CDS feed names,
  interior-light DID, tyre offset, gearbox comparison) remain unverified here.
- **Moving pictures** (engine and turbo spin) and transition timings have not been checked on a head unit.

## Build and install

```
python tools/build/build.py                   # needs QNX SDP 6.5 and local/hmi-libs
npm ci && npm start
```

Without `local/hmi-libs` (the two Classic framework libraries taken from your own head unit) the page library cannot be
linked and no installable payload is produced. See [README.md](../../README.md#build-from-the-source-code).

Host checks: `tools/test/run_host_tests.sh`, `python tools/check/check_rules.py` and `npm test`. On Windows these
scripts need a POSIX shell and compiler; on Linux or macOS the commands run directly.

## Startup guard

Like every page of this project, the page is checked for 2 minutes after its first start and is not loaded again if the
head unit restarts sooner.

## Files

| Path | What |
|---|---|
| `page/` | iDrive page: models, values, lifecycle, fault-name tables, manifest and description template |
| `page/fault_names.hpp`, `page/fault_names_*.inc` | English MEVD172Y fault texts, looked up by binary search |
| `reader/` | `nbt_dpf`, the diagnostic reader, and the shared `nbt_sport` build |
| `panel/` | image generator, page renders, preview composition and layout checks |
| `dids.cfg` | N55 value table, installed beside the app |

Licensing: [LICENSE.md](LICENSE.md). The diagnostic programs contain the PolyForm Noncommercial MOST client, so the app
is for noncommercial use.
