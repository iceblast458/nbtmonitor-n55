# NBTmonitor N55

**An unofficial fork of [HUCraft's NBTmonitor](https://github.com/hu-craft1/NBTmonitor) for a petrol BMW N55 on the
first-generation NBT (Next Big Thing).** It is prepared here for an F10 535i xDrive with the MEVD172Y engine control
unit. Not for NBT Evo, CIC or EntryNav.

The pages live on the factory screen under **MENU → Vehicle information → NBTmonitor**. No tablet and no OBD dongle is
left in the car.

> **Status:** the C++ and panel host tests and the source-rule checks passed on the build PC, and the installer unit
> suite passes all 16 checks. The iDrive pages and installer are in French; all 1378 fault labels were reviewed and
> rewritten as concise French forms (see the [French review report](docs/review/revue-libelles-defauts-n55.html)).
> On 28 December 2026 the fork was rebuilt against the two real framework libraries taken from its own NBT, installed
> on that first-generation NBT and tested with the car stationary. The head unit loaded the page, the reader returned
> live values for the seven pages and the owner confirmed that everything worked. **It has not been road-tested** and
> its scales have not been compared value by value with ISTA; read [Verification status](apps/dpf/README.md#verification-status)
> and the [validation report](docs/VALIDATION-N55-2026-12-28.md) before using it. The later additions of gearbox oil
> temperature and confirmed fault clearing are covered by host and layout tests, but have not yet been tried on a car.
> The four-screen Stage 2+ monitor is covered by host, panel and simulator checks; it has not yet been tried on a car
> in this form.

![Injection page](docs/images/screens/injection.png)

## What it does

The reader asks the engine control unit and gearbox for values while a page is on screen. It writes no settings. The
fault-code page can clear all stored codes in the DME only after an explicit multi-press confirmation.

| Page | What it shows |
|---|---|
| **Welcome** | the car from above: doors, bonnet, trunk, lights, indicators, interior light and tyre pressures |
| **Engine** | coolant, fuel and oil temperatures, engine speed, oil pressure and its target, oil level, warm-up guide |
| **Turbo** | boost pressure and its target, air mass, intake and charge air temperatures, ambient pressure |
| **Injection** | injected quantity, fuel consumption in l/h, rail pressure, lambda, rail target, fuel temperature, and the six cylinders' roughness |
| **Battery** | state of charge, voltage, current, battery and outside temperature, alternator current |
| **Gearbox** | clutch A to E fill pressures and rapid fill times, plus gearbox oil temperature from the EGS |
| **Fault codes** | the engine control unit's stored codes, five at a time, with a concise French short text and status; optional confirmed clearing |
| **Stage 2** | four colour-coded screens: synthesis, fuel and ignition, temperatures and pressure, then engine context |

The **DPF** and **Statistics** pages of the diesel app are gone, because an N55 has no particulate filter. The toolbar
therefore has eight buttons. Pressing **Fault codes** again shows the next five codes and wraps around; pressing
**Stage 2** again cycles through its four screens.

### Stage 2+ without the car

Open the [interactive simulator](docs/stage2-simulator.html) directly in a browser: no installation and no car needed.
It shows the same four screens, lets every value and target be changed with sliders, includes missing-sensor
checkboxes and has six ready-made scenarios. The vehicle display and the browser simulator both show only `22`-DID
readings from the MEVD172Y engine unit.

![Stage 2+ simulator](docs/images/stage2-simulator.png)

| Engine | Turbo |
|---|---|
| ![Engine](docs/images/screens/engine.png) | ![Turbo](docs/images/screens/turbo.png) |

| Battery | Gearbox |
|---|---|
| ![Battery](docs/images/screens/battery.png) | ![Gearbox](docs/images/screens/gearbox.png) |

## N55 changes

- **Default reader profile for MEVD172Y.** The built-in table and the shipped `dids.cfg` use the identifiers and scales
  of the MEVD172Y SGBD: rail pressure `58EF`, rail target `4AC4`, lambda `5889`, fuel temperature `4AD5`, injected
  quantity `4522`, fuel flow `4ABF`, and more. See [the value table](apps/dpf/README.md#values-and-their-sources).
- **Six-cylinder petrol Injection page.** Laufunruhe `4A30`–`4A35` is shown for cylinders 1 to 6 in 1/s², lambda in
  the fifth card, consumption read directly from the DME instead of the removed four-cylinder diesel formula. The page
  has a new six-injector rail picture.
- **Gearbox oil temperature.** The EGS at diagnostic address `0x18` is asked for DID `DA12`; the 16-bit reply minus 48
  is shown in °C as **Huile BVA** on the Gearbox page. The raw 53–58 °C replies from this car were already checked
  with a separate diagnostic reader on 20 December.
- **Confirmed fault clearing.** Reading stays passive until the driver asks to clear. After the last page of codes,
  press the Fault codes button again: it becomes a bin. Press it to arm, press again to show the French confirmation,
  then press again after two seconds to send UDS `14 FF FF FF` once to the engine control unit. The reader removes the
  one-shot request, clears, then reads the list again. A fault still present returns. This clears the DME only; it is
  not a repair and the service is not yet validated on the car. The list must be complete and unchanged while the
  question is open, and the reader saves it on the flash before sending the request; otherwise nothing is cleared.
  1378 MEVD172Y `FORTTEXTE` entries have French short texts in the
  [review report](docs/review/revue-libelles-defauts-n55.html).
- **Host tests and previews** cover the new six-cylinder page, the 64-bit demand mask, the gearbox oil-temperature
  label, the fault-clear dialog and presses, and the
  generated images. `tools/check/check_rules.py` reports no problems.

## Preview of the pages

The images are generated from the application's own files with example values. They are not photos or readings from a
car.

### Welcome

![Welcome](docs/images/screens/welcome.png)

| Lights on | Doors, bonnet and trunk open |
|---|---|
| ![Lights](docs/images/screens/welcome-lights.png) | ![Open doors](docs/images/screens/welcome-open.png) |

### First-generation values

| Injection | Fault codes |
|---|---|
| ![Injection](docs/images/screens/injection.png) | ![Fault codes](docs/images/screens/faults.png) |

## Compatibility

- **First-generation NBT (Next Big Thing) only.** Not for NBT Evo (any version), CIC or EntryNav.
- Tailored to a **BMW F10 with the N55 petrol engine and MEVD172Y DME** (here: 535i xDrive). The identifiers, scales
  and fault texts come from the MEVD172Y SGBD documentation. The identifiers were exercised on the car on
  28 December 2026 at rest; the exact accuracy of every scale against ISTA is still to be checked.
- Welcome, Gearbox and the car drawing come from upstream NBTmonitor, which was used on an F10 with a B47 diesel. Their
  notes are in [apps/dpf/README.md](apps/dpf/README.md).
- Not all values have been compared with a tester (ISTA). Fault clearing is a real write to the DME memory and must
  be used only after the relevant fault has been understood or repaired.
- The project is experimental and comes with no warranty. Do not operate the pages while driving.

## Install with the installer

You need a first-generation NBT head unit with root SSH access, an ENET cable in the OBD port with the ignition on, and
a Windows PC. Run the built **NBTmonitor-Installer.exe** and follow the four steps: accept the risk and press
**Démarrer**, then **Se connecter**, **Installer** and **Redémarrer le NBT**. Keep the ignition on for 2 minutes at the
first start of the page. **Désinstaller** removes the app; restart the unit and connect again so that the files are
deleted.

![The installer in four steps: Safety, Connect, Install, Restart](docs/images/installer.png)

If something does not work, press **Enregistrer les journaux** before restarting the unit: a restart deletes the logs.

## Build from the source code

You need [Python 3](https://www.python.org/) with Pillow, [Node.js 22](https://nodejs.org/) or newer, QNX SDP 6.5 and
the folder `local/hmi-libs` with `libAppFramework.A.so` and `libCoreFramework.A.so` from your own head unit. The
installer and the page library cannot be linked without these two libraries.

```bash
npm ci
python tools/build/build.py
npm start
```

The build writes the payload under `build/payload/`. Start the installer from source with `npm start`, or create the
single file `build/installer/NBTmonitor-Installer.exe` with:

```bash
npm run dist
```

The validated 28 December rebuild was linked against the real `libAppFramework.A.so` and `libCoreFramework.A.so`
read from the NBT in `/opt/hmi/lib`. Its `libDpf.so` has the same SHA-256 as the earlier transfer build, whose
link-only stubs exported the same framework symbols. The stubs were never shipped in the payload. Build outputs and
the framework libraries remain ignored by Git and are not part of the source archive; see the
[validation report](docs/VALIDATION-N55-2026-12-28.md) for the measured limits of that rebuild.

The QNX reader and page library contain the PolyForm Noncommercial MOST client. Use and share builds for noncommercial
purposes only, with the source code and [docs/NOTICE.md](docs/NOTICE.md).

## Tests

On a POSIX host with `g++`, Python 3 with Pillow and a POSIX shell:

```bash
tools/test/run_host_tests.sh
python tools/check/check_rules.py
npm test
```

The host suite compiles the page and reader tests on the PC; the Python panel test is run separately in `apps/dpf/panel`.
It does not replace a test on a car or on QNX. The installer's unit suite passed all 16 checks on both Windows
environments used for this fork; its fake head unit records chmod results and link probes so the Windows host does
not hide either check. On the validation laptop the rules check and the 16 installer tests were replayed, but the
native C++ host suite and the panel test were not: that laptop has no native `g++`/MSYS2. The first stationary run on
the real NBT is recorded in the [validation report](docs/VALIDATION-N55-2026-12-28.md).

## Credits and license

NBTmonitor and its installer: Copyright (C) 2026 HUCraft, GNU GPL version 3 only. The base platform is by Kamil Bugla
(Kammelleon); see [docs/NOTICE.md](docs/NOTICE.md) for attribution and the other terms. This unofficial N55 fork keeps
the same licenses and is not affiliated with BMW AG.
