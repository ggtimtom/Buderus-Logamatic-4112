
# Buderus-Logamatic-4000 for ESP-Home
Connection to Buderus Logamatic 4000 over ESPHome to Homeassistant

An ESP32 collect the data from the Diagnosis Port of the Logamatic 4112 and send the data to ESPhome.

<img width="522" height="797" alt="buderus1" src="https://github.com/user-attachments/assets/a8848dd7-31cd-4079-b939-9c03d6c8eec1" />

## ⚠️ Safety & Liability Disclaimer

**USE AT YOUR OWN RISK!** This is an unofficial community project and is not affiliated with or endorsed by Buderus / Bosch Thermotechnik.

* **Mains Voltage & Heating Safety:** Disconnect the heating system from main power (230V/400V) before opening the controller housing or wiring the diagnostic port.
* **5V vs. 3.3V Logic Levels:** The 15-pin diagnostic port operates at **5V TTL** levels, whereas ESP32 GPIO pins are only **3.3V tolerant**. Always use a bidirectional **5V ↔ 3.3V logic level shifter** (plus a 1 kΩ series resistor on TX) to avoid damaging the microcontroller or the boiler controller.
* **No Warranty:** Provided "AS IS" under the MIT License without any warranty or liability for hardware damage, voided warranties, or heating failures.

## 🔌 Hardware Wiring (15-Pin Sub-D Diagnostic Port)

| Sub-D Pin (15-pol.) | Signal | ESP32 Pin | Notes |
| :--- | :--- | :--- | :--- |
| **Pin 1** | **Power (+5.5V)** | `VIN` / `5V` | Power supply for ESP32 |
| **Pin 5** | **TxD** (Boiler → ESP) | `GPIO16` (`RX`) | Data stream (1200 baud) |
| **Pin 14** | **GND** | `GND` | Common ground |


## ⚠️ Hardware Note & Help Wanted

**Warning:** In my setup, the ESP is connected **directly** to the 15-pin Sub-D diagnostic port **without a level shifter or bus adapter**. While this has been working reliably for years in my installation, it is likely not electrically compliant (5V vs. 3.3V logic levels) and may risk damaging your microcontroller or heating controller. **Use at your own risk!**

Therefore, **I am looking for help:**
I am searching for a **defective Buderus Logamatic 4000 / 4112** controller (or high-resolution **PCB photos** of the main board / central module) to properly trace and understand the circuitry and exact pinout of the **15-pin Sub-D diagnostic port** (especially the `TX` / `RX` lines and voltage levels).

If you have a broken unit you would like to donate or sell, or detailed photos of the PCB around the 15-pin connector, please open an **Issue** in this repository. Any help is greatly appreciated!


