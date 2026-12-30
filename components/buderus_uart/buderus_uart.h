#pragma once

#include <cmath>
#include <string>
#include "esphome/core/component.h"
#include "esphome/components/uart/uart.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/button/button.h"

namespace esphome {
namespace buderus_uart {

static const size_t MAX_LINE_LENGTH = 36;
class BuderusComponent;

class BuderusDirectModeButton : public button::Button {
 public:
  void set_parent(BuderusComponent *parent) { this->parent_ = parent; }
  void press_action() override;

 protected:
  BuderusComponent *parent_{nullptr};
};

class BuderusComponent : public PollingComponent, public uart::UARTDevice {
 public:
  void loop() override;
  void update() override;
  void dump_config() override;
  void request_direct_mode();

  // HK0
  void set_hk0_automatik_sensor(binary_sensor::BinarySensor *s) { hk0_automatik_s_ = s; }
  void set_hk0_ww_vorrang_sensor(binary_sensor::BinarySensor *s) { hk0_ww_vorrang_s_ = s; }
  void set_hk0_sommer_sensor(binary_sensor::BinarySensor *s) { hk0_sommer_s_ = s; }
  void set_hk0_tag_sensor(binary_sensor::BinarySensor *s) { hk0_tag_s_ = s; }
  void set_hk0_vorlauf_soll_sensor(sensor::Sensor *s) { hk0_vorlauf_soll_s_ = s; }
  void set_hk0_vorlauf_ist_sensor(sensor::Sensor *s) { hk0_vorlauf_ist_s_ = s; }
  void set_hk0_raum_ist_sensor(sensor::Sensor *s) { hk0_raum_ist_s_ = s; }
  void set_hk0_einschaltoptimierung_sensor(sensor::Sensor *s) { hk0_ein_opt_s_ = s; }
  void set_hk0_ausschaltoptimierung_sensor(sensor::Sensor *s) { hk0_aus_opt_s_ = s; }
  void set_hk0_pumpe_sensor(sensor::Sensor *s) { hk0_pumpe_s_ = s; }
  void set_hk0_stellglied_sensor(sensor::Sensor *s) { hk0_stellglied_s_ = s; }
  void set_hk0_schalter_sensor(text_sensor::TextSensor *s) { hk0_schalter_s_ = s; }
  void set_hk0_kennlinie_plus10_sensor(sensor::Sensor *s) { hk0_kl_p10_s_ = s; }
  void set_hk0_kennlinie_null_sensor(sensor::Sensor *s) { hk0_kl_0_s_ = s; }
  void set_hk0_kennlinie_minus10_sensor(sensor::Sensor *s) { hk0_kl_m10_s_ = s; }

  // HK1
  void set_hk1_automatik_sensor(binary_sensor::BinarySensor *s) { hk1_automatik_s_ = s; }
  void set_hk1_ww_vorrang_sensor(binary_sensor::BinarySensor *s) { hk1_ww_vorrang_s_ = s; }
  void set_hk1_sommer_sensor(binary_sensor::BinarySensor *s) { hk1_sommer_s_ = s; }
  void set_hk1_tag_sensor(binary_sensor::BinarySensor *s) { hk1_tag_s_ = s; }
  void set_hk1_vorlauf_soll_sensor(sensor::Sensor *s) { hk1_vorlauf_soll_s_ = s; }
  void set_hk1_vorlauf_ist_sensor(sensor::Sensor *s) { hk1_vorlauf_ist_s_ = s; }
  void set_hk1_raum_ist_sensor(sensor::Sensor *s) { hk1_raum_ist_s_ = s; }
  void set_hk1_einschaltoptimierung_sensor(sensor::Sensor *s) { hk1_ein_opt_s_ = s; }
  void set_hk1_ausschaltoptimierung_sensor(sensor::Sensor *s) { hk1_aus_opt_s_ = s; }
  void set_hk1_pumpe_sensor(sensor::Sensor *s) { hk1_pumpe_s_ = s; }
  void set_hk1_stellglied_sensor(sensor::Sensor *s) { hk1_stellglied_s_ = s; }
  void set_hk1_schalter_sensor(text_sensor::TextSensor *s) { hk1_schalter_s_ = s; }
  void set_hk1_kennlinie_plus10_sensor(sensor::Sensor *s) { hk1_kl_p10_s_ = s; }
  void set_hk1_kennlinie_null_sensor(sensor::Sensor *s) { hk1_kl_0_s_ = s; }
  void set_hk1_kennlinie_minus10_sensor(sensor::Sensor *s) { hk1_kl_m10_s_ = s; }

