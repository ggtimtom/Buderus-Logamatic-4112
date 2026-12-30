import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import uart, sensor, binary_sensor, text_sensor, button
from esphome.const import (
    CONF_ID,
    UNIT_CELSIUS,
    UNIT_PERCENT,
    UNIT_MINUTE,
    DEVICE_CLASS_TEMPERATURE,
    DEVICE_CLASS_PROBLEM,
    DEVICE_CLASS_RUNNING,
    STATE_CLASS_MEASUREMENT,
    ENTITY_CATEGORY_DIAGNOSTIC,
)

CODEOWNERS = ["@ggtimtom"]
DEPENDENCIES = ["uart"]
AUTO_LOAD = ["sensor", "binary_sensor", "text_sensor", "button"]

buderus_ns = cg.esphome_ns.namespace("buderus_uart")
BuderusComponent = buderus_ns.class_("BuderusComponent", cg.PollingComponent, uart.UARTDevice)
BuderusDirectModeButton = buderus_ns.class_("BuderusDirectModeButton", button.Button)

CONF_DIRECT_MODE_BUTTON = "direkt_modus_button"

TEMP_SENSORS = [
    "hk0_vorlauf_soll", "hk0_vorlauf_ist", "hk0_raum_ist",
    "hk1_vorlauf_soll", "hk1_vorlauf_ist", "hk1_raum_ist",
    "ww_soll", "ww_ist",
    "kessel_anlagenvorlauf_soll", "kessel_anlagenvorlauf_ist",
    "kessel_sollwert", "kessel_istwert",
    "solar_speicher_sensor", "solar_speicher_mitte", "solar_kollektor_temp",
    "aussentemperatur", "ged_aussentemperatur",
]

DIAG_TEMP_SENSORS = [
    "hk0_kennlinie_plus10", "hk0_kennlinie_null", "hk0_kennlinie_minus10",
    "hk1_kennlinie_plus10", "hk1_kennlinie_null", "hk1_kennlinie_minus10",
]

PERCENT_SENSORS = [
    "hk0_pumpe", "hk0_stellglied",
    "hk1_pumpe", "hk1_stellglied",
    "brenner_soll_modulation", "brenner_ist_modulation",
    "solar_kollektor_pumpe_modulation",
]

MINUTE_SENSORS = [
    "hk0_einschaltoptimierung", "hk0_ausschaltoptimierung",
    "hk1_einschaltoptimierung", "hk1_ausschaltoptimierung",
]

BINARY_SENSORS = [
    "hk0_automatik", "hk0_ww_vorrang", "hk0_sommer", "hk0_tag",
    "hk1_automatik", "hk1_ww_vorrang", "hk1_sommer", "hk1_tag",
    "ww_automatik", "ww_desinfektion", "ww_nachladung", "ww_ferien",
    "ww_manuell", "ww_nachladen", "ww_ausschaltoptimierung",
    "ww_einschaltoptimierung", "ww_tag", "ww_warm", "ww_vorrang", "ww_absenkung_solar",
]

RUNNING_BINARY_SENSORS = ["ww_laden", "ww_ladepumpe", "ww_zirkulationspumpe"]
PROBLEM_BINARY_SENSORS = [
    "ww_fehler_desinfektion", "ww_fehler_fuehler",
    "ww_fehler_ww_bleibt_kalt", "ww_fehler_anode",
]

TEXT_SENSORS = [
    "hk0_schalter", "hk1_schalter", "ww_schalter",
    "solar_umschaltventil", "solar_speicher1_status",
]

CONFIG_SCHEMA = (
    cv.Schema({
        cv.GenerateID(): cv.declare_id(BuderusComponent),
        cv.Optional(CONF_DIRECT_MODE_BUTTON): button.button_schema(BuderusDirectModeButton),
        **{
            cv.Optional(k): sensor.sensor_schema(
                unit_of_measurement=UNIT_CELSIUS,
                accuracy_decimals=1 if "raum_ist" in k else 0,
                device_class=DEVICE_CLASS_TEMPERATURE,
                state_class=STATE_CLASS_MEASUREMENT,
            )
            for k in TEMP_SENSORS
        },
        **{
            cv.Optional(k): sensor.sensor_schema(
                unit_of_measurement=UNIT_CELSIUS,
                accuracy_decimals=0,
                device_class=DEVICE_CLASS_TEMPERATURE,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            )
            for k in DIAG_TEMP_SENSORS
        },
        **{
            cv.Optional(k): sensor.sensor_schema(
                unit_of_measurement=UNIT_PERCENT,
                accuracy_decimals=0,
                state_class=STATE_CLASS_MEASUREMENT,
            )
            for k in PERCENT_SENSORS
        },
        **{
            cv.Optional(k): sensor.sensor_schema(
                unit_of_measurement=UNIT_MINUTE,
                accuracy_decimals=0,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            )
            for k in MINUTE_SENSORS
        },
        **{cv.Optional(k): binary_sensor.binary_sensor_schema() for k in BINARY_SENSORS},
        **{
            cv.Optional(k): binary_sensor.binary_sensor_schema(device_class=DEVICE_CLASS_RUNNING)
            for k in RUNNING_BINARY_SENSORS
        },
        **{
            cv.Optional(k): binary_sensor.binary_sensor_schema(
                device_class=DEVICE_CLASS_PROBLEM,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            )
            for k in PROBLEM_BINARY_SENSORS
        },
        **{cv.Optional(k): text_sensor.text_sensor_schema() for k in TEXT_SENSORS},
    })
    .extend(cv.polling_component_schema("5s"))
    .extend(uart.UART_DEVICE_SCHEMA)
)

FINAL_VALIDATE_SCHEMA = uart.final_validate_device_schema(
    "buderus_uart",
    baud_rate=1200,
    require_rx=True,
)

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await uart.register_uart_device(var, config)

    if CONF_DIRECT_MODE_BUTTON in config:
        btn = await button.new_button(config[CONF_DIRECT_MODE_BUTTON])
        cg.add(btn.set_parent(var))

    for k in TEMP_SENSORS + DIAG_TEMP_SENSORS + PERCENT_SENSORS + MINUTE_SENSORS:
        if k in config:
            sens = await sensor.new_sensor(config[k])
            cg.add(getattr(var, f"set_{k}_sensor")(sens))

    for k in BINARY_SENSORS + RUNNING_BINARY_SENSORS + PROBLEM_BINARY_SENSORS:
        if k in config:
            bs = await binary_sensor.new_binary_sensor(config[k])
            cg.add(getattr(var, f"set_{k}_sensor")(bs))

    for k in TEXT_SENSORS:
        if k in config:
            ts = await text_sensor.new_text_sensor(config[k])
            cg.add(getattr(var, f"set_{k}_sensor")(ts))