```yaml
uart:
  id: buderus_bus
  rx_pin: GPIO16
#  tx_pin: GPIO17
  baud_rate: 1200

external_components:
  - source:
      type: git
      url: https://github.com/ggtimtom/Buderus-Logamatic-4112
      ref: v1.0.0
    components: [ buderus_uart ]
    refresh: 0s

buderus_uart:
  uart_id: buderus_bus
#  direkt_modus_button:
#    name: "Direkt-Modus anfordern"
  kessel_istwert:
    name: "Kessel Istwert"
  kessel_sollwert:
    name: "Kessel Sollwert"
  brenner_ist_modulation:
    name: "Brenner Modulation"
  ww_soll:
    name: "Warmwasser Soll"
  ww_ist:
    name: "Warmwasser Ist"
  ww_laden:
    name: "Warmwasser Laden"
  hk0_vorlauf_soll:
    name: "Heizkreis 0 Vorlauf Soll"
  hk0_vorlauf_ist:
    name: "Heizkreis 0 Vorlauf Ist"
  hk0_schalter:
    name: "Heizkreis 0 Schalter"
  solar_kollektor_temp:
    name: "Kollektortemperatur"
  aussentemperatur:
    name: "Außentemperatur"
  kessel_anlagenvorlauf_soll:
    name: "Anlagenvorlauf Soll"
  kessel_anlagenvorlauf_ist:
    name: "Anlagenvorlauf Ist"
  brenner_soll_modulation:
    name: "Brenner Soll-Modulation"
  ged_aussentemperatur:
    name: "Gedämpfte Außentemperatur"
  solar_speicher_sensor:
    name: "Solarspeicher Unten"
  solar_speicher_mitte:
    name: "Solarspeicher Mitte"
  solar_kollektor_pumpe_modulation:
    name: "Solarpumpe Modulation"
  solar_umschaltventil:
    name: "Solar Umschaltventil"
  solar_speicher1_status:
    name: "Solarspeicher Status"
  hk0_pumpe:
    name: "Heizkreis 0 Pumpe"
  ww_ladepumpe:
    name: "Warmwasser Ladepumpe"
  ww_zirkulationspumpe:
    name: "Zirkulationspumpe"
  # --- Heizkreis 0: Betriebsarten & Heizkennlinie ---
  hk0_automatik:
    name: "Heizkreis 0 Automatik"
  hk0_ww_vorrang:
    name: "Heizkreis 0 Warmwasservorrang"
  hk0_sommer:
    name: "Heizkreis 0 Sommerbetrieb"
  hk0_tag:
    name: "Heizkreis 0 Tagbetrieb"
  hk0_stellglied:
    name: "Heizkreis 0 Stellglied"
  hk0_kennlinie_plus10:
    name: "Heizkreis 0 Kennlinie +10 °C"
  hk0_kennlinie_null:
    name: "Heizkreis 0 Kennlinie 0 °C"
  hk0_kennlinie_minus10:
    name: "Heizkreis 0 Kennlinie -10 °C"

  # --- Warmwasser: Betriebsarten & Sonderfunktionen ---
  ww_schalter:
    name: "Warmwasser Schalter"
  ww_automatik:
    name: "Warmwasser Automatik"
  ww_tag:
    name: "Warmwasser Tagbetrieb"
  ww_warm:
    name: "Warmwasser Warm"
  ww_vorrang:
    name: "Warmwasser Vorrang"
  ww_desinfektion:
    name: "Thermische Desinfektion"
  ww_nachladung:
    name: "Warmwasser Nachladung"
  ww_nachladen:
    name: "Warmwasser Nachladen aktiv"
  ww_manuell:
    name: "Warmwasser Handbetrieb"
  ww_ferien:
    name: "Ferienbetrieb"
  ww_ausschaltoptimierung:
    name: "Ausschaltoptimierung"
  ww_einschaltoptimierung:
    name: "Einschaltoptimierung"
  ww_absenkung_solar:
    name: "Solarabsenkung"

  # --- Warmwasser: Diagnose / Störungen ---
  ww_fehler_desinfektion:
    name: "Störung Desinfektion"
  ww_fehler_fuehler:
    name: "Störung Warmwasserfühler"
  ww_fehler_ww_bleibt_kalt:
    name: "Störung Warmwasser bleibt kalt"
  ww_fehler_anode:
    name: "Störung Schutzanode"

  # --- Heizkreis 1 ---
  hk1_automatik:
    name: "Heizkreis 1 Automatik"
  hk1_ww_vorrang:
    name: "Heizkreis 1 Warmwasservorrang"
  hk1_sommer:
    name: "Heizkreis 1 Sommerbetrieb"
  hk1_tag:
    name: "Heizkreis 1 Tagbetrieb"
  hk1_vorlauf_soll:
    name: "Heizkreis 1 Vorlauf Soll"
  hk1_vorlauf_ist:
    name: "Heizkreis 1 Vorlauf Ist"
  hk1_pumpe:
    name: "Heizkreis 1 Pumpe"
  hk1_stellglied:
    name: "Heizkreis 1 Stellglied"
  hk1_schalter:
    name: "Heizkreis 1 Schalter"
  hk1_kennlinie_plus10:
    name: "Heizkreis 1 Kennlinie +10 °C"
  hk1_kennlinie_null:
    name: "Heizkreis 1 Kennlinie 0 °C"
  hk1_kennlinie_minus10:
    name: "Heizkreis 1 Kennlinie -10 °C"
```

## 🙏 Credits & Acknowledgements

This ESPHome component is based on the reverse-engineering and protocol analysis work of:

https://github.com/GernotAlthammer/buderus_ecomatic4000#home-assistant-integration
https://github.com/knxuf/buderus/blob/master/12264_Buderus.py
https://github.com/flyingflo/logamatic
https://github.com/baetzst/logamatic-mqtt
https://www.holzleitner.com/el/buderus-monitor/index-de.html