  // WW
  void set_ww_automatik_sensor(binary_sensor::BinarySensor *s) { ww_automatik_s_ = s; }
  void set_ww_desinfektion_sensor(binary_sensor::BinarySensor *s) { ww_desinfektion_s_ = s; }
  void set_ww_nachladung_sensor(binary_sensor::BinarySensor *s) { ww_nachladung_s_ = s; }
  void set_ww_ferien_sensor(binary_sensor::BinarySensor *s) { ww_ferien_s_ = s; }
  void set_ww_fehler_desinfektion_sensor(binary_sensor::BinarySensor *s) { ww_fehler_desinfektion_s_ = s; }
  void set_ww_fehler_fuehler_sensor(binary_sensor::BinarySensor *s) { ww_fehler_fuehler_s_ = s; }
  void set_ww_fehler_ww_bleibt_kalt_sensor(binary_sensor::BinarySensor *s) { ww_fehler_kalt_s_ = s; }
  void set_ww_fehler_anode_sensor(binary_sensor::BinarySensor *s) { ww_fehler_anode_s_ = s; }
  void set_ww_laden_sensor(binary_sensor::BinarySensor *s) { ww_laden_s_ = s; }
  void set_ww_manuell_sensor(binary_sensor::BinarySensor *s) { ww_manuell_s_ = s; }
  void set_ww_nachladen_sensor(binary_sensor::BinarySensor *s) { ww_nachladen_s_ = s; }
  void set_ww_ausschaltoptimierung_sensor(binary_sensor::BinarySensor *s) { ww_ausschaltopt_s_ = s; }
  void set_ww_einschaltoptimierung_sensor(binary_sensor::BinarySensor *s) { ww_einschaltopt_s_ = s; }
  void set_ww_tag_sensor(binary_sensor::BinarySensor *s) { ww_tag_s_ = s; }
  void set_ww_warm_sensor(binary_sensor::BinarySensor *s) { ww_warm_s_ = s; }
  void set_ww_vorrang_sensor(binary_sensor::BinarySensor *s) { ww_vorrang_s_ = s; }
  void set_ww_soll_sensor(sensor::Sensor *s) { ww_soll_s_ = s; }
  void set_ww_ist_sensor(sensor::Sensor *s) { ww_ist_s_ = s; }
  void set_ww_ladepumpe_sensor(binary_sensor::BinarySensor *s) { ww_ladepumpe_s_ = s; }
  void set_ww_zirkulationspumpe_sensor(binary_sensor::BinarySensor *s) { ww_zirkpumpe_s_ = s; }
  void set_ww_absenkung_solar_sensor(binary_sensor::BinarySensor *s) { ww_absenkung_solar_s_ = s; }
  void set_ww_schalter_sensor(text_sensor::TextSensor *s) { ww_schalter_s_ = s; }

  // Kessel & Solar
  void set_kessel_anlagenvorlauf_soll_sensor(sensor::Sensor *s) { kessel_av_soll_s_ = s; }
  void set_kessel_anlagenvorlauf_ist_sensor(sensor::Sensor *s) { kessel_av_ist_s_ = s; }
  void set_brenner_soll_modulation_sensor(sensor::Sensor *s) { brenner_soll_mod_s_ = s; }
  void set_brenner_ist_modulation_sensor(sensor::Sensor *s) { brenner_ist_mod_s_ = s; }
  void set_kessel_sollwert_sensor(sensor::Sensor *s) { kessel_soll_s_ = s; }
  void set_kessel_istwert_sensor(sensor::Sensor *s) { kessel_ist_s_ = s; }
  void set_solar_umschaltventil_sensor(text_sensor::TextSensor *s) { solar_ventil_s_ = s; }
  void set_solar_kollektor_pumpe_modulation_sensor(sensor::Sensor *s) { solar_pumpe_mod_s_ = s; }
  void set_solar_speicher_sensor_sensor(sensor::Sensor *s) { solar_speicher_s_ = s; }
  void set_solar_speicher1_status_sensor(text_sensor::TextSensor *s) { solar_status_s_ = s; }
  void set_solar_speicher_mitte_sensor(sensor::Sensor *s) { solar_mitte_s_ = s; }
  void set_solar_kollektor_temp_sensor(sensor::Sensor *s) { solar_kollektor_s_ = s; }
  void set_aussentemperatur_sensor(sensor::Sensor *s) { aussentemp_s_ = s; }
  void set_ged_aussentemperatur_sensor(sensor::Sensor *s) { ged_aussentemp_s_ = s; }

 protected:
  int readline_(uint8_t readch);
  void parse_line_();

  uint8_t buffer_[MAX_LINE_LENGTH]{0};
  size_t pos_{0};
  uint8_t tx_state_{0};
  uint32_t tx_timer_ms_{0};
  bool initial_direct_mode_sent_{false};

  int hk0_automatik_{256}, hk0_ww_vorrang_{256}, hk0_sommer_{256}, hk0_tag_{256}, hk0_vorlauf_soll_{256}, hk0_vorlauf_ist_{256}, hk0_pumpe_{256}, hk0_stellglied_{256}, hk0_ein_opt_{256}, hk0_aus_opt_{256}, hk0_kl_p10_{256}, hk0_kl_0_{256}, hk0_kl_m10_{256};
  float hk0_raum_ist_{NAN};
  std::string hk0_schalter_{"noData"};

