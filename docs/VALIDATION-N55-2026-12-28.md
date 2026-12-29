# NBTmonitor N55 — stationary validation on the car, 28 December 2026

This report records what was actually observed on the owner's BMW F10 535i xDrive (N55, MEVD172Y, first-generation
NBT) with the N55 fork. It is a test record, not a warranty or a claim about other cars or other NBT versions.

## Result

- NBTmonitor was rebuilt against the genuine head-unit libraries, installed on the real NBT and restarted through the
  ZGW gateway.
- iDrive loaded the page and the installer's persistent startup marks `proven` and `displayed` were written. The
  head unit did not set `disabled`, and the reader process stayed alive.
- The owner opened and navigated the pages and confirmed: **everything works**.
- `nbt_dpf` returned live values for all seven domains: Welcome, Engine, Turbo, Injection, Battery, Gearbox and Fault
  codes. The fault page received a DME reply containing six stored entries.
- The test was **stationary only**. No driving, no full scale comparison with ISTA and no validation of the official
  BMW wording was performed. The lambda value was not accepted during this run and remains to be checked with the
  engine running and the expected conditions.

## Build and installation

- The source is the `main` branch at commit `2818917`. The application code was unchanged for the validation build.
- The two real frameworks were read byte for byte from `/opt/hmi/lib/` on this NBT over SSH:
  - `libAppFramework.A.so`, 39,392 bytes, SHA-256
    `3DCBEABC83867BD81CB1D9F27E48F66E936DDB1EDECDE122DA62F8ACB7362CCF`;
  - `libCoreFramework.A.so`, 83,020 bytes, SHA-256
    `64D8E201052EFB0975406D5E29DF14D53CE382F98C943112C9C9CA5B2387FF91`.
- QNX SDP 6.5.0 was installed on the Windows validation laptop, but its `qcc.exe` had no valid licence file. The
  build therefore used the GNU 4.4.2 compilers from that SDP directly with its installed Dinkum C++ profile
  (`libcpp.so.4`, exceptions, `-fno-builtin`, static `libgcc.a` after `libcpp`). No repository build script or QNX
  installation was changed. This is not a `qcc`-fronted build.
- Pillow 13.0.0 generated the image archive. All 534 decoded images are pixel-identical to those of the transfer build;
  333 PNG byte streams differ only by DEFLATE encoding. `Dpf.xml`, `Dpf.manifest`, `dids.cfg` and `symbols.txt` are
  byte-identical to the transfer build.
- `libDpf.so` is 134,356 bytes, SHA-256
  `EF2EAC0D9B1FC47AD54E0CA98B4EB458F763969EA6A1385C60AA4885EC28BF72`. The hash is the same as the earlier build
  against link-only stubs: both sets of providers exported the same framework symbols. The validation build was
  reproduced from scratch and linked against the real files above.
- The rebuilt executables are `nbt_sport` (59,773 bytes) and `nbt_dpf` (88,857 bytes). They depend on
  `libm.so.2`, `libcpp.so.4` and `libc.so.3`. All required imports are exported by the libraries read from the NBT;
  the only unbound optional weak symbol is `_Jv_RegisterClasses`, exactly as in the transfer executables. Their
  import sets are identical to the transfer executables: 69 for `nbt_sport`, 82 for `nbt_dpf`.
- The rebuilt Windows portable installer is 111,438,875 bytes, SHA-256
  `3164C18B63120D79D41CC558C6195E8F2D69D983BEB1AA62C0A7381C23B5FCE3`, unsigned. Its embedded payload was
  re-extracted and matched the build output byte for byte. Installer and payload are release artifacts, not tracked
  files in this repository.
- Installation through the installer core copied the eight payload files to
  `/var/opt/hmi/data/rw/Plugins/Dpf/`, checking each temporary copy before renaming it. The 66 dynamic imports of
  `libDpf.so` were all provided by the real NBT libraries: 17 framework imports (14 App, 3 Core), 2 from
  `libcpp-ne.so.4` and 47 from `libc.so.3`.

## Installation and restart on the car

- Before installation the installer reported `state=none`; the Dpf folder did not exist. The PC address on the ENET
  link was `169.254.79.37`; exactly one gateway answered discovery, `169.254.68.87`.
- The eight files were installed on 28 December 2026 between 18:07:44 and 18:07:52 local time (UTC+1). The remote
  listing showed the expected sizes and executable modes for `libDpf.so`, `nbt_sport` and `nbt_dpf`. The installer
  then reported `waiting`, `current=true`, `armed=true` and all other flags false.
