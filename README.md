# 🔥 Fire Alarm System (ESP32 + Sensors + Blynk + Python)

A real-time **Fire & Smoke Detection System** built using **ESP32**, multiple sensors, **Blynk IoT**, and a **Python serial listener** that captures images automatically when fire is detected.

This project combines **hardware sensing**, **cloud monitoring**, and **desktop automation** into a single safety system.

---

## 📌 Features

- 🔥 **Flame Detection** (Digital flame sensor)
- 🧪 **Smoke / Gas Detection** (MQ-2 sensor with threshold)
- 🌡 **Temperature & Humidity Monitoring** (DHT11)
- 🔔 **Buzzer Alert** (Triggered on flame detection)
- ☁ **Live Monitoring via Blynk App**
- 🐍 **Python Script listens via Serial and**
  - Detects `FIRE` / `SAFE`
  - Captures webcam images automatically during fire events

---

## 🧠 System Logic (High Level)

| Condition             | Action                                                  |
|-----------------------|---------------------------------------------------------|
| Flame detected        | Sends `FIRE`, turns buzzer ON, Python captures image     |
| Flame not detected    | Sends `SAFE`, buzzer OFF                                 |
| Gas value > threshold | Prints `SMOKE ALERT`                                     |
| Always                | Sends sensor data to Blynk dashboard                     |

---

## 🧩 Hardware Components

- ESP32 Microcontroller  
- Flame Sensor (Digital output – D0)  
- MQ-2 Gas Sensor (Analog output)  
- DHT11 Temperature & Humidity Sensor  
- Active Buzzer  
- Wi-Fi (ESP32 built-in)  
- Laptop / PC with webcam (for Python script)

---

## 🔌 Pin Configuration (ESP32)

| Component           | ESP32 Pin |
|---------------------|-----------|
| Flame Sensor (D0)   | GPIO 18   |
| MQ-2 Gas Sensor     | GPIO 34   |
| Buzzer              | GPIO 25   |
| DHT11 Data Pin      | GPIO 4    |

---

## 📱 Blynk Configuration

| Virtual Pin | Description                  |
|-------------|------------------------------|
| V0          | Gas sensor value             |
| V1          | Temperature (°C)             |
| V2          | Humidity (%)                 |
| V3          | Flame status (1 = Fire)      |
| V4          | Gas alert status (1 = Alert) |

```cpp
#define BLYNK_AUTH_TOKEN "YOUR_TOKEN"
#define WIFI_SSID        "YOUR_WIFI"
#define WIFI_PASSWORD    "YOUR_PASSWORD"
````

---

## 🧪 MQ-2 Gas Sensor Calibration

### How It Works

At startup, the ESP32:

* Takes **20 samples** from the MQ-2 sensor
* Averages readings in **clean air**
* Stores a baseline value
* Compares against:

```cpp
GAS_THRESHOLD = 1500;
```

### Gas Alert Behavior

If gas value exceeds the threshold:

```text
SMOKE ALERT
```

is printed to Serial and alert status is sent to Blynk (V4).

### Notes

* Calibration improves stability but **threshold is fixed**, not adaptive
* Baseline is recalculated **only on startup**
* Ensure **clean air during initialization**

---

## 🐍 Python Serial Listener + Camera

### What It Does

* Connects to ESP32 via USB Serial
* Listens for serial messages:

  * `FIRE` → Flame detected
  * `SAFE` → No flame detected
* On `FIRE` event:

  * Captures **one image per fire cycle**
  * Saves locally with Unix timestamp
  * Prints confirmation message
* Resets when `SAFE` is received

---

### Image Naming Format

```text
fire_alert_<unix_timestamp>.jpg
```

Example:

```text
fire_alert_1705409423.jpg
```

---

## 🛠 Software Requirements

### ESP32 Side

* Arduino IDE (latest version)
* ESP32 Board Package installed
* Required Libraries:

  * Blynk (by Volodymyr Shymanskyy)
  * WiFi (built-in)
  * DHT Sensor Library (by Adafruit)

### Python Side

Install dependencies:

```bash
pip install pyserial opencv-python
```

**Versions**

* Python 3.7+
* pyserial 3.5+
* opencv-python 4.5+

---

## ▶️ How to Run

### 1️⃣ Upload ESP32 Code

* Open Arduino IDE
* Install ESP32 board package via Boards Manager
* Update the following in the code:

  * Wi-Fi SSID & Password
  * Blynk Auth Token
* Select correct ESP32 board and COM port
* Click **Upload**
* Open Serial Monitor to verify initialization

---

### 2️⃣ Run Python Script

Update serial port in `fire_listener.py`:

```python
esp32_port = "COM4"  # Change to COM3, COM5, /dev/ttyUSB0, etc.
```

Run the script:

```bash
python fire_listener.py
```

Expected output:

```text
Listening to ESP32 for FIRE alerts...
```

---

### 3️⃣ Trigger Fire Alert

* Bring flame near the flame sensor
* Buzzer activates (GPIO 25 HIGH)
* ESP32 sends `FIRE`
* Python script captures and saves image
* Blynk app updates in real-time
* Remove flame to send `SAFE`

---

## 🧾 Serial Output Example

```text
🔥🧪🌡 System Ready
-------------------------------------------------
🧪 Calibrating MQ2... Please wait 10s in clean air
✅ MQ2 Baseline: 1250
-------------------------------------------------

