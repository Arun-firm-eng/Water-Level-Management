# Automated Tank Water Level Management System

A real-time embedded water management system built on the ARM7 LPC2129 microcontroller. The system uses an HC-SR04 ultrasonic sensor to measure water levels, controls a pump motor automatically, timestamps events using a DS1307 RTC over I2C, and sends GSM SMS alerts via UART.

---

## 🔧 Hardware Used

| Component | Purpose |
|---|---|
| ARM7 LPC2129 | Main microcontroller |
| HC-SR04 Ultrasonic Sensor | Water level distance measurement |
| DS1307 RTC | Timestamps fill/drain events via I2C |
| GSM Module (SIM800L) | SMS alert notifications via UART |
| DC Motor + Relay | Pump control |
| LCD (4-bit mode) | Live status display |

---

## 🏗️ System Flow

```
HC-SR04 Sensor
     |
     v
Measure Distance (cm)
     |
     +---> Water Level < 10cm? --> Turn OFF Pump + Send SMS "Tank Filled"
     |
     +---> Water Level > 30cm? --> Turn ON Pump  + Send SMS "Tank Empty"
     |
     v
Log timestamp via DS1307 RTC (I2C)
Display status on LCD
```

---

## 📁 Project Structure

```
Water-Level-Management/
├── src/
│   ├── mini_pro_main.c      # Main application logic
│   ├── RTC_FINAL.c          # DS1307 RTC driver (I2C)
│   ├── 4BIT_LCD.c           # LCD driver implementation
│   ├── 4BIT_LCD.h           # LCD driver header
│   ├── 4BIT_LCD_header.h    # LCD helper header
│   ├── I2C_header.h         # I2C driver header
│   ├── UART_header.h        # UART / GSM driver header
│   ├── rtc_header.h         # RTC function declarations
│   └── delay.h              # Software delay utilities
├── .gitignore
└── README.md
```

---

## ⚙️ Key Parameters

| Parameter | Value |
|---|---|
| Pump ON threshold | Water level > 30 cm |
| Pump OFF threshold | Water level < 10 cm |
| Ultrasonic trigger pulse | 10 µs |
| Timer resolution | 1 µs (T1PR = 14) |
| Distance formula | duration_us / 58 |
| GSM baud rate | Configured via UART0 |
| RTC interface | I2C at address 0x68 |

---

## 🚀 How to Build

1. Open Keil uVision 5
2. Create a new project targeting **LPC2129**
3. Add all `.c` files from the `src/` folder
4. Include all header files
5. Build and flash to LPC2129

---

## 💡 Key Concepts Demonstrated

- Ultrasonic sensor interfacing using hardware timer (T1)
- I2C communication with DS1307 RTC for event timestamping
- GSM SMS alerting via AT commands over UART
- Relay-based pump motor control via GPIO
- 4-bit LCD display for real-time status output
- Threshold-based automated control logic

---

## 🛠️ Tools & Environment

- **IDE:** Keil uVision 5
- **Target MCU:** NXP LPC2129 (ARM7TDMI-S)
- **Language:** Embedded C
- **Simulation:** Proteus 8 Professional