  int hk1_automatik_{256}, hk1_ww_vorrang_{256}, hk1_sommer_{256}, hk1_tag_{256}, hk1_vorlauf_soll_{256}, hk1_vorlauf_ist_{256}, hk1_pumpe_{256}, hk1_stellglied_{256}, hk1_ein_opt_{256}, hk1_aus_opt_{256}, hk1_kl_p10_{256}, hk1_kl_0_{256}, hk1_kl_m10_{256};
  float hk1_raum_ist_{NAN};
  std::string hk1_schalter_{"noData"};

  int ww_automatik_{256}, ww_desinfektion_{256}, ww_nachladung_{256}, ww_ferien_{256}, ww_fehler_desinfektion_{256}, ww_fehler_fuehler_{256}, ww_fehler_kalt_{256}, ww_fehler_anode_{256}, ww_laden_{256}, ww_manuell_{256}, ww_nachladen_{256}, ww_ausschaltopt_{256}, ww_einschaltopt_{256}, ww_tag_{256}, ww_warm_{256}, ww_vorrang_{256}, ww_soll_{256}, ww_ist_{256}, ww_ladepumpe_{256}, ww_zirkpumpe_{256}, ww_absenkung_solar_{256};
  std::string ww_schalter_{"noData"};

  int kessel_av_soll_{256}, kessel_av_ist_{256}, brenner_soll_mod_{256}, brenner_ist_mod_{256}, kessel_soll_{256}, kessel_ist_{256};
  std::string solar_ventil_{"noData"}, solar_status_{"noData"};
  int solar_pumpe_mod_{256}, solar_speicher_{256}, solar_mitte_{256}, solar_kollektor_{256}, aussentemp_{256}, ged_aussentemp_{256};

  binary_sensor::BinarySensor *hk0_automatik_s_{nullptr}, *hk0_ww_vorrang_s_{nullptr}, *hk0_sommer_s_{nullptr}, *hk0_tag_s_{nullptr};
  sensor::Sensor *hk0_vorlauf_soll_s_{nullptr}, *hk0_vorlauf_ist_s_{nullptr}, *hk0_raum_ist_s_{nullptr}, *hk0_ein_opt_s_{nullptr}, *hk0_aus_opt_s_{nullptr}, *hk0_pumpe_s_{nullptr}, *hk0_stellglied_s_{nullptr}, *hk0_kl_p10_s_{nullptr}, *hk0_kl_0_s_{nullptr}, *hk0_kl_m10_s_{nullptr};
  text_sensor::TextSensor *hk0_schalter_s_{nullptr};

  binary_sensor::BinarySensor *hk1_automatik_s_{nullptr}, *hk1_ww_vorrang_s_{nullptr}, *hk1_sommer_s_{nullptr}, *hk1_tag_s_{nullptr};
  sensor::Sensor *hk1_vorlauf_soll_s_{nullptr}, *hk1_vorlauf_ist_s_{nullptr}, *hk1_raum_ist_s_{nullptr}, *hk1_ein_opt_s_{nullptr}, *hk1_aus_opt_s_{nullptr}, *hk1_pumpe_s_{nullptr}, *hk1_stellglied_s_{nullptr}, *hk1_kl_p10_s_{nullptr}, *hk1_kl_0_s_{nullptr}, *hk1_kl_m10_s_{nullptr};
  text_sensor::TextSensor *hk1_schalter_s_{nullptr};

  binary_sensor::BinarySensor *ww_automatik_s_{nullptr}, *ww_desinfektion_s_{nullptr}, *ww_nachladung_s_{nullptr}, *ww_ferien_s_{nullptr}, *ww_fehler_desinfektion_s_{nullptr}, *ww_fehler_fuehler_s_{nullptr}, *ww_fehler_kalt_s_{nullptr}, *ww_fehler_anode_s_{nullptr}, *ww_laden_s_{nullptr}, *ww_manuell_s_{nullptr}, *ww_nachladen_s_{nullptr}, *ww_ausschaltopt_s_{nullptr}, *ww_einschaltopt_s_{nullptr}, *ww_tag_s_{nullptr}, *ww_warm_s_{nullptr}, *ww_vorrang_s_{nullptr}, *ww_ladepumpe_s_{nullptr}, *ww_zirkpumpe_s_{nullptr}, *ww_absenkung_solar_s_{nullptr};
  sensor::Sensor *ww_soll_s_{nullptr}, *ww_ist_s_{nullptr};
  text_sensor::TextSensor *ww_schalter_s_{nullptr};

  sensor::Sensor *kessel_av_soll_s_{nullptr}, *kessel_av_ist_s_{nullptr}, *brenner_soll_mod_s_{nullptr}, *brenner_ist_mod_s_{nullptr}, *kessel_soll_s_{nullptr}, *kessel_ist_s_{nullptr};
  text_sensor::TextSensor *solar_ventil_s_{nullptr}, *solar_status_s_{nullptr};
  sensor::Sensor *solar_pumpe_mod_s_{nullptr}, *solar_speicher_s_{nullptr}, *solar_mitte_s_{nullptr}, *solar_kollektor_s_{nullptr}, *aussentemp_s_{nullptr}, *ged_aussentemp_s_{nullptr};
};

}  // namespace buderus_uart
}  // namespace esphome

