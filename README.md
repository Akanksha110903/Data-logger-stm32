# STM32 FreeRTOS Data Logger

## 📌 Overview
This project is a **multi-tasking data logger** built on **STM32F407 Discovery** using **FreeRTOS**.  
It logs data from:
- Internal accelerometer
- Internal temperature sensor
- External potentiometer (ADC)

The data is periodically written to an **SD card** and can be accessed via a **UART CLI**.  
An external **EEPROM (I2C)** is used to store configuration parameters like **sampling time** and **alarm threshold** (currently only sampling time is used).

---

## 🧠 Key Concepts Demonstrated
- FreeRTOS preemptive scheduling with time slicing
- ADC with DMA (circular mode)
- Timer-triggered ADC conversion
- SD card interfacing using SPI + FATFS
- I2C EEPROM for configuration storage
- UART interrupt-driven CLI
- Inter-task communication using **Queue**, **Mutex**, and **Notifications**

---

## 🛠 Hardware Used
- STM32F407 Discovery Board
- Internal Accelerometer (on-board)
- Internal Temperature Sensor
- External Potentiometer (connected to PA0)
- SD Card SPI Module
- I2C EEPROM
- USB-UART / TTL Module (for CLI)

---

## 🔌 Hardware Connections

### 📘 EEPROM (I2C)
| STM32 Board | EEPROM |
|------------|--------|
| PB6        | Pin 6 (SCL) |
| PB9        | Pin 5 (SDA) |
| GND        | Pin 4 (VSS) |
| VCC        | Pin 8 (VCC) |
| GND        | Pin 7 (WC) |

---

### 💾 SD Card (SPI)
Communication Used: **SPI**

| STM32 Board | SD Card Module |
|------------|----------------|
| PB13       | SCK |
| PB15       | MOSI |
| PC2        | MISO |
| PB12       | CS |
| GND        | GND |
| 3.3 V      | 3.3 V |

---

### 🖥 UART (TTL Module for CLI)
| STM32 Controller | TTL Module |
|------------------|------------|
| PD8 (USART3_TX)  | RX |
| PB11 (USART3_RX) | TX |
| GND              | GND |
| 3.3 V            | VCC (optional) |

---

### 🎛 ADC Inputs
- **PA0** → External Potentiometer
- Internal Temperature Sensor → Internal ADC channel
- Internal Accelerometer → On-board interface

---

## ⚙️ FreeRTOS Design Decisions

### 🧩 Scheduler
**Preemptive + Time Slicing** for similar priority tasks  
**Reason:**
1. Project uses interrupts  
2. Accelerometer needs continuous sensing  
3. CLI task is low priority and mostly blocked, wakes only on interrupt  

---

### 🔒 Mutex
Used because **sensor data buffer is a shared resource** between:
- `logging_task`
- `accelerometer_sensor_task`
- `temperature_sensor_task`
- `voltage_measure_task`

---

### 📬 Queue
Used to **transfer data from different tasks to print_task** for UART output.

---

## 🧵 Tasks and Priorities

| Task Name | Purpose | Priority |
|----------|---------|----------|
| accelerometer_sensor_task | Separately acquire accelerometer data (and easy debugging) | 4 |
| temperature_sensor_task | Separately acquire temperature data | 4 |
| voltage_measure_task | Separately acquire measured voltage (potentiometer) | 4 |
| logging_task | Collect all sensor data, write to SD card, read file on CLI command | 3 |
| CLI_task | Wakes on UART interrupt, parses command, notifies respective task | 2 |
| Print_task | Receives data from tasks and prints to UART | 2 |
| Config_task | Saves user data to EEPROM | 1 |

---

## 🗃 EEPROM Usage

EEPROM stores:
- Sampling Time ✅ (USED in ADC conversion timing)
- Alarm Threshold ❌ (Currently not used in logic, reserved for future)

Sampling time from EEPROM is used to:
- Control ADC sampling for **temperature sensor**
- Control ADC sampling for **potentiometer**

---

## ▶️ How to Build & Flash

1. Open project in **STM32CubeIDE**
2. Build the project
3. Connect STM32F407 board via USB
4. Flash the firmware
5. Open UART terminal (for CLI and logs)
6. Insert SD card to start logging

---

## 📊 Example Log Format
YYYY-MM-DD HH:MM:SS, x=..., y=..., z=..., temp=..., vol=...


---

## 🧠 High-Level Flow

- Timer triggers ADC
- ADC + DMA fills buffer
- Sensor tasks process data
- Data is protected using Mutex
- logging_task writes data to SD card
- CLI_task handles user commands via UART interrupt
- Print_task prints messages using Queue

---

## 🚀 Future Improvements
- Use alarm threshold in logic
- Add RTC-based accurate timestamp
- Add CSV export support
- Improve error handling for SD card
- Add configuration menu in CLI

---

## ✍️ Author
Akanksha Bhaisare