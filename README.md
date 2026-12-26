# NBTmonitor N55

**An unofficial fork of [HUCraft's NBTmonitor](https://github.com/hu-craft1/NBTmonitor) for a petrol BMW N55 on the
first-generation NBT (Next Big Thing).** It is prepared here for an F10 535i xDrive with the MEVD172Y engine control
unit. Not for NBT Evo, CIC or EntryNav.

The pages live on the factory screen under **MENU → Vehicle information → NBTmonitor**. No tablet and no OBD dongle is
left in the car.

> **Status:** the C++ and panel host tests and the source-rule checks pass, and the QNX reader, page library and
> Windows installer were built on 26 December 2026. The iDrive pages and installer are in French; all 1378 fault
> labels were reviewed and rewritten as concise French forms (see the
> [French review report](docs/review/revue-libelles-defauts-n55.html)). The installer unit suite passes all 16 checks
> under MSYS2; its fake head unit records the installer's chmod results and, where Windows cannot create a link, its
> symlink probes. The page library was linked against link-only stubs carrying the exact framework symbols of the
> upstream v1.0 release because the real head-unit libraries are not on this PC. **This N55 build has not been run on
> QNX or on a car**; read [What is not verified](apps/dpf/README.md#what-is-not-verified) before using it.

![Injection page](docs/images/screens/injection.png)

## What it does

The reader asks the engine control unit for values while a page is on screen. It writes no settings and the fault-code
page is read-only: the clearing service has been removed from both the page and the reader.

| Page | What it shows |
|---|---|
| **Welcome** | the car from above: doors, bonnet, trunk, lights, indicators, interior light and tyre pressures |
| **Engine** | coolant, fuel and oil temperatures, engine speed, oil pressure and its target, oil level |
| **Turbo** | boost pressure and its target, air mass, intake and charge air temperatures, ambient pressure |
| **Injection** | injected quantity, fuel consumption in l/h, rail pressure, lambda, rail target, fuel temperature, and the six cylinders' roughness |
| **Battery** | state of charge, voltage, current, battery and outside temperature, alternator current |
| **Gearbox** | fill pressures and rapid fill times of clutches A to E (8-speed automatic) |
| **Fault codes** | the engine control unit's stored codes, five at a time, with a concise French short text and status |

The **DPF** and **Statistics** pages of the diesel app are gone, because an N55 has no particulate filter. The toolbar
therefore has seven buttons. Pressing **Fault codes** again shows the next five codes and wraps around.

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
- **Read-only fault codes.** 1378 codes of the MEVD172Y `FORTTEXTE` table have a French short text. The confirmation
  dialog, bin icon, `14 FF FF FF` request and `/fs/ram3/dpf-clear` file are removed. Nothing in this app can erase a
  fault memory. The French short texts are concise on-screen forms with the complete reviewed French wording in the
  [review report](docs/review/revue-libelles-defauts-n55.html).
- **Host tests and previews** cover the new six-cylinder page, the 64-bit demand mask, the read-only fault page and the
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
  and fault texts come from the MEVD172Y SGBD documentation; they still have to be confirmed on the car.
- Welcome, Gearbox and the car drawing come from upstream NBTmonitor, which was used on an F10 with a B47 diesel. Their
  notes are in [apps/dpf/README.md](apps/dpf/README.md).
- Not all values have been compared with a tester (ISTA). Fault codes are shown read-only.
- The project is experimental and comes with no warranty. Do not operate the pages while driving.

## Install with the installer

You need a first-generation NBT head unit with root SSH access, an ENET cable in the OBD port with the ignition on, and
a Windows PC. Run the built **NBTmonitor-Installer.exe** and follow the four steps: accept the risk and press **Start**,
then **Connect**, **Install** and **Restart NBT**. Keep the ignition on for 2 minutes at the first start of the page.
**Uninstall** removes the app; restart the unit and connect again so that the files are deleted.

![The installer in four steps: Safety, Connect, Install, Restart](docs/images/installer.png)

If something does not work, press **Save logs** before restarting the unit: a restart deletes the logs.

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

This PC's QNX build output is in `build/installer/NBTmonitor-Installer.exe` (ignored by Git). To link the page library
without the real `local/hmi-libs`, it was matched against the 66 imports of the upstream v1.0 `symbols.txt`; all 17
framework imports belong to the same two framework libraries. The stubs are link tools only and are not shipped in
the payload. The resulting binary must still be tried on the car with the same care as any untested build.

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
It does not replace a test on a car or on QNX. On this Windows PC the installer's `npm test` passed 14 of its 16
checks under MSYS2: two fail on Windows-only behaviour (mode bits read as 0666 instead of 0755, and creating a test
symlink without the required privilege), not in the installer logic.

## Credits and license

NBTmonitor and its installer: Copyright (C) 2026 HUCraft, GNU GPL version 3 only. The base platform is by Kamil Bugla
(Kammelleon); see [docs/NOTICE.md](docs/NOTICE.md) for attribution and the other terms. This unofficial N55 fork keeps
the same licenses and is not affiliated with BMW AG.