SMOKE ALERT
FIRE
Gas: 1820 | Temp: 31°C | Humidity: 55% | Flame: FIRE
ESP32 says: FIRE
🔥 FIRE DETECTED!
📸 Capturing image...
✅ Image saved as fire_alert_1705409423.jpg

SAFE
Gas: 900 | Temp: 29°C | Humidity: 52% | Flame: SAFE
ESP32 says: SAFE
✅ Fire stopped — system reset and ready.
```

---

## 📊 Data Flow Diagram

```text
┌─────────────────────┐
│  ESP32 Sensors      │
├─────────────────────┤
│ • Flame Sensor      │
│ • MQ-2 Gas Sensor   │
│ • DHT11             │
└──────────┬──────────┘
           │
     ┌─────▼─────┐
     │   ESP32    │
     │ Processing │
     └──┬────┬────┘
        │    │
    ┌───▼─┐ ┌▼────────────┐
    │ USB │ │ Wi-Fi        │
    │ Ser │ │ (Blynk)      │
    └───┬─┘ └┬────────────┘
        │    │
┌───────▼────┐ ┌───────────▼───────────┐
│ Python     │ │ Blynk Dashboard        │
│ Script     │ │ (Mobile App)           │
│ Webcam     │ │                         │
└────────────┘ └────────────────────────┘
```

---

## ⚠️ Known Limitations

* MQ-2 is not gas-specific (responds to smoke, LPG, alcohol vapors, etc.)
* DHT11 has low precision (±2°C, ±5% humidity)
* Python captures only one image per fire cycle
* No hardware debounce on flame sensor
* Wi-Fi dependency for Blynk dashboard
* Serial communication is one-way (ESP32 → Python)

---

## 🚀 Possible Improvements

* Adaptive gas threshold
* Email / Telegram alerts
* Multiple image capture or video recording
* SD card logging on ESP32
* Cloud image upload (Firebase / Blynk)
* Web dashboard (instead of Blynk)
* Hardware debounce circuit
* SMS alerts via Twilio
* Machine learning-based flame detection
* Multi-camera support

---

## 🔧 Troubleshooting

### Python Script Won’t Connect

```text
SerialException: [Errno 2] could not open port COM4
```

**Solution**

* Run `python -m serial.tools.list_ports`
* Update `esp32_port`
* Ensure no other application is using the port

---

### Webcam Not Detected

```text
❌ Cannot access webcam
```

**Solution**

* Test:

  ```bash
  python -c "import cv2; print(cv2.VideoCapture(0).isOpened())"
  ```
* Grant camera permissions
* Check USB connection

---

### Blynk Not Updating

**Solution**

* Verify Wi-Fi credentials
* Check Blynk Auth Token
* Ensure 2.4 GHz Wi-Fi (ESP32 does not support 5 GHz)
* Restart ESP32

---

### False Flame Alerts

**Solution**

* Adjust `GAS_THRESHOLD`
* Re-calibrate MQ-2 in clean air
* Check sensor wiring

---

## 📚 References

* ESP32 Documentation
* Blynk Documentation
* DHT11 Sensor Guide
* MQ-2 Gas Sensor Datasheet
* OpenCV Python Documentation

---

## 👨‍💻 Author

**Suprateek Yawagal**

---

## 📄 License

This project is open-source.
Free to modify and use for educational purposes.
