# Optically Isolated Thermal Controller & Hardware Fault Annunciator

A two-layer industrial-style thermal control and safety protection system built on an **Arduino Mega 2560**, combining closed-loop PWM fan control with an independent **LM393** analog comparator and **PC817** optocoupler for galvanically isolated over-temperature tripping.

---

## System Architecture

Industrial and power-generation equipment never rely solely on microcontroller software for critical safety limits. This project separates normal process control from the emergency trip layer:

1. **Closed-Loop Process Control (Software Layer):**
   * Reads an NTC `10kΩ` thermistor voltage divider on `A0` and converts ADC counts to °F using the Steinhart–Hart Beta equation (`β = 3950`).
   * Displays live temperature, fan duty cycle (`0–100%`), and system state on an **LCD1602** (4-bit parallel mode).
   * Proportionally ramps a **DC cooling fan** via PWM (`Pin 9` -> **PN2222** NPN transistor) as temperature rises from `75°F` to `95°F`.

2. **Independent Hardware Trip & Isolation (Safety Layer):**
   * An **LM393** dual voltage comparator continuously monitors the raw thermistor voltage against a manual **10kΩ potentiometer** trip setpoint.
   * When temperature exceeds the hardware threshold—even if microcontroller code were to hang—the LM393 sinks current through a **Red Fault LED** and **PC817 optocoupler**, pulling `Pin 2` (`INPUT_PULLUP`) LOW across an optically isolated barrier.
   * On `HW TRIP`, the controller forces the fan to `100%`, sounds an **active buzzer** (`Pin 8`), and updates the LCD to `STAT: HW TRIP!`.

---

## Hardware Components

* **Controller:** Arduino Mega 2560 R3
* **ICs:** LM393 Dual Voltage Comparator, PC817 Optocoupler
* **Sensors & Input:** 10kΩ NTC Thermistor, 10kΩ Potentiometer (hardware trip setpoint)
* **Actuators & Display:** LCD1602 (16x2), DC Motor + Fan Blade, Active Buzzer, Red Fault LED
* **Power & Protection:** PN2222 NPN Transistor, 1N4007 Flyback Diode, `0.1µF` (`104`) Ceramic Snubber Capacitor, Breadboard Power Supply Module (5V)
* **Resistors:** `220Ω` (x2), `1kΩ`, `2kΩ`, `10kΩ`

---

## Hardware Debugging & EMI Mitigation Notes

During bench testing, starting the brushed DC motor introduced ground bounce and brush arcing that corrupted the LCD1602 display characters. Two industrial mitigation techniques resolved the issue completely:
* **Star Grounding:** Separated the LCD1602 ground return (`VSS`, `RW`, `K`) from the breadboard's high-current motor `-` rail, routing the LCD directly to a dedicated `GND` pin on the Mega 2560.
* **Inductive Snubbing:** Placed a **1N4007 flyback diode** across the DC motor terminals to suppress back-EMF and brush EMI at the source.

---

## How to Deploy (Windows Arduino IDE)

1. Open `thermal_controller/thermal_controller.ino` in **Arduino IDE 2.x**.
2. Select **Tools -> Board -> Arduino AVR Boards -> Arduino Mega or Mega 2560**.
3. Select **Tools -> Port -> COMx** and click **Upload**.
4. Open **Tools -> Serial Monitor** at `9600` baud to view live `Temp_F`, `Fan_Pct`, and `HW_Fault` telemetry.
