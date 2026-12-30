# Buderus-Logamatic-4112 for ESP-Home
Connection to Buderus Logamatic 4112 over MQTT to Homeassistant

An ESP32 collect the data from the Diagnosis Port of the Logamatic 4112 and send the data to ESPhome.

Sub-D 15pol. 
Pin 14 = GND
Pin 5  = RxD
Pin 1  = Power

ESP8255:
Wire Bridge from Reset to D0,
D7 ESP to Pin 5 SubD


uart:
  id: buderus_bus
  rx_pin: GPIO16
  baud_rate: 1200

buderus_uart:
  uart_id: buderus_bus
  kessel_istwert:
    name: "Kessel Istwert"


1. Kessel & Brenner (6 Werte)

• kessel_anlagenvorlauf_soll ("Anlagenvorlauf Soll")
• kessel_anlagenvorlauf_ist ("Anlagenvorlauf Ist")
• brenner_soll_modulation ("Brenner Soll-Modulation")
• brenner_ist_modulation ("Brenner Ist-Modulation")
• kessel_sollwert ("Kessel Sollwert")
• kessel_istwert ("Kessel Istwert")

2. Solar & Außentemperatur (8 Werte)

• solar_umschaltventil ("Solar Umschaltventil")
• solar_kollektor_pumpe_modulation ("Solarpumpe Modulation")
• solar_speicher_sensor ("Solarspeicher Unten")
• solar_speicher1_status ("Solarspeicher Status")
• solar_speicher_mitte ("Solarspeicher Mitte")
• solar_kollektor_temp ("Kollektortemperatur")
• aussentemperatur ("Außentemperatur")
• ged_aussentemperatur ("Gedämpfte Außentemperatur")

3. Heizkreis 0 & Heizkreis 1 (je 12 Werte)

Ersetze <X> durch 0 oder 1 (und im Namen durch Heizkreis 0 bzw. Heizkreis 1):
• hk<X>_automatik ("Heizkreis <X> Automatik")
• hk<X>_ww_vorrang ("Heizkreis <X> Warmwasservorrang")
• hk<X>_sommer ("Heizkreis <X> Sommerbetrieb")
• hk<X>_tag ("Heizkreis <X> Tagbetrieb")
• hk<X>_vorlauf_soll ("Heizkreis <X> Vorlauf Soll")
• hk<X>_vorlauf_ist ("Heizkreis <X> Vorlauf Ist")
• hk<X>_pumpe ("Heizkreis <X> Pumpe")
• hk<X>_stellglied ("Heizkreis <X> Stellglied")
• hk<X>_schalter ("Heizkreis <X> Schalter")
• hk<X>_kennlinie_plus10 ("Heizkreis <X> Kennlinie +10 °C")
• hk<X>_kennlinie_null ("Heizkreis <X> Kennlinie 0 °C")
• hk<X>_kennlinie_minus10 ("Heizkreis <X> Kennlinie -10 °C")

4. Warmwasser (22 Werte)

• Temperaturen & Status: ww_soll ("Warmwasser Soll"), ww_ist ("Warmwasser Ist"), ww_schalter ("Warmwasser Schalter")
• Pumpen & Betrieb: ww_laden ("Warmwasser Laden"), ww_ladepumpe ("Warmwasser Ladepumpe"), ww_zirkulationspumpe ("Zirkulationspumpe"), ww_automatik ("Warmwasser Automatik"), ww_tag ("Warmwasser Tagbetrieb"), ww_warm ("Warmwasser Warm"), ww_vorrang ("Warmwasser Vorrang")
• Sonderfunktionen: ww_desinfektion ("Thermische Desinfektion"), ww_nachladung ("Warmwasser Nachladung"), ww_nachladen ("Warmwasser Nachladen aktiv"), ww_manuell ("Warmwasser Handbetrieb"), ww_ferien ("Ferienbetrieb"), ww_ausschaltoptimierung ("Ausschaltoptimierung"), ww_einschaltoptimierung ("Einschaltoptimierung"), ww_absenkung_solar ("Solarabsenkung")
• Diagnose / Störungen: ww_fehler_desinfektion ("Störung Desinfektion"), ww_fehler_fuehler ("Störung Warmwasserfühler"), ww_fehler_ww_bleibt_kalt ("Störung Warmwasser bleibt kalt"), ww_fehler_anode ("Störung Schutzanode")

uart:
  id: buderus_bus
  rx_pin: GPIO16
  baud_rate: 1200

buderus_uart:
  uart_id: buderus_bus
  update_interval: 5s

  # 1–3: Kessel & Brenner
  kessel_sollwert:
    name: "Kessel Sollwert"
  kessel_istwert:
    name: "Kessel Istwert"
  brenner_ist_modulation:
    name: "Brenner Modulation"

  # 4–6: Warmwasser
  ww_soll:
    name: "Warmwasser Soll"
  ww_ist:
    name: "Warmwasser Ist"
  ww_laden:
    name: "Warmwasser Laden"

  # 7–8: Heizkreis 0
  hk0_vorlauf_ist:
    name: "Heizkreis 0 Vorlauf Ist"
  hk0_schalter:
    name: "Heizkreis 0 Schalter"

  # 9–10: Solar & Außentemperatur
  solar_kollektor_temp:
    name: "Kollektortemperatur"
  aussentemperatur:
    name: "Außentemperatur"

