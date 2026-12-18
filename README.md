# Biomimetic Canine Electronic Nose (E-Nose)

An ESP32-S3 hazardous gas detection prototype inspired by the airflow dynamics of a canine nasal turbinate chamber, paired with an MQ-series gas sensor array and Wokwi circuit simulation.

![Prototype Overview](hardware/prototype_diagram.jpg)

## Repository Contents

* **`firmware/canine_enose_esp32s3_firmware.ino`** — ESP32-S3 Arduino firmware for reading multi-sensor gas responses and classifying hazardous vapors at the edge.
* **`hardware/canine_enose_enclosure.scad`** — Parametric OpenSCAD model of the biomimetic canine turbinate airflow chamber.
* **`simulation/canine_enose_wokwi_diagram.json`** — Wokwi circuit wiring configuration for simulating the ESP32-S3 and sensor array without physical hardware.

## Hardware & Sensors
* **Microcontroller:** ESP32-S3
* **Sensor Array:** MQ-2 (combustible gases/smoke), MQ-135 (air quality/ammonia/benzene), MQ-3 (alcohol/VOCs)
* **Enclosure:** 3D-printable OpenSCAD turbinate channel design

## How to Run
1. **Simulation:** Import `firmware/canine_enose_esp32s3_firmware.ino` and `simulation/canine_enose_wokwi_diagram.json` into [Wokwi](https://wokwi.com) to test the circuit and serial output in your browser.
2. **3D Enclosure:** Open `hardware/canine_enose_enclosure.scad` in [OpenSCAD](https://openscad.org) to inspect or export the `.stl` mesh for 3D printing.
3. **Hardware Deployment:** Flash the `.ino` firmware onto an ESP32-S3 via Arduino IDE or PlatformIO.
