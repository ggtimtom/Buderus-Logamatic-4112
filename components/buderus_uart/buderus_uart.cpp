#include "buderus_uart.h"
#include "esphome/core/log.h"

namespace esphome {
namespace buderus_uart {

static const char *const TAG = "buderus_uart";

void BuderusComponent::dump_config() {
  ESP_LOGCONFIG(TAG, "Buderus UART Monitor (1200 Baud / 3964R):");
}

void BuderusComponent::request_direct_mode() {
  ESP_LOGD(TAG, "Requesting Buderus Direct Mode (sending STX)...");
  this->tx_state_ = 1;
  this->tx_timer_ms_ = millis();
  this->write_byte(0x02);
  this->flush();
}

int BuderusComponent::readline_(uint8_t readch) {
  if (readch == 0x82 && this->pos_ > 1 && this->buffer_[this->pos_ - 1] == 0xAF) {
    int rpos = this->pos_;
    this->pos_ = 0;
    return rpos;
  }
  if (this->pos_ < MAX_LINE_LENGTH - 1) {
    this->buffer_[this->pos_++] = readch;
    this->buffer_[this->pos_] = 0;
  } else {
    this->pos_ = 0;
  }
  return -1;
}

void BuderusComponent::loop() {
  if (!this->initial_direct_mode_sent_ && millis() > 3000) {
    this->initial_direct_mode_sent_ = true;
    this->request_direct_mode();
  }

  if (this->tx_state_ != 0 && (millis() - this->tx_timer_ms_ > 2000)) {
    ESP_LOGW(TAG, "3964R TX handshake timeout");
    this->tx_state_ = 0;
  }

  while (this->available() > 0) {
    uint8_t c;
    if (!this->read_byte(&c)) continue;

    if (this->pos_ == 0 && c == 0x02) {
      this->write_byte(0x10);
      this->flush();
      continue;
    }

    if (this->tx_state_ == 1 && c == 0x10) {
      const uint8_t cmd[] = {0xEE, 0x00, 0x00, 0x10, 0x03, 0xFD};
      this->write_array(cmd, sizeof(cmd));
      this->flush();
      this->tx_state_ = 2;
      this->tx_timer_ms_ = millis();
      continue;
    }

    if (this->tx_state_ == 2 && c == 0x10) {
      ESP_LOGI(TAG, "Buderus Direct Mode activated");
      this->tx_state_ = 0;
      continue;
    }

    if (this->readline_(c) > 0) {
      this->write_byte(0x10);
      this->flush();
      this->parse_line_();
    }
  }
}

void BuderusComponent::parse_line_() {
  uint8_t *b = this->buffer_;
  if (b[0] == 0x80) {
    if (b[1] == 0) {
      this->hk0_automatik_ = (b[2] & 4) ? 1 : 0;
      this->hk0_ww_vorrang_ = (b[2] & 8) ? 1 : 0;
      this->hk0_sommer_ = (b[3] & 1) ? 1 : 0;
      this->hk0_tag_ = (b[3] & 2) ? 1 : 0;
      this->hk0_vorlauf_soll_ = b[4];
      this->hk0_vorlauf_ist_ = b[5];
      this->hk0_raum_ist_ = b[7] * 0.5f;
    } else if (b[1] == 6) {
      this->hk0_ein_opt_ = b[2];
      this->hk0_aus_opt_ = b[3];
      this->hk0_pumpe_ = b[4];
      this->hk0_stellglied_ = static_cast<int>(round(b[5] / 2.55f)); // Vorher: b[5];
      if (b[6] & 32) this->hk0_schalter_ = "Aus";
      if (b[6] & 64) this->hk0_schalter_ = "Hand";
      if (b[6] & 128) this->hk0_schalter_ = "Auto";
    } else if (b[1] == 12) {
      this->hk0_kl_p10_ = b[2];
      this->hk0_kl_0_ = b[3];
      this->hk0_kl_m10_ = b[4];
    }
  } else if (b[0] == 0x81) {
    if (b[1] == 0) {
      this->hk1_automatik_ = (b[2] & 4) ? 1 : 0;
      this->hk1_ww_vorrang_ = (b[2] & 8) ? 1 : 0;
      this->hk1_sommer_ = (b[3] & 1) ? 1 : 0;
      this->hk1_tag_ = (b[3] & 2) ? 1 : 0;
      this->hk1_vorlauf_soll_ = b[4];
      this->hk1_vorlauf_ist_ = b[5];
      this->hk1_raum_ist_ = b[7] * 0.5f;
    } else if (b[1] == 6) {
      this->hk1_ein_opt_ = b[2];
      this->hk1_aus_opt_ = b[3];
      this->hk1_pumpe_ = b[4];
      this->hk1_stellglied_ = static_cast<int>(round(b[5] / 2.55f)); // Vorher: b[5];
      if (b[6] & 32) this->hk1_schalter_ = "Aus";
      if (b[6] & 64) this->hk1_schalter_ = "Hand";
      if (b[6] & 128) this->hk1_schalter_ = "Auto";
    } else if (b[1] == 12) {
      this->hk1_kl_p10_ = b[2];
      this->hk1_kl_0_ = b[3];
      this->hk1_kl_m10_ = b[4];
    }
  }
  else if (b[0] == 0x84) {
    if (b[1] == 0) {
      this->ww_automatik_ = (b[2] & 1) ? 1 : 0;
      this->ww_desinfektion_ = (b[2] & 2) ? 1 : 0;
      this->ww_nachladung_ = (b[2] & 4) ? 1 : 0;
      this->ww_ferien_ = (b[2] & 8) ? 1 : 0;
      this->ww_fehler_desinfektion_ = (b[2] & 16) ? 1 : 0;
      this->ww_fehler_fuehler_ = (b[2] & 32) ? 1 : 0;
      this->ww_fehler_kalt_ = (b[2] & 64) ? 1 : 0;
      this->ww_fehler_anode_ = (b[2] & 128) ? 1 : 0;
      this->ww_laden_ = (b[3] & 1) ? 1 : 0;
      this->ww_manuell_ = (b[3] & 2) ? 1 : 0;
      this->ww_nachladen_ = (b[3] & 4) ? 1 : 0;
      this->ww_ausschaltopt_ = (b[3] & 8) ? 1 : 0;
      this->ww_einschaltopt_ = (b[3] & 16) ? 1 : 0;
      this->ww_tag_ = (b[3] & 32) ? 1 : 0;
      this->ww_warm_ = (b[3] & 64) ? 1 : 0;
      this->ww_vorrang_ = (b[3] & 128) ? 1 : 0;
      this->ww_soll_ = b[4];
      this->ww_ist_ = b[5];
      this->ww_ladepumpe_ = (b[7] & 1) ? 1 : 0;
      this->ww_zirkpumpe_ = (b[7] & 2) ? 1 : 0;
      this->ww_absenkung_solar_ = (b[7] & 4) ? 1 : 0;
    } else if (b[1] == 6) {
      if (b[2] & 32) this->ww_schalter_ = "Aus";
      if (b[2] & 64) this->ww_schalter_ = "Hand";
      if (b[2] & 128) this->ww_schalter_ = "Auto";
    }
  } else if (b[0] == 0x85 && b[1] == 0) {
    this->kessel_av_soll_ = b[2];
    this->kessel_av_ist_ = b[3];
  } else if (b[0] == 0x89 && b[1] == 0) {
    this->aussentemp_ = static_cast<int8_t>(b[2]);
    this->ged_aussentemp_ = static_cast<int8_t>(b[3]);
  } else if (b[0] == 0x92) {
    if (b[1] == 0) {
      this->brenner_soll_mod_ = b[2];
      this->brenner_ist_mod_ = b[3];
    } else if (b[1] == 6) {
      this->kessel_soll_ = b[2];
      this->kessel_ist_ = b[3];
    }
  } else if (b[0] == 0x9E) {
    if (b[1] == 0) {
      if (b[4] & 4) this->solar_ventil_ = "Zu";
      if (b[4] & 8) this->solar_ventil_ = "Auf";
      this->solar_pumpe_mod_ = b[7];
    } else if (b[1] == 6) {
      this->solar_speicher_ = b[2];
      switch (b[3]) {
        case 0: this->solar_status_ = "Gesperrt"; break;
        case 1: this->solar_status_ = "Zu wenig Solarer Ertrag"; break;
        case 2: this->solar_status_ = "Low Flow"; break;
        case 3: this->solar_status_ = "High Flow"; break;
        case 4: this->solar_status_ = "Hand ein"; break;
        case 5: this->solar_status_ = "Umschalt-Check"; break;
        default: break;
      }
      this->solar_mitte_ = b[6];
    } else if (b[1] == 24) {
      this->solar_kollektor_ = b[7];
    }
  }
}

void BuderusComponent::update() {
  auto pub_num = [](sensor::Sensor *s, int val) { if (s != nullptr && val != 256) s->publish_state(val); };
  auto pub_flt = [](sensor::Sensor *s, float val) { if (s != nullptr && !std::isnan(val)) s->publish_state(val); };
  auto pub_bin = [](binary_sensor::BinarySensor *s, int val) { if (s != nullptr && val != 256) s->publish_state(val != 0); };
  auto pub_txt = [](text_sensor::TextSensor *s, const std::string &val) { if (s != nullptr && val != "noData") s->publish_state(val); };

  pub_bin(hk0_automatik_s_, hk0_automatik_); pub_bin(hk0_ww_vorrang_s_, hk0_ww_vorrang_); pub_bin(hk0_sommer_s_, hk0_sommer_); pub_bin(hk0_tag_s_, hk0_tag_);
  pub_num(hk0_vorlauf_soll_s_, hk0_vorlauf_soll_); pub_num(hk0_vorlauf_ist_s_, hk0_vorlauf_ist_); pub_flt(hk0_raum_ist_s_, hk0_raum_ist_);
  pub_num(hk0_ein_opt_s_, hk0_ein_opt_); pub_num(hk0_aus_opt_s_, hk0_aus_opt_); pub_num(hk0_pumpe_s_, hk0_pumpe_); pub_num(hk0_stellglied_s_, hk0_stellglied_);
  pub_num(hk0_kl_p10_s_, hk0_kl_p10_); pub_num(hk0_kl_0_s_, hk0_kl_0_); pub_num(hk0_kl_m10_s_, hk0_kl_m10_); pub_txt(hk0_schalter_s_, hk0_schalter_);

  pub_bin(hk1_automatik_s_, hk1_automatik_); pub_bin(hk1_ww_vorrang_s_, hk1_ww_vorrang_); pub_bin(hk1_sommer_s_, hk1_sommer_); pub_bin(hk1_tag_s_, hk1_tag_);
  pub_num(hk1_vorlauf_soll_s_, hk1_vorlauf_soll_); pub_num(hk1_vorlauf_ist_s_, hk1_vorlauf_ist_); pub_flt(hk1_raum_ist_s_, hk1_raum_ist_);
  pub_num(hk1_ein_opt_s_, hk1_ein_opt_); pub_num(hk1_aus_opt_s_, hk1_aus_opt_); pub_num(hk1_pumpe_s_, hk1_pumpe_); pub_num(hk1_stellglied_s_, hk1_stellglied_);
  pub_num(hk1_kl_p10_s_, hk1_kl_p10_); pub_num(hk1_kl_0_s_, hk1_kl_0_); pub_num(hk1_kl_m10_s_, hk1_kl_m10_); pub_txt(hk1_schalter_s_, hk1_schalter_);

  pub_bin(ww_automatik_s_, ww_automatik_); pub_bin(ww_desinfektion_s_, ww_desinfektion_); pub_bin(ww_nachladung_s_, ww_nachladung_); pub_bin(ww_ferien_s_, ww_ferien_);
  pub_bin(ww_fehler_desinfektion_s_, ww_fehler_desinfektion_); pub_bin(ww_fehler_fuehler_s_, ww_fehler_fuehler_); pub_bin(ww_fehler_kalt_s_, ww_fehler_kalt_); pub_bin(ww_fehler_anode_s_, ww_fehler_anode_);
  pub_bin(ww_laden_s_, ww_laden_); pub_bin(ww_manuell_s_, ww_manuell_); pub_bin(ww_nachladen_s_, ww_nachladen_); pub_bin(ww_ausschaltopt_s_, ww_ausschaltopt_);
  pub_bin(ww_einschaltopt_s_, ww_einschaltopt_); pub_bin(ww_tag_s_, ww_tag_); pub_bin(ww_warm_s_, ww_warm_); pub_bin(ww_vorrang_s_, ww_vorrang_);
  pub_num(ww_soll_s_, ww_soll_); pub_num(ww_ist_s_, ww_ist_); pub_bin(ww_ladepumpe_s_, ww_ladepumpe_); pub_bin(ww_zirkpumpe_s_, ww_zirkpumpe_); pub_bin(ww_absenkung_solar_s_, ww_absenkung_solar_);
  pub_txt(ww_schalter_s_, ww_schalter_);

  pub_num(kessel_av_soll_s_, kessel_av_soll_); pub_num(kessel_av_ist_s_, kessel_av_ist_); pub_num(brenner_soll_mod_s_, brenner_soll_mod_); pub_num(brenner_ist_mod_s_, brenner_ist_mod_);
  pub_num(kessel_soll_s_, kessel_soll_); pub_num(kessel_ist_s_, kessel_ist_);
  pub_txt(solar_ventil_s_, solar_ventil_); pub_num(solar_pumpe_mod_s_, solar_pumpe_mod_); pub_num(solar_speicher_s_, solar_speicher_); pub_txt(solar_status_s_, solar_status_);
  pub_num(solar_mitte_s_, solar_mitte_); pub_num(solar_kollektor_s_, solar_kollektor_); pub_num(aussentemp_s_, aussentemp_); pub_num(ged_aussentemp_s_, ged_aussentemp_);
}

void BuderusDirectModeButton::press_action() {
  if (this->parent_ != nullptr) this->parent_->request_direct_mode();
}

}  // namespace buderus_uart
}  // namespace esphome
