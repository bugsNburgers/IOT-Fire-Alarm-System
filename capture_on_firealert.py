import serial
import cv2
import time

esp32_port = "COM4"   # Change to your ESP32 port
baud_rate = 115200

# Initialize Serial
ser = serial.Serial(esp32_port, baud_rate, timeout=1)
time.sleep(2)
print("Listening to ESP32 for FIRE alerts...")

# Initialize camera
cam = cv2.VideoCapture(0)
if not cam.isOpened():
    print("❌ Cannot access webcam. Check permissions or camera connection.")
    exit()

fire_active = False
captured_during_fire = False

while True:
    line = ser.readline().decode('utf-8', errors='ignore').strip()

    if line:
        print(f"ESP32 says: {line}")

        if "FIRE" in line.upper():
            if not fire_active:
                fire_active = True
                captured_during_fire = False
                print("🔥 FIRE DETECTED!")
            if not captured_during_fire:
                print("📸 Capturing image...")
                ret, frame = cam.read()
                if ret:
                    filename = f"fire_alert_{int(time.time())}.jpg"
                    cv2.imwrite(filename, frame)
                    print(f"✅ Image saved as {filename}")
                else:
                    print("❌ Camera capture failed.")
                captured_during_fire = True

        elif "SAFE" in line.upper():
            if fire_active:
                print("✅ Fire stopped — system reset and ready.")
            fire_active = False
            captured_during_fire = False

cam.release()
ser.close()