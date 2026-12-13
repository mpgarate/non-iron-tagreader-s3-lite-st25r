from esphome import automation
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import nfc, st25r
from esphome.const import CONF_ID, CONF_TRIGGER_ID

DEPENDENCIES = ["nfc", "st25r"]
MULTI_CONF = True
CONF_NFCC_ID = "nfcc_id"
CONF_ON_TAG = "on_tag"
ns = cg.esphome_ns.namespace("tagreader_nfc")
TagListener = ns.class_("TagListener", nfc.NfcTagListener)
TagTrigger = ns.class_("TagTrigger", automation.Trigger.template(cg.std_string, cg.std_string))
_request_listener_slot = (cg.slot_counter("NFC_TAG_LISTENER_COUNT")
                          if hasattr(cg, "slot_counter") else None)

CONFIG_SCHEMA = cv.Schema({
    cv.GenerateID(): cv.declare_id(TagListener),
    cv.GenerateID(CONF_NFCC_ID): cv.use_id(st25r.ST25R),
    cv.Required(CONF_ON_TAG): automation.validate_automation({
        cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(TagTrigger),
    }),
})

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    hub = await cg.get_variable(config[CONF_NFCC_ID])
    if _request_listener_slot is not None:
        _request_listener_slot(str(hub))
    cg.add(hub.register_listener(var))
    for conf in config[CONF_ON_TAG]:
        trigger = cg.new_Pvariable(conf[CONF_TRIGGER_ID], var)
        await automation.build_automation(trigger, [(cg.std_string, "uid"), (cg.std_string, "ndef_id")], conf)
