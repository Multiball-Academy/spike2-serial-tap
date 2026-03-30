# SPIKE 2 Serial Tap

Wireless serial monitor for Stern SPIKE 2 pinball machines. Streams debug output from the CN2 port over WiFi via telnet.

## What It Does

- Connects ESP32 to SPIKE 2 CPU debug port (CN2)
- Streams serial data over WiFi
- Access via telnet from any device on your network
- See boot messages, errors, and (with SD card mod) full debug console

## Hardware Required

- **ESP32-S3 DevKit** (or similar ESP32 with Serial2 support)
- **3 wires** to connect to CN2 header on SPIKE CPU board
- **USB cable** for power (can use SPIKE 2's USB port)

## Wiring

Connect ESP32 to the **CN2 header** on the SPIKE 2 CPU board:

| CN2 Pin | Signal | ESP32 Pin |
|---------|--------|-----------|
| Pin 1 | TX (out) | GPIO16 (RX) |
| Pin 2 | RX (in) | GPIO17 (TX) |
| Pin 3 | GND | GND |

**Important:** GPIO16 and GPIO17 are on the RIGHT side of most ESP32-S3 DevKits, NOT the TX/RX pins near USB.

## Setup

### 1. Install Arduino IDE & ESP32 Support

1. Download [Arduino IDE 2.x](https://www.arduino.cc/en/software)
2. Add ESP32 board support:
   - File → Preferences
   - Add to "Additional boards manager URLs":
     ```
     https://espressif.github.io/arduino-esp32/package_esp32_index.json
     ```
3. Tools → Board → Boards Manager → Search "esp32" → Install

### 2. Configure WiFi Credentials

1. Copy `credentials.h.example` to `credentials.h`
2. Edit `credentials.h` with your WiFi network name and password:
   ```cpp
   const char* WIFI_SSID = "YourNetworkName";
   const char* WIFI_PASSWORD = "YourPassword";
   ```
3. **Note:** `credentials.h` is gitignored and won't be committed

### 3. Upload to ESP32

1. Open `jp_serial_telnet.ino` in Arduino IDE
2. Select board: Tools → Board → esp32 → **ESP32S3 Dev Module**
3. Select port: Tools → Port → **COMx** (your ESP32)
4. Click Upload (→ arrow)
5. If upload fails, hold BOOT button while clicking Upload

### 4. Connect

1. Open Serial Monitor (magnifying glass) at 115200 baud
2. Note the IP address shown after WiFi connects
3. Use telnet to connect:
   ```
   telnet <IP_ADDRESS> 23
   ```
   Or use PuTTY: Host = IP, Port = 23, Connection type = Telnet

## Usage

### Telnet Commands

| Command | Action |
|---------|--------|
| `s` | Show status (IP, signal, bytes received) |
| `q` | Disconnect |

### What You'll See

**On boot:** U-Boot messages, Linux startup, game initialization

**After boot:** Nothing by default. SPIKE 2 requires SD card modification to enable the debug console.

## Enabling Debug Console (Optional)

By default, SPIKE 2 only outputs boot messages. To get live game events:

1. Remove SD card from SPIKE CPU
2. Mount on Linux computer (Windows can't write to ext4)
3. Edit: `spk/packages/spike-2_0_18/etc/init.d/game_console`
4. Change both lines to: `/dev/ttymxc0`
5. Replace SD card

With debug console enabled, you can:
- Start any game mode (including wizard modes)
- Trigger sounds and animations
- Access diagnostic menus

## Troubleshooting

**No WiFi connection:**
- ESP32 only supports 2.4GHz (not 5GHz)
- Check router settings for 2.4GHz band
- Verify credentials in `credentials.h`

**No serial data:**
- Check wiring (TX→RX, RX→TX)
- Verify GPIO16/17 on correct pins (right side of board)
- Try power cycling the pinball machine

**Garbled output:**
- Baud rate mismatch (should be 115200)
- Try swapping TX/RX wires

## Next Steps

- [ ] Enable SPIKE debug console via SD card mod
- [ ] Add WiFi CSI presence detection (ESPectre)
- [ ] Stream data to Home Assistant
- [ ] Build Coach Flip integration

## Resources

- [Mission Pinball Framework - SPIKE Connection](https://missionpinball.org/latest/hardware/spike/connection/)
- [Pinball Info - SPIKE Debug Console](https://www.pinballinfo.com/community/threads/spike-debug-console.49678/)
- [ESPectre - WiFi Presence Detection](https://github.com/francescopace/espectre)

## License

MIT License - Use freely, attribution appreciated.

## Credits

Built for [Multiball Academy](https://multiballacademy.com) Coach Flip project.