- At 18:08:13 the ZGW accepted the diagnostic hard reset (`11 01`) addressed to the head unit. No shell shutdown
  command was used. The NBT came back on a new automatic link-local address, `169.254.39.161`, with the same MAC
  `00-1C-D7-6A-E8-C7`. A second identical gateway reset was accepted at 18:16:26 while diagnosing the changed
  address; the gateway had remained reachable throughout. The address can change again after a restart.
- After the restart the installer reported `working`, `current=true` and flags
  `armed=true, proven=true, displayed=true, attempt=false, disabled=false, active=false`. The persistent files
  `proven` and `displayed` were on the head unit's writable storage. The RAM page log began with
  `load: proven earlier` and `ready`.
- When the owner opened NBTmonitor, `/fs/ram3/dpf-page.log` recorded `focus=1`, `panel ready` and `CDS subscribed`.
  iDrive spawned `nbt_dpf` from the installed folder. No crash or disabling occurred.

## Live values received

The following are the values written by `nbt_dpf` to `/fs/ram3/dpf-reader.log` while the owner visited the pages.
They are the reader's internal integer values after the scales configured in `dids.cfg`; they are not a metrology
result. The Welcome page alone answered first; the remaining masks were served by the same reader process during the
same visit.

| Page | Request mask | Live values logged |
|---|---|---|
| Welcome | `400F000000000000` | tyre pressures 2.0, 2.2, 2.2, 1.8 bar (logged as `tyre_1=20`, `tyre_4=22`, `tyre_3=22`, `tyre_2=18`, in tenths of a bar); interior light 0, later 1 |
| Engine | `7F0000` | `rpm=0`, `coolant=12`, `fuel_temp=12`, `oil_pressure=50`, `oil_target=0`, `oil_level=75`, `oil_temp=13` |
| Turbo | `3F800000` | `boost=1018`, `boost_target=1018`, `air_mass=0`, `intake_temp=14`, `charge_temp=13`, `ambient=1018` |
| Injection | `1FFC0040000` | `inj_quantity=0`, `fuel_flow=0`, `rail=131`, `rail_target=0`, `corr_1` to `corr_6` all 0; `lambda` not accepted |
| Battery | `FE0000000000` | `voltage=119`, `voltage_dde=119`, `current=17`, `battery_temp=14`, `alternator=0`, `outside_temp=11`, `battery_soc=0` |
| Gearbox | `3FF0000000000000` | `fill_a=-102`, `fill_b=-82`, `fill_c=239`, `fill_d=93`, `fill_e=110`; `rapid_a=21`, `rapid_b=-1`, `rapid_c=9`, `rapid_d=3`, `rapid_e=15` |
| Fault codes | `8000000000000000` | DME response `59 02 FF ...` parsed as `faults=6` |

Response times logged for these reads were in the tens of milliseconds. The owner reported that the pages displayed
and worked. The reader logged `list empty did=F302 denied nrc=31`; it fell back to individual reads, which answered.

## Points observed and remaining checks

- **Lambda:** the reader logged `did=5889 skipped=out-of-range nrc=00 name=lambda`. The value is hidden when the reply
  is outside the configured range. The raw frame, the conversion and the conditions required by the DME must be
  checked before drawing any conclusion about the sensor or the configured scale.
- **Stored faults:** six entries were read from the engine control unit; the app only displays them. Compare them
  with ISTA before interpreting them. The concise French texts are this fork's translation, not an official BMW text.
- **Doors and trunk feeds:** `sensors.doors` and `sensors.trunk` repeatedly timed out in CDS and occasionally came
  back (`CDS sensors.doors back after 507660 ms`). This may leave parts of the Welcome drawing temporarily
  incomplete. It did not crash the page or stop the reader.
- **Scales:** the SGBD-derived identities all produced accepted replies, but the values were not compared against
  ISTA or another diagnostic instrument. The engine was at rest during the injection/battery readings.
- **Not tested:** driving, dynamic behaviour under load, every possible DME reply, a full fault-code sweep beyond the
  entries returned in this session, uninstall through the real NBT, and other cars or head-unit software versions.

## Reproducibility

On the validation laptop `python tools/check/check_rules.py` reported `127 files, 0 problems`; the Node installer
suite passed 16 of 16 tests with Node 22.24.0 and the POSIX tools from Git for Windows. The native C++ host suite and
the panel test were not replayed there because no native `g++`/MSYS2 was installed; their earlier results on the
source PC are unchanged. The real NBT run above is the first execution of this fork on QNX and on the car.
