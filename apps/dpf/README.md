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
| Gearbox | clutch A–E fill pressures in mbar, rapid fill times in ms and gearbox oil temperature in °C |
| Fault codes | five stored DME codes per screen with code, French short text and status; optional confirmed clearing |

A value shown as `--` is missing or was refused. The last reading normally stays up to a minute while the page is open;
Welcome and Gearbox keep their readings as described by upstream. Correction values use green up to ±2.50 1/s² and
amber beyond. These colours are a reading aid, not a BMW limit.

The **Engine** footer shows a warm-up guide: current oil and coolant temperatures against targets of **85 °C** and
**75 °C**. It says `Chauffe douce` while both are under 40/50 °C, `Chauffe` while warming and `Chauffe OK` once the
available temperatures reach their targets. These are indicative thresholds inspired by the Temps idea in
[CalgonDD's Custom ID6 Apps](https://github.com/CalgonDD/Custom-ID6-Apps), not BMW instructions; no warm-up time is
estimated and no extra value is requested. When one temperature is missing, the other alone decides and the missing
figure is shown as `--`.

### Stage 2 and Stage 2+ checks

The eighth toolbar button opens four colour-coded screens. Pressing the same button again moves to the next screen and
returns to the first after screen 4; leaving the page and coming back also starts at screen 1. Only the readings of the
active screen are requested from the control unit.

| Screen | Values |
|---|---|
| 1. Synthèse | intake air, engine oil and worst cylinder roughness on the left; boost, lambda and rail pressure on the right |
| 2. Carburant et allumage | low fuel pressure, fuel temperature, target lambda, ignition angle, lambda correction and lambda adaptation |
| 3. Températures et pression | gearbox oil, coolant, battery voltage, charge air, battery temperature and oil pressure |
| 4. Contexte moteur | speed, outside temperature, engine speed, oil level, air mass and fuel flow |

Each value is green when in range, amber near the limit, red outside, and white (`--`) while missing or not applicable.
Targets and context values are white: they are references, not pass/fail readings. These thresholds are indicative
starting points, not a tuner's specification or BMW limits; a Stage 2 map and its acceptable ranges vary with fuel,
hardware and tuning.

| Screen / check | Green | Amber | Red |
|---|---|---|---|
| 1. Intake air temperature | ≤ 50 °C | 51–65 °C | > 65 °C |
| 1. Engine oil temperature | 80–125 °C | 60–79 or 126–140 °C | < 60 or > 140 °C |
| 1. Worst cylinder roughness, absolute | ≤ 2.50 1/s² | 2.51–4.00 1/s² | > 4.00 1/s² |
| 1. Gauge boost vs target | within ±0.10 bar | within ±0.25 bar | beyond ±0.25 bar |
| 1. Lambda vs target, only while gauge boost ≥ 0.50 bar | within ±0.03 | within ±0.07 | beyond ±0.07 |
| 1. Rail pressure vs target, when target > 0 | within ±15 bar | within ±30 bar | beyond ±30 bar |
| 2. Low fuel pressure | ≥ 4.00 bar | 3.50–3.99 bar | < 3.50 bar |
| 2. Fuel temperature | ≤ 55 °C | 56–70 °C | > 70 °C |
| 2. Lambda correction, absolute | ≤ 5 % | 6–10 % | > 10 % |
| 2. Lambda adaptation, absolute | ≤ 5 % | 6–10 % | > 10 % |
| 3. Gearbox oil temperature | 40–110 °C | < 40 or 111–120 °C | > 120 °C |
| 3. Coolant temperature | 75–110 °C | < 75 or 111–117 °C | > 117 °C |
| 3. Battery voltage | 13.0–14.8 V | 12.0–12.9 or 14.9–15.5 V | < 12.0 or > 15.5 V |
| 3. Charge air temperature | ≤ 60 °C | 61–65 °C | > 65 °C |
| 3. Battery temperature | 0–50 °C | −10 to −1 or 51–60 °C | < −10 or > 60 °C |
| 3. Oil pressure vs target, when target > 0 | within ±0.25 bar | within ±0.50 bar | beyond ±0.50 bar |

The boost value and its target are shown relative to ambient pressure, in bar. Lambda is compared with DID `5816`;
it stays white at idle and cruise because a stoichiometric reading is normal off load. If the rail target is absent or
zero, the rail value is white rather than judged. The oil pressure follows the same rule for its target. Low fuel is
displayed to 0.1 bar, while its colour uses the 0.01 bar reading.

`Correction lambda` (`5806`) and `Adaptation lambda` (`5807`) are the DME's lambda control and adaptation factors,
shown as a percentage around 1.00. They are useful trend indicators, not the generic OBD STFT/LTFT parameters. The
per-cylinder ignition retard and the ethanol content are not exposed by a simple `22` DID in this MEVD172Y profile, so
they are neither displayed nor invented. Colours are a reading aid only; check the live values and your tuner's targets
before driving hard.

The [browser simulator](../../docs/stage2-simulator.html) reproduces the four screens and all these checks without a
car. Its source is [stage2-simulator.js](../../docs/stage2-simulator.js), and the [simulator guide](../../docs/SIMULATEUR-STAGE2PLUS.md)
lists the scenarios and URL parameters. Before putting a new build in the car, the host tests and the panel test are:

```sh
tools/test/run_host_tests.sh
python3 -I apps/dpf/panel/test_panel.py
node tools/test/stage2_simulator.js
```

The car installation remains the final check; the simulator does not replace it.

The **Welcome** and **Gearbox** pages are inherited from upstream NBTmonitor. Welcome uses CDS for lights, indicators,
doors, bonnet and trunk, the tyre-pressure unit (address 0x20, blocks `DCD5`–`DCD8`) for tyres, and the FRM (0x72,
`D57C`) for the interior light. Gearbox reads `413A` and `4140` from the EGS (0x18) and asks the same EGS for oil
temperature `DA12` (16-bit unsigned, minus 48 °C), displayed as **Huile BVA**. The upstream notes and cautions
about these pages still apply; they were not re-verified on the N55 car for this fork.

### Fault codes

The DME is read with `19 02 0C`. The page cycles through the codes five at a time when its toolbar button is pressed
again; after the last screen it returns to the first. Status is **Actif** when bit 0 is set, otherwise **Mémorisé**
when bit 3 is set, otherwise **En attente**.

This fork contains the 1378 MEVD172Y entries from the `FORTTEXTE` table of the EdiabasX SGBD documentation. Each has a
concise French short text designed to fit one iDrive line. The complete French wording was translated from the German
and reviewed in eight batches; 378 corrections were applied to the first machine translation. The concise on-screen
labels and the complete reviewed wording are both in the
[searchable French review table](../../docs/review/revue-libelles-defauts-n55.html) and its
[CSV export](../../docs/review/revue-libelles-defauts-n55.csv). A code outside the table shows
`Pas de libellé court pour ce code`.

Reading is passive. Clearing is an explicit, guarded write: after the last code page the button becomes a bin; one
press arms it, another shows the confirmation, and a further deliberate press after a two-second guard writes one
`C1` request to `/fs/ram3/dpf-clear`. The reader consumes it once and sends UDS `14 FF FF FF` to the DME only, then
reads the codes again. A fault still present returns. Nothing is cleared automatically and live data is never written.
The full list (at most 100 codes) must fit and stay unchanged while the question is open; otherwise the bin or question
is dropped. Before sending, the reader writes that list to `cleared-faults` on the flash and syncs it; if this copy
cannot be kept, no clearing is sent. The installer removes this runtime file at uninstall.

## Values and their sources

The scales below come from the MEVD172Y SGBD documentation (`mevd172y.prg`), data services 22 and 2C. They are
programmed in `reader/table.hpp` and repeated in `dids.cfg`. The first live exchanges were received on the car at
rest on 28 December 2026; the scales have not yet been compared value by value against another diagnostic tool.

| Page | Value | DID | Bytes | Conversion as stored |
|---|---|---|---|---|
| Engine | Coolant temperature | 4300 | 1 | raw × 0.75 − 48 °C |
| Engine | Fuel temperature | 4AD5 | 1 | raw × 0.75 − 48 °C |
| Engine | Engine speed | 4807 | 2 | raw × 0.25 rpm |
| Engine | Vehicle speed | 4AB1 | 2 | raw × 0.0078125 km/h |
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
| Injection | Lambda target | 5816 | 2 | raw × 0.024414 → hundredths (1.00 = 100) |
| Injection | Lambda correction / adaptation | 5806 / 5807 | 2 | raw × 100 / 32768 − 100 → whole percent |
| Injection | Low fuel pressure | 58F3 | 2 | raw × 0.1 kPa → hundredths of a bar |
| Injection | Ignition angle | 59FA | 1 signed | raw × 0.75 → whole degrees |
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
no setting is written and no regeneration is started. The only write service is the separately requested `14` clear.

Fault codes use `19 02 0C` at the DME, every three seconds while that page is open. Tyres, interior light and gearbox
requests go to their own units as listed under Pages. The reader log is `/fs/ram3/dpf-reader.log`; it records each
first value (`nbt_dpf got name=value`), each refused identifier and each list request. A one-time survey of all
identifiers exists in source but is switched off.

## Verification status

- **Stationary test on the real NBT passed on 28 December 2026.** The app was rebuilt against the genuine
  `libAppFramework.A.so` and `libCoreFramework.A.so` read from its own head unit, installed and restarted through
  ZGW. iDrive loaded the page, `nbt_dpf` served all seven pages and the owner confirmed that everything worked. The
  installer reported `working`, with the startup proofs `proven` and `displayed`. **The car has not been driven for
  this test** and the result below is detailed in the
  [validation report](../../docs/VALIDATION-N55-2026-12-28.md).
- **All MEVD172Y DIDs and scales come from the SGBD documentation.** A first set of live replies was received at
  rest for Welcome, Engine, Turbo, Injection, Battery, Gearbox and Fault codes. Their values have not been checked
  against ISTA. In that run lambda (`5889`) was skipped as `out-of-range`; a missing or refused value shows `--`.
  Check `/fs/ram3/dpf-reader.log` (`got`, `skipped=denied`, `skipped=width`, `skipped=out-of-range`).
- **The fault texts are a translation.** All 1378 entries were reviewed against the German SGBD and corrected, but they
  remain this fork's French wording and are not BMW's official ISTA text. Use the review report for the complete wording;
  the short texts embedded in the page are concise forms for the screen. Check ISTA when a code appears.
- **Fault-code reading** uses the same UDS request that the MEVD172Y SGBD lists for `FS_LESEN`. On the first car test
  the DME returned six stored entries; they have not been interpreted against ISTA. The restored clearing option
  sends `14 FF FF FF` to the DME only and is covered by host tests, but has not yet been tried on the car.
- **Welcome, Gearbox and the car drawing** are unchanged upstream features. Their requests answered on the car in
  the stationary test, including the five fill and five rapid-fill gearbox values. The EGS `DA12` oil temperature was
  separately verified at 53–58 °C on this car with another reader; its display on the Gearbox page is new and tested
  on the host only. The CDS feeds for `sensors.doors`
  and `sensors.trunk` often timed out and came back intermittently, which may leave part of the drawing incomplete.
  The gearbox and tyre values have not been compared with another tool.
- **Moving pictures** (engine and turbo spin) and transition quality have not been validated on the road; the first
  run only showed that the pages were drawn and accepted input while stationary.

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
| `page/fault_names.hpp`, `page/fault_names_*.inc` | French MEVD172Y fault texts, looked up by binary search |
| `reader/` | `nbt_dpf`, the diagnostic reader, and the shared `nbt_sport` build |
| `panel/` | image generator, page renders, preview composition and layout checks |
| `dids.cfg` | N55 value table, installed beside the app |

Licensing: [LICENSE.md](LICENSE.md). The diagnostic programs contain the PolyForm Noncommercial MOST client, so the app
is for noncommercial use.
