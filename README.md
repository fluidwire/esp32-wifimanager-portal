# ESP32-WIFIMANAGER-PORTAL — on-device WiFi setup via captive portal

IoT example by [Fluidwire](https://fluidwire.com/).

No hardcoded WiFi credentials. On first boot the ESP32 opens its own access point and a config page — you join it from your phone, pick your network, and enter the password. Credentials are saved to flash and reused on every later boot. This is how field-deployed devices should handle WiFi: nothing secret lives in the firmware.

## What it does

- On boot, tries the last saved WiFi network
- If there's none (or it can't connect), opens an access point called `Fluidwire-Setup` with a captive-portal config page
- You select your network and enter the password from a phone or laptop
- Saves credentials to flash; future boots connect automatically
- On-board LED: solid = connected, blinking = reconnecting
- Hold the BOOT button at reset to wipe saved credentials and re-run setup

## Required hardware

- 1x ESP32 dev board (DevKitC, NodeMCU-32, WROOM, S3 — anything with WiFi)
- Nothing else — uses only the on-board LED

## Required libraries

Install via the Arduino IDE Library Manager (**Sketch → Include Library → Manage Libraries…**):

- **WiFiManager** by tzapu

You also need the ESP32 core installed via **Boards Manager**: search for `esp32` by Espressif Systems.

## Setup

1. Flash this sketch. There is **no `config.h`** — the whole point is that no credentials live in the code.
2. Select **Tools → Board → ESP32 Dev Module** (or your specific board) and the correct COM port.
3. Click **Upload**.

## Expected output

Open **Tools → Serial Monitor**, baud rate **115200**:

```
Starting WiFiManager. If no saved network, join AP "Fluidwire-Setup"
*wm:AutoConnect
*wm:No saved credentials, starting config portal
*wm:Config portal IP: 192.168.4.1
```

On your phone: join the `Fluidwire-Setup` WiFi network. A config page opens automatically (if not, browse to `192.168.4.1`). Tap **Configure WiFi**, choose your network, enter the password, **Save**. Then:

```
*wm:Connecting to SaveD WiFi...
WiFi connected: ip=192.168.1.42
```

## Troubleshooting

- **Config page doesn't open after joining the AP** — open a browser and go to `192.168.4.1` manually. Some phones suppress the captive-portal pop-up.
- **Portal opens every boot** — the saved network is out of range or the password was wrong. Re-enter it; on a good connect it persists.
- **Can't see the `Fluidwire-Setup` network** — the ESP32 (non-S3) is 2.4 GHz only; make sure your phone's WiFi scan isn't filtering to 5 GHz.
- **Want to start over** — hold the BOOT (GPIO0) button while pressing reset; it clears saved credentials and reopens the portal.
- **Portal closes after 3 minutes** — that's the `PORTAL_TIMEOUT`; the device reboots and retries so a headless unit isn't stuck forever. Raise it in the sketch if you need longer.

## License

MIT — see [LICENSE](LICENSE).

## Got stuck?

Drop by [fluidwire.com](https://fluidwire.com/) — we ship IoT building blocks and are happy to help.
