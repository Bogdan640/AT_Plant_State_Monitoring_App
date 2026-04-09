# Android Things

## Project Description
This project is a smart plan monitoring system based on Internet of Things (IoT) technology, designed to check the soil moisture level in real-time.
The central component of the system is an ESP8266 NOdeMCU development board, which constantly reads and processes data received from an analog moisture sensor inserted into the soil.
To provide immediate visual feedback, the project utilizes a “traffic light” style consisting of two LEDs, where a green light indicates an optimal hydration state, a red light signals extreme drought and blinking lights is used for overwatering.
Furthermore, the system is fully integrated with a Telegram bot, allowing the user to receive automated alerts, daily status reports and on-demand updates simply by sending the /state command.
Last but not least, the program has been optimized with a “night mode” that automatically reduces the brightness of the LEDs after 10:00 PM.

## Schematics

<img width="772" height="335" alt="image" src="https://github.com/user-attachments/assets/948a1ab6-24d9-4801-8abe-da4ea412084d" />


This section contains the detailed schematic diagram of the Smart Plant Monitoring System, created using Wokwi software.
All components used in the project are presented: the NodeMCU board, the soil moisture sensor, all the wires used and the dual LED (Red and Green) status lights with their respective protection resistors.

## Prerequisites
* **Microcontroller Board:** NodeMCU V3 LUA WiFi (Model: ESP8266, 32M Flash memory). Acts as the main brain of the project, handling Wi-Fi connection and logic.
    * Specification/Purchase Link: https://www.emag.ro/modul-v3-wifi-esp8266-extra-memorie-32m-flash-ai0018-s18/pd/D6QMGGMBM/
* **Soil Moisture Sensor:** XH-M214 12V Soil Moisture Controller Module (the analog capacitive/resistive probe is used to read soil moisture levels).
    * Specification/Purchase Link: https://www.emag.ro/controller-de-umiditate-a-solului-cu-releu-m214-12-v-ai145/pd/DHSFYMMBM/
* **Electronic Components Starter Kit:** Sinbinta Kit (Includes the 400-tie point Breadboard, 5mm Red and Green LEDs, and 220-ohm resistors for the status lights).
    * Specification/Purchase Link: https://www.emag.ro/set-componente-electronice-sinbinta-kit-start-componente-electronice-cu-sursa-cabluri-potentiometru-breadboard-conectare-fara-lipire-compatibil-cu-arduino-r3-mega2560-nano-raspberry-pi-multicolor-ww-3/pd/DVJCXWYBM/
* **Wiring:** 40 Jumper Wires (Model: Female-to-Male, 20cm) used to connect the NodeMCU to the breadboard components.
    * Specification/Purchase Link: https://www.emag.ro/set-40-cabluri-jumper-tata-mama-pentru-breadboard-multicolore-20cm-034-031/pd/DQ8P4G3BM/

## Setup and build

### Phase 1: Hardware Assembly (Wiring & Connections)
* **Power Distribution:** Connect the NodeMCU `3V3` pin to the positive power rail on the breadboard (Red wire) and the `GND` pin to the negative ground rail (Black wire).
* **Soil Moisture Sensor:** Connect the analog probe to the sensor module. Then, connect the module to the NodeMCU: `VCC` to the 3V3 rail, `GND` to the ground rail, and the analog signal pin (`A0`) directly to the `A0` pin on the NodeMCU.
* **Red LED (Drought Alert):** Insert the Red LED into the breadboard. Connect its anode (long leg) to digital pin `D1` on the NodeMCU. Connect the cathode (short leg) to a 220-ohm resistor, and route the other end of the resistor to the common ground rail.
* **Green LED (Optimal Status):** Insert the Green LED next to it. Connect its anode to digital pin `D2`. Connect the cathode to a 220-ohm resistor, grounding the other end.

### Phase 2: Software Environment Setup
* **Arduino IDE Configuration:** Open Arduino IDE, navigate to Preferences, and add the ESP8266 board manager URL. Go to Tools > Board > Boards Manager, search for "esp8266", and install it. Select NodeMCU 1.0 (ESP-12E Module) from the board list.
* **Library Installation:** Go to Sketch > Include Library > Manage Libraries. Search for and install the following required libraries:
    * UniversalTelegramBot (by Brian Lough)
    * ArduinoJson (by Benoit Blanchon)

### Phase 3: Telegram Bot Configuration
* Open the Telegram app and search for the `@BotFather`.
* Send the `/newbot` command, choose a name and username for the bot, and save the generated HTTP API Token.
* Search for `@IDBot` in Telegram, send `/getid`, and save your personal Chat ID (e.g., 8446496708).

### Phase 4: Code Configuration and Deployment
* **Network Setup & API Integration:** Paste the Telegram credentials into the designated macros:
    ```cpp
    #define BOTtoken "YOUR_TOKEN_HERE"
    #define CHAT_ID "YOUR_CHAT_ID_HERE"
    ```
* **Timezone Configuration:** Ensure the NTP server is configured correctly in the `setup()` function to handle the Night Mode logic: `configTime(2 * 3600, 3600, "pool.ntp.org");` (configured for EET/EEST time).
* **Upload:** Connect the NodeMCU to the PC via a micro-USB cable. Select the correct COM port, set the baud rate to `115200`, and click Upload.
* **Testing:** Open the Serial Monitor at 115200 baud to verify the Wi-Fi connection. Insert the sensor into dry/wet soil to test the LED transitions and Telegram notifications.

## 5. Running

### Step 1: System Initialization
* Connect the NodeMCU board to a power source (USB cable)
* Open the Arduino IDE Serial Monitor at 115200 baud.
* Wait for the system to connect to the local Wi-Fi and synchronize the time via the NTP server. The Serial Monitor will display the message "\nSistem Online!" once the initialization is complete.

### Step 2: Testing the Optimal State (Well-watered)
* Insert the moisture sensor probe into a pot with properly watered soil.
* **Expected Result:** The system reads a value between the defined thresholds (150 and 650). The Red LED turns off, and the Green LED turns on, indicating the plant is healthy.

### Step 3: Testing the Drought Alert (Under-watered)
* Remove the sensor from the soil and wipe it completely dry.
* **Expected Result:** The sensor reading drops below the dry threshold (150). The Green LED turns off, and the Red LED turns on. Simultaneously, the Telegram bot automatically sends an emergency drought alert to the smartphone ("Alertă! Pământul este foarte uscat...").

### Step 4: Testing the Flood Alert (Over-watered)
* Submerge the sensor probe in a glass of water to simulate heavy overwatering.
* **Expected Result:** The sensor reading exceeds the maximum threshold (650). Both the Red and Green LEDs will start blinking like a siren. The Telegram bot will immediately send a flood warning message ("Ajutor! Am prea multă apă...").

### Step 5: Testing User Interaction (On-Demand Status)
* Open the Telegram app, navigate to the bot's chat, and send the `/state` command.
* **Expected Result:** Within a few seconds, the bot will reply with the exact analog value currently read by the sensor and a custom status message based on that value ("Status: Perfect! ").

### Step 6: Verifying Time-Based Features (Night Mode)
* Leave the system running past 22:00 or temporarily alter the code to simulate nighttime.
* **Expected Result:** The active LED's brightness drops to approximately 10% (using PWM analogWrite) to ensure it does not disturb the user during the night, resuming full brightness at 8:00 AM.
