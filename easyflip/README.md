# EasyFlip

Beginner-friendly, **safe**, crash-free Flipper Zero tools for **Momentum Firmware**.

**Author / credit:** [theodorismmmm](https://github.com/theodorismmmm)

EasyFlip never includes Wi-Fi deauth/jamming, Evil Portal credential harvesting, MouseJack / keystroke injection, rolling-code attacks, or unauthorized cloning. Wireless content stays educational, passive, and diagnostic.

---

## Install on Momentum Firmware

### Option A — Download a pre-built `.fap` (easiest)

1. Open this repository on GitHub → **Actions**.
2. Open the latest successful **Build EasyFlip FAP** workflow run.
3. Download the **`easyflip-fap`** artifact and unzip it.
4. Copy `easyflip.fap` onto the Flipper SD card at:

   ```text
   /ext/apps/Tools/easyflip.fap
   ```

5. Eject safely, then on the Flipper open:

   **Apps → Tools → EasyFlip**

You can copy the file with **qFlipper** (File manager / SD card) or by mounting the SD card on a computer.

### Option B — Build with `ufbt` (Momentum SDK)

```bash
python3 -m pip install --upgrade ufbt
cd easyflip
ufbt update --index-url=https://up.momentum-fw.dev/firmware/directory.json --channel=release
ufbt
```

The FAP is written to `easyflip/dist/easyflip.fap`. Copy it to `/ext/apps/Tools/easyflip.fap` as above.

> Rebuild the FAP after every Momentum firmware update so the SDK API version matches your Flipper.

---

## What’s inside

### Welcome
Splash greeting (**Welcome** / `EasyFlip · Safe Beginner Tools`). Press OK (or wait briefly) for the dashboard. Toggle the splash in **Settings**.

### Dashboard
| Item | What you get |
|------|----------------|
| **Sub-GHz** | Plain-English ISM bands (EU 433.92 / 868.35 MHz, US 315 / 915 MHz), weather / TPMS / remotes, frequency & modulation notes |
| **Infrared** | TV/AC/LED remotes, NEC / Samsung / Sony / RC5, safe learn & organize tips |
| **NFC & RFID** | 13.56 MHz NFC vs 125 kHz RFID, NDEF basics, safe inspection habits |
| **Emergency & Utilities** | Working SOS buzzer + LED, Morse A–Z / 0–9 / SOS, GPIO 3.3V pinout & safety |
| **Add-on Hardware** | Guides for boards you enable in Settings (ESP32 / NRF24) |
| **Settings** | Persist toggles to SD |

### Emergency & Utilities
- **SOS Buzzer & LED Beacon** — Morse `... --- ...` via speaker + red LED; **Start/Stop** and **Back** stop cleanly (speaker acquired/released safely).
- **Morse Quick Reference** — Letters, digits, SOS.
- **GPIO 3.3V Pinout & Safety** — Exact pin numbers and voltage warnings.

### Settings (saved to SD)
Stored at `/ext/apps_data/easyflip/settings.cfg` using FlipperFormat. If the SD card or file is missing, EasyFlip uses safe defaults and does not crash.

| Setting | Values |
|---------|--------|
| ESP32 / Dev Kit | Off / On |
| NRF24 Module | Off / On |
| Welcome Screen | On / Off |
| Tech Details | Simple / Compact Tech |

---

## Project layout

```text
easyflip/
  application.fam          # FAP manifest (Tools, stack 4 KiB)
  easyflip.c / easyflip.h  # App alloc, ViewDispatcher, SceneManager
  easyflip_10px.png        # 10×10 1-bit icon
  helpers/                 # Settings load/save
  scenes/                  # Welcome, menu, guides, SOS, settings…
  dist/easyflip.fap        # Build output (local)
```

---

## Safety & quality

- Momentum-compatible Flipper SDK APIs (`ViewDispatcher` + `SceneManager`)
- Stack size `4 * 1024`, category `Tools`
- All views / timers / speaker ownership freed on exit
- Educational RF only — no offensive tooling

---

## License / credit

Created for the **theodorismmmm/Tools** repository. Credit: **theodorismmmm**.
