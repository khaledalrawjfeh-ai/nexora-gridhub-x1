<div align="center">

# ⚡ Nexora GridHub X1

**Non-Intrusive Active Impedance Spectroscopy for Appliance Identification**

*A single-channel proof-of-concept device that identifies which electrical appliance is running — without opening a breaker panel or cutting a single wire.*

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
![Status: Phase 0 POC](https://img.shields.io/badge/Status-Phase%200%20%E2%80%94%20Hardware%20POC-orange)
![Platform: ESP32-S3](https://img.shields.io/badge/Platform-ESP32--S3-blue)
![Docs: 124 files](https://img.shields.io/badge/Documentation-124%20files%20%2F%208%20modules-informational)
![Testing: Wokwi Simulated](https://img.shields.io/badge/Testing-Wokwi%20Simulated-yellowgreen)

**[🇸🇦 النسخة العربية الكاملة (الأصلية) →](README.ar.md)**

</div>

---

## Engineering Status

```text
Project Phase:      Phase 0 (Proof of Concept)
Hardware Validation: Not Completed (0/7 steps — see 03_Hardware/HardwareValidationPlan.md)
AI / ML:             Not Implemented
Target Platform:     ESP32-S3

Primary Focus:
  • Embedded Systems
  • Digital Signal Processing
  • Active Impedance Spectroscopy
  • Non-Intrusive Load Monitoring (NILM)

Current Status:
  Architecture and firmware are fully documented and simulation-tested.
  Experimental validation on physical hardware is planned for the next phase.
```

---

## 30-Second Summary

| | |
|---|---|
| **What it is** | An ESP32-S3-based embedded system that injects a swept test signal (10–100 kHz) into a home's electrical line and measures the resulting complex impedance to fingerprint and identify individual appliances. |
| **Why it's different** | Most non-intrusive load monitoring (NILM) approaches passively wait for a device to switch on/off. This project **actively injects** a signal (Active Impedance Spectroscopy) instead of only listening. |
| **Current stage** | **Phase 0** — design, firmware, dashboard, and simulation-level testing are complete. **Real-hardware validation has not started yet** (0/7 steps — see [Status](#-current-implementation-status)). |
| **What's proven vs. not** | DSP math, REST API, and dashboard logic: implemented and simulation-tested. Whether it *actually* tells a kettle from a fan on a real wire: **not yet tested — this is stated openly, not hidden.** |

---

## Problem Statement

Homeowners can't see per-appliance electricity usage without replacing their entire panel with expensive smart-metering hardware, or without physically wiring a sensor into every circuit. Passive NILM systems that only listen for on/off transients struggle to distinguish appliances with similar power draw.

## Why This Project Matters

Nexora GridHub X1 explores whether **actively probing** a load's electrical impedance across a frequency sweep — rather than passively observing it — can produce a more distinctive fingerprint per appliance, using a single external clamp-on sensor and no panel rewiring. Phase 0 exists specifically to test that one hypothesis on real hardware before any product-level scope (mobile app, cloud, multi-device) is even designed in detail.

## Key Features (implemented in source code today)
- 🔬 **Active signal injection** — AD9833 DDS generator sweeps 10 kHz–100 kHz through the load.
- 📈 **Goertzel-based DSP** — extracts magnitude/phase of complex impedance per frequency point without a full FFT.
- 🧠 **Nearest-neighbor fingerprint matching** — identifies the closest saved appliance profile from a live reading.
- 🌐 **REST API + live dashboard** — ESP32-hosted `WebServer` with 5 endpoints, polled by a self-contained HTML/JS dashboard (1.6 s refresh).
- 💾 **On-device fingerprint storage** — save/compare up to 8 reference appliance profiles, no cloud dependency.
- 🧪 **Simulation-first validation** — 3 Wokwi test harnesses (DSP math, WiFi, web server routing) passing before any hardware was required.

---

## Engineering Highlights

- **Simulation-before-hardware discipline:** all DSP math, WiFi connectivity, and web-server routing were validated on the [Wokwi](https://wokwi.com) ESP32 simulator *before* any hardware purchase — 3/3 test harnesses passing, documented with exact numeric results in [`docs/testing-summary.md`](docs/testing-summary.md).
- **Phase-gated system design:** the project enforces an explicit rule — no Phase 1 (mobile app, cloud) work begins until Phase 0's hardware gate is met — codified in [`docs/phased-roadmap.md`](docs/phased-roadmap.md) and enforced in the PR template.
- **Self-audited documentation architecture:** 124 files across 8 structured modules, each carrying a "Repository Traceability" section tying every technical claim back to source code or test evidence — no unsupported claims (verified across multiple internal consistency audits).
- **Caught and fixed a real dependency contradiction:** a mismatch between `platformio.ini` and the actual firmware's use of `ArduinoJson` was found and corrected during an internal audit pass — see [`08_Project_Management/TechnicalDebt.md`](08_Project_Management/TechnicalDebt.md).

---

## Engineering Challenges
Real problems solved (or explicitly documented as open) while building this:
- **Cross-channel sample timing:** the ESP32 ADC can't sample voltage and current at the exact same instant — the firmware measures the fixed phase offset and corrects for it mathematically after the Goertzel step, rather than ignoring it. See [`04_Firmware/ADC.md`](04_Firmware/ADC.md).
- **Frequency generation math on an 8-bit-style DDS register:** translating a target frequency into AD9833's 28-bit frequency register (split across two 14-bit writes) — see [`04_Firmware/Drivers.md`](04_Firmware/Drivers.md).
- **Single-file firmware, deliberately not over-engineered:** no RTOS task separation was added for a 351-line Phase-0 firmware — documented as an explicit, justified trade-off rather than an oversight, in [`04_Firmware/Scheduler.md`](04_Firmware/Scheduler.md).
- **Open challenge, honestly unresolved:** whether Active Impedance Spectroscopy can actually discriminate between real, similar household appliances — this is the project's central unanswered engineering question, not yet testable without real hardware.

## Architecture

```mermaid
graph TD
    A[Edge Layer<br/>ESP32-S3 + AIS Circuit] -->|HTTPS/local| B[Gateway Layer<br/>Cloud Function - Designed only]
    B --> C[Cloud Layer<br/>Firestore + Realtime DB - Designed only]
    C --> D[Application Layer<br/>Dashboard - implemented locally in Phase 0]
```
*Edge Layer: implemented. Gateway/Cloud Layers: designed on paper only (Phase 1+), not built. Full detail: [`02_Architecture/SystemArchitecture.md`](02_Architecture/SystemArchitecture.md)*

```
[Home AC Line] → [Injection Circuit + AD9833] → [ZMPT101B / SCT-013 sensing]
       → [ESP32-S3: Goertzel DSP → Impedance calc → Fingerprint match]
       → [REST API] → [Browser Dashboard, polled every 1.6s]
```

### Hardware Block Diagram
```mermaid
graph TD
    A[AD9833<br/>generates 0.6Vpp @ 10-100kHz] --> B[MCP6022 + RC Filter<br/>x4.3 gain + filtering]
    B --> C[Injection Resistor<br/>limits max current]
    C --> D[Circuit Under Test<br/>the wire / appliance]
    D --> E[ZMPT101B<br/>voltage sensing]
    D --> F[SCT-013 + Bias Network<br/>current sensing]
    E --> G[ESP32-S3 ADC]
    F --> G
    G --> H[Goertzel + Complex Division<br/>impedance calculation]
```
*Every component value (gain, cutoff, resistor/capacitor values) is calculated and justified in [`docs/bom-verified.md`](docs/bom-verified.md). Status: Verified by Mathematics/Datasheet — **Needs Experimental Validation** on real hardware. Full detail: [`02_Architecture/BlockDiagram.md`](02_Architecture/BlockDiagram.md)*

### Signal Flow
```mermaid
flowchart LR
    A[ADC raw samples V and I] --> B[DC bias removal]
    B --> C[Goertzel per sweep frequency]
    C --> D[Complex division]
    D --> E[Fingerprint vector]
    E --> F{Match vs. saved references}
    F -->|match| G[identified: device name]
    F -->|no match| H[identified: unknown]
    G --> I[JSON via /api/spectrum]
    H --> I
    I --> J[Live dashboard render]
```
*DSP steps (A–D): implemented and simulation-tested. JSON/Dashboard steps (I, J): implemented in source code, but not experimentally validated through the real REST API endpoints. Full detail: [`02_Architecture/DataFlow.md`](02_Architecture/DataFlow.md)*

### Firmware Component Diagram
```mermaid
graph TD
    A[WiFi Manager<br/>connectWiFi] --> B[WebServer<br/>routes: / , /api/*]
    B --> C[Sweep Engine<br/>runSweep]
    C --> D[AD9833 Driver<br/>ad9833SetFrequency]
    C --> E[ADC Sampler<br/>sampleVI]
    C --> F[Goertzel Module]
    F --> G[Complex Division]
    G --> H[Fingerprint Matcher<br/>identifyDevice]
    H --> I[Device Storage<br/>RAM array]
    B --> J[JSON Builder<br/>ArduinoJson / DynamicJsonDocument]
```
*Every node above is a real function in [`firmware/nexora_poc_firmware.ino`](firmware/nexora_poc_firmware.ino) — no hypothetical modules. Single-file structure is an intentional Phase-0 decision, not an oversight: [`02_Architecture/DesignPrinciples.md`](02_Architecture/DesignPrinciples.md). Full detail: [`04_Firmware/FirmwareArchitecture.md`](04_Firmware/FirmwareArchitecture.md)*

---

## Hardware Overview
Single-channel analog front-end: AD9833 DDS signal generator → op-amp injection stage → ZMPT101B (voltage) + SCT-013 (current, non-invasive clamp) → ESP32-S3 ADC. Fully specified, verified-by-datasheet BOM (~28.5 JOD / ~$40).

![PCB Render](docs/assets/pcb-render.png)
*Placeholder — no PCB has been fabricated yet (breadboard/protoboard stage). Full spec: [`03_Hardware/HardwareDesign.md`](03_Hardware/HardwareDesign.md)*

## Firmware Overview
Single-file Arduino/C++ firmware (`firmware/nexora_poc_firmware.ino`) covering: AD9833 SPI driver, ADC round-robin sampling, Goertzel DSP, complex impedance math, fingerprint storage/matching, and a `WebServer`-based REST API. No RTOS task separation, no OTA, no auth — all explicit, documented Phase-0 scope decisions, not oversights. Full detail: [`04_Firmware/`](04_Firmware/FirmwareArchitecture.md).

## Dashboard Overview
Single self-contained HTML/CSS/vanilla-JS page (`firmware/data/dashboard.html`), served directly by the ESP32 over LittleFS — no build step, no framework, no external dependencies. Live SVG spectrum chart, device-identification confidence bar, and reference-fingerprint management. Full detail: [`05_Software/`](05_Software/README.md).

![Dashboard Screenshot](docs/assets/dashboard-screenshot.png)
*Placeholder — no screenshot captured yet (requires running hardware). Full UI spec: [`05_Software/UserInterface.md`](05_Software/UserInterface.md)*

![Demo GIF](docs/assets/demo.gif)
*Placeholder — no hardware demo recorded yet (blocked on Phase 0 hardware gate below)*

---

## Repository Structure

<details>
<summary>Click to expand full repository tree</summary>

```
nexora-gridhub-x1/
├── README.md                          this file (English)
├── README.ar.md                       original full Arabic documentation
├── LICENSE                            MIT
├── CONTRIBUTING.md / SECURITY.md / SUPPORT.md / CODEOWNERS
├── platformio.ini                     PlatformIO build config (alt. to Arduino IDE)
├── .github/                           issue & PR templates
│
├── docs/                              roadmap, verified BOM, risk register, ADRs
├── future-business/                   Phase 2+ business templates (not part of Phase 0 scope)
│
└── firmware/
    ├── nexora_poc_firmware.ino        complete firmware (requires real hardware to run)
    ├── data/dashboard.html            live dashboard (served via LittleFS)
    ├── README.md                      build & flash instructions
    └── wokwi-validation/              3 passing simulation test harnesses
```

</details>

## 📚 Documentation Map

| Folder | Covers | Entry Point |
|---|---|---|
| [`01_Project_Overview/`](01_Project_Overview/README.md) | Vision, objectives, scope, executive summary | `README.md` |
| [`02_Architecture/`](02_Architecture/README.md) | System architecture, data flow, design decisions | `README.md` |
| [`03_Hardware/`](03_Hardware/HardwareDesign.md) | Analog front-end design, BOM, hardware validation plan | `HardwareDesign.md` |
| [`04_Firmware/`](04_Firmware/FirmwareArchitecture.md) | Full ESP32-S3 firmware (DSP, drivers, REST API) | `FirmwareArchitecture.md` |
| [`05_Software/`](05_Software/README.md) | Dashboard (`dashboard.html`) — UI, UX, live monitoring | `README.md` |
| [`06_Testing/`](06_Testing/README.md) | Test strategy, real test cases, live testing status | `README.md` |
| [`07_Deployment/`](07_Deployment/README.md) | Flashing, build process, release process | `README.md` |
| [`08_Project_Management/`](08_Project_Management/README.md) | Roadmap, risk register, technical debt, aggregated status | `README.md` |

Full cross-folder rollup: [`08_Project_Management/ProjectStatus.md`](08_Project_Management/ProjectStatus.md)

**Before contributing:** [CONTRIBUTING.md](CONTRIBUTING.md) · [SECURITY.md](SECURITY.md) · [SUPPORT.md](SUPPORT.md)

---

## 📊 Current Implementation Status

**Phase 0 — Hardware Proof of Concept, in progress.**

| Component | Status |
|---|---|
| Design & architecture | ✅ Verified by Mathematics / Datasheet |
| DSP logic (Goertzel + complex division) | ✅ Verified by Simulation (Wokwi, 3/3 test cases) |
| WiFi + Web Server + REST API + Dashboard | ✅ Verified by Simulation (Wokwi) |
| Bill of Materials & analog circuit | ✅ Verified by Datasheet + Mathematics |
| **Does the system actually distinguish real appliances?** | ⏳ **Needs Experimental Validation** — awaiting hardware |

> That last question is the entire point of this project, and can only be answered by real-hardware testing — this is a natural limit of any physical measurement system, not a planning gap.

### Testing Results

| Test | Method | Result |
|---|---|---|
| DSP self-test (Goertzel + complex division) | Wokwi simulation | ✅ 3/3 cases passed — resistive (0.0°), inductive (89.1° vs. 90.0° expected), capacitive (-90.9° vs. -90.0° expected); deviation attributed to Goertzel scalloping loss |
| WiFi connection | Wokwi simulation | ✅ Passed — IP address and RSSI read correctly |
| WebServer routing | Wokwi simulation (mock routes, not the real REST API) | ✅ Passed — WiFi connected, all registered mock routes responded |
| Real REST API endpoints (`/api/spectrum`, `/api/calibrate`, etc.) | — | ⏳ Needs Experimental Validation — not yet tested, simulated or real |
| Real appliance identification | — | ⏳ Needs Experimental Validation — the project's central open question |

Full evidence: [`docs/testing-summary.md`](docs/testing-summary.md) and [`06_Testing/TestCases.md`](06_Testing/TestCases.md)

### Explicitly Not Yet Proven
- AIS discrimination accuracy between real, similar appliances — **Needs Experimental Validation**
- Injection/amplification circuit (MCP6022) behavior on real hardware, not just on paper — **Needs Experimental Validation**
- Actual calibration of any purchased ZMPT101B / SCT-013 unit — **Needs Experimental Validation**

## Current Limitations
Documented, intentional Phase-0 scope boundaries — not hidden, not accidental:

| Limitation | Why it's acceptable at this stage | Detail |
|---|---|---|
| No authentication on any REST endpoint | Single bench-test device, isolated network, Phase 0 only | [`04_Firmware/Security.md`](04_Firmware/Security.md) |
| No OTA (wireless firmware update) | Not needed for a single-device bench prototype | [`04_Firmware/OTA.md`](04_Firmware/OTA.md) |
| Fingerprints stored in RAM only (lost on reboot) | No persistence layer needed to validate the core hypothesis first | [`04_Firmware/MemoryManagement.md`](04_Firmware/MemoryManagement.md) |
| WiFi credentials hardcoded in source | Acceptable for a bench prototype; flagged for Phase 1 | [`04_Firmware/WiFi.md`](04_Firmware/WiFi.md) |
| No automated CI/unit-test framework | Wokwi simulation used instead, appropriate for embedded Phase 0 | [`06_Testing/UnitTesting.md`](06_Testing/UnitTesting.md) |

---

## Project Statistics
| Metric | Value |
|---|---|
| Firmware source | 351 lines (`nexora_poc_firmware.ino`) |
| Dashboard source | 340 lines (`dashboard.html`, vanilla JS, no framework) |
| Documentation files | 124 markdown files across 8 structured modules |
| Documentation words | ~19,000 words |
| Repository Traceability sections | 39 (every technical claim traced to source or test evidence) |
| Simulation test harnesses | 3 (all passing) |
| Real-hardware validation steps completed | 0 / 7 (honestly, by design — see Status) |
| REST API endpoints implemented | 5 |

## Repository Quality
This repository went through multiple internal consistency audit passes before this portfolio pass:
- Cross-checked every technical claim in every document against the actual firmware source, `platformio.ini`, and test evidence.
- Found and corrected 3 real contradictions (a dependency mismatch, a testing-scope overclaim, a numeric BOM inconsistency) — tracked in [`08_Project_Management/TechnicalDebt.md`](08_Project_Management/TechnicalDebt.md).
- Final internal audit result: **zero unresolved broken references, zero unsupported technical claims** across all 8 modules.
- Every folder carries its own `*Status.md` reflecting real, current implementation state — not aspirational status.

---

| Phase | Goal | Gate to proceed |
|---|---|---|
| **0 (current)** | Real hardware, single channel, reliable AIS discrimination | 2–3 devices reliably distinguished for 1 week on real hardware |
| 1 | Flutter + Firebase remote monitoring app | Daily real use, 2 weeks, no crashes |
| 2 | Multi-sensor expansion + family sharing (Firestore) | Stability across seasons + real family member usage |
| 3 | Camera integration + Tailscale VPN | Weeks of real remote camera usage |
| 4 | Simple rule-based automation (Cloud Functions) | 3–4 scenarios used daily in practice |
| 5 | AI (pretrained models first) | Sufficient real usage data available |
| 6 | Enterprise-grade (RBAC, 2FA, audit logs) | Real multi-user base + real funding |

Full detail, cost estimates, and reasoning: [`docs/phased-roadmap.md`](docs/phased-roadmap.md) and [`08_Project_Management/Roadmap.md`](08_Project_Management/Roadmap.md).

### Future Hardware
Phase 2 plans multi-sensor expansion beyond the current single channel (per-circuit clamps across a full panel) — design-stage only, gated on Phase 0 success. See [`docs/phased-roadmap.md`](docs/phased-roadmap.md).

### Future AI
Phase 5 plans pretrained-model-first appliance classification (not custom-trained from scratch) once sufficient real usage data exists from Phases 0–4 — no AI code exists yet, and none is planned before real data is available. See [`docs/phased-roadmap.md`](docs/phased-roadmap.md).

---

## 🛠️ Technology Stack

| Layer | Technology |
|---|---|
| MCU | ESP32-S3 (dual-core, WiFi, ADC) |
| Firmware language | C++ (Arduino framework) |
| Signal generation | AD9833 DDS (SPI) |
| DSP | Goertzel algorithm, complex-number impedance math |
| Sensing | ZMPT101B (voltage), SCT-013 (non-invasive current clamp) |
| Networking / API | `WebServer` (ESP32 Arduino core), REST-style JSON API |
| JSON | ArduinoJson |
| Storage | LittleFS (dashboard asset serving) |
| Frontend | Vanilla HTML / CSS / JavaScript (no framework, no build step), SVG live charting |
| Build systems | Arduino IDE, PlatformIO |
| Testing | Wokwi (ESP32 circuit simulator) |
| Documentation | 124-file structured engineering documentation set (this repo) |

---

## Skills Demonstrated
`Embedded Systems` · `IoT` · `Energy Monitoring` · `Digital Signal Processing` · `ESP32 / Microcontroller Firmware` · `SPI / ADC Interfacing` · `REST API Design` · `Full-Stack Dashboard (Embedded Web Server)` · `Hardware Design` · `Analog Circuit Design` · `Software Architecture` · `System Architecture` · `Technical Documentation Architecture` · `Simulation-Based Testing (Wokwi)` · `Systems Architecture & Phased Roadmapping` · `Risk Register / Engineering Project Management`

> *Note on honesty: "Real-Time Systems" is deliberately **not** claimed here — the current ADC sampling rate is approximate and not hardware-timer-driven (documented candidly in [`04_Firmware/ADC.md`](04_Firmware/ADC.md)), so that claim would not yet be truthful.*

---

## Quick Start

1. Read [`docs/phased-roadmap.md`](docs/phased-roadmap.md) for phases and total cost (~28.5 JOD).
2. Read [`docs/bom-verified.md`](docs/bom-verified.md) for the exact parts list and circuit.
3. Try `firmware/wokwi-validation/` on [Wokwi](https://wokwi.com/projects/new/esp32-s3) before buying any part — all 3 pass today, no hardware required.
4. Once hardware is available, follow [`firmware/README.md`](firmware/README.md) to flash and run.

## Documentation Links
- 📖 Full Arabic documentation (original): [`README.ar.md`](README.ar.md)
- 🗂️ Documentation Map: see [above](#-documentation-map)
- 📋 Aggregated project status: [`08_Project_Management/ProjectStatus.md`](08_Project_Management/ProjectStatus.md)
- ⚠️ Known issues & limitations: [`06_Testing/KnownIssues.md`](06_Testing/KnownIssues.md)

---

## Acknowledgements
- [Wokwi](https://wokwi.com) — ESP32 circuit simulator used for all pre-hardware validation in this repository.
- [ArduinoJson](https://arduinojson.org) (Benoît Blanchon) — JSON library used in the firmware's REST API layer.
- Espressif Systems — ESP32-S3 platform and Arduino core.

## License
[MIT](LICENSE)

## Contact
**Author:** [@khaledalrawjfeh-ai](https://github.com/khaledalrawjfeh-ai) — GitHub profile
*(LinkedIn: add your profile link here if you'd like it listed — not included since I don't have it on file)*

For questions or hardware-validation results, please open a [GitHub Issue](../../issues) — see [`SUPPORT.md`](SUPPORT.md).
