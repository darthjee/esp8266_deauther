/* This software is licensed under the MIT License: https://github.com/spacehuhntech/esp8266_deauther */

#include "settings.h"

#include "A_config.h"     // Default Settings
#include "language.h"     // prnt and prntln
#include "EEPROMHelper.h" // To load and save settings_t
#include "debug.h"

#define MAGIC_NUM 3416245

extern bool writeFile(String path, String& buf);
extern void getRandomMac(uint8_t* mac);
extern bool macValid(uint8_t* mac);

// Field macros for get_json(), which provides str and json
#define JSON_FLAG(_NAME, _VALUE)\
    add_field(str, String(FPSTR(_NAME)), String(_VALUE ? "true" : "false"), false, json);

#define JSON_VALUE(_NAME, _VALUE)\
    add_field(str, String(FPSTR(_NAME)), String(_VALUE), true, json);

#define JSON_INT(_NAME, _VALUE)\
    add_field(str, String(FPSTR(_NAME)), String(_VALUE), false, json);

#define JSON_HEX(_NAME, _BYTES, _LEN)\
    add_field(str, String(FPSTR(_NAME)), hex_string(_BYTES, _LEN), true, json);

#define JSON_DEC(_NAME, _BYTES, _LEN)\
    add_field(str, String(FPSTR(_NAME)), dec_string(_BYTES, _LEN), true, json);


namespace settings {
    // ========== PRIVATE ========== //
    const char* SETTINGS_PATH = "/settings.json";

    settings_t data;
    bool changed = false;

    // Appends value to str, escaped to be the content of a JSON string
    void append_escaped(String& str, const String& value) {
        for (unsigned int i = 0; i < value.length(); i++) {
            const char c = value.charAt(i);

            switch (c) {
                case '"': str  += F("\\\""); break;
                case '\\': str += F("\\\\"); break;
                case '\b': str += F("\\b"); break;
                case '\f': str += F("\\f"); break;
                case '\n': str += F("\\n"); break;
                case '\r': str += F("\\r"); break;
                case '\t': str += F("\\t"); break;
                default:
                    // Other control bytes; UTF-8 bytes (0x80 and above) are kept
                    if (static_cast<uint8_t>(c) < 0x20) {
                        str += static_cast<uint8_t>(c) < 0x10 ? F("\\u000") : F("\\u00");
                        str += String(static_cast<uint8_t>(c), HEX);
                    } else {
                        str += c;
                    }
            }
        }
    }

    // Appends one setting, either as a JSON member or as a "name: value" line
    void add_field(String& str, const String& name, const String& value, bool quoted, bool json) {
        if (!json) {
            str += name;
            str += F(": ");
            str += value;
            str += F("\r\n");
            return;
        }

        str += '"';
        str += name;
        str += F("\":");

        if (quoted) {
            str += '"';
            append_escaped(str, value);
            str += '"';
        } else {
            str += value;
        }

        str += ',';
    }

    String hex_string(const uint8_t* bytes, int len) {
        String str;

        for (int i = 0; i < len; i++) {
            if (i > 0) str += ':';
            if (bytes[i] < 0x10) str += '0';
            str += String(bytes[i], HEX);
        }
        return str;
    }

    String dec_string(const uint8_t* bytes, int len) {
        String str;

        for (int i = 0; i < len; i++) {
            if (i > 0) str += '.';
            str += String(bytes[i]);
        }
        return str;
    }

    // Builds the settings file content, or the plain text shown by print()
    void get_json(String& str, bool json) {
        str = String();
        str.reserve(768);

        if (json) str += '{';

        // Version
        JSON_VALUE(S_JSON_VERSION, DEAUTHER_VERSION);

        // Autosave
        JSON_FLAG(S_JSON_AUTOSAVE, data.autosave.enabled);
        JSON_INT(S_JSON_AUTOSAVETIME, data.autosave.time);

        // Attack
        JSON_FLAG(S_JSON_BEACONCHANNEL, data.attack.attack_all_ch);
        JSON_FLAG(S_JSON_RANDOMTX, data.attack.random_tx);
        JSON_INT(S_JSON_ATTACKTIMEOUT, data.attack.timeout);
        JSON_INT(S_JSON_DEAUTHSPERTARGET, data.attack.deauths_per_target);
        JSON_INT(S_JSON_DEAUTHREASON, data.attack.deauth_reason);
        JSON_FLAG(S_JSON_BEACONINTERVAL, data.attack.beacon_interval == INTERVAL_1S);
        JSON_INT(S_JSON_PROBESPERSSID, data.attack.probe_frames_per_ssid);

        // WiFi
        JSON_INT(S_JSON_CHANNEL, data.wifi.channel);
        JSON_HEX(S_JSON_MACST, data.wifi.mac_st, 6);
        JSON_HEX(S_JSON_MACAP, data.wifi.mac_ap, 6);

        // Sniffer
        JSON_INT(S_JSON_CHTIME, data.sniffer.channel_time);
        JSON_INT(S_JSON_MIN_DEAUTHS, data.sniffer.min_deauth_frames);

        // Access Point
        JSON_VALUE(S_JSON_SSID, data.ap.ssid);
        JSON_VALUE(S_JSON_PASSWORD, data.ap.password);
        JSON_FLAG(S_JSON_HIDDEN, data.ap.hidden);
        JSON_DEC(S_JSON_IP, data.ap.ip, 4);

        // Web Interface
        JSON_FLAG(S_JSON_WEBINTERFACE, data.web.enabled);
        JSON_FLAG(S_JSON_CAPTIVEPORTAL, data.web.captive_portal);
        JSON_FLAG(S_JSON_WEB_SPIFFS, data.web.use_spiffs);
        // lang may fill its whole field, without a terminator
        char lang[sizeof(data.web.lang) + 1] = { 0 };
        memcpy(lang, data.web.lang, sizeof(data.web.lang));
        JSON_VALUE(S_JSON_LANG, lang);

        // CLI
        JSON_FLAG(S_JSON_SERIALINTERFACE, data.cli.enabled);
        JSON_FLAG(S_JSON_SERIAL_ECHO, data.cli.serial_echo);

        // LED
        JSON_FLAG(S_JSON_LEDENABLED, data.led.enabled);

        // Display
        JSON_FLAG(S_JSON_DISPLAYINTERFACE, data.display.enabled);
        JSON_INT(S_JSON_DISPLAY_TIMEOUT, data.display.timeout);

        if (json) str.setCharAt(str.length()-1, '}');
        else str.remove(str.length()-2);
    }

    // ========== PUBLIC ========== //
    void load() {
        debugF("Loading settings...");

        // read data from eeproms
        settings_t newData;

        EEPROMHelper::getObject(SETTINGS_ADDR, newData);

        // calc and check hash
        if (newData.magic_num == MAGIC_NUM) {
            data                  = newData;
            data.version.major    = DEAUTHER_VERSION_MAJOR;
            data.version.minor    = DEAUTHER_VERSION_MINOR;
            data.version.revision = DEAUTHER_VERSION_REVISION;
            debuglnF("OK");
            save();
        } else {
            debuglnF("Invalid Hash");

            /*debug(data.magic_num);
               debugF(" != ");
               debugln(MAGIC_NUM);*/

            reset();
            save();
        }

        // check and fix mac
        if (!macValid(data.wifi.mac_st)) getRandomMac(data.wifi.mac_st);
        if (!macValid(data.wifi.mac_ap)) getRandomMac(data.wifi.mac_ap);

        changed = true;
    }

    void reset() {
        data.magic_num = MAGIC_NUM;

        data.version.major    = DEAUTHER_VERSION_MAJOR;
        data.version.minor    = DEAUTHER_VERSION_MINOR;
        data.version.revision = DEAUTHER_VERSION_REVISION;

        data.autosave.enabled = AUTOSAVE_ENABLED;
        data.autosave.time    = AUTOSAVE_TIME;

        data.attack.attack_all_ch         = ATTACK_ALL_CH;
        data.attack.random_tx             = RANDOM_TX;
        data.attack.timeout               = ATTACK_TIMEOUT;
        data.attack.deauths_per_target    = DEAUTHS_PER_TARGET;
        data.attack.deauth_reason         = DEAUTH_REASON;
        data.attack.beacon_interval       = beacon_interval_t::INTERVAL_100MS;
        data.attack.probe_frames_per_ssid = PROBE_FRAMES_PER_SSID;

        data.wifi.channel = 1;
        getRandomMac(data.wifi.mac_st);
        getRandomMac(data.wifi.mac_ap);

        data.sniffer.channel_time      = CH_TIME;
        data.sniffer.min_deauth_frames = MIN_DEAUTH_FRAMES;

        strncpy(data.ap.ssid, AP_SSID, 32);
        strncpy(data.ap.password, AP_PASSWD, 64);
        data.ap.hidden = AP_HIDDEN;
        uint8_t ip[4] = AP_IP_ADDR;

        memcpy(data.ap.ip, ip, 4);

        data.web.enabled        = WEB_ENABLED;
        data.web.captive_portal = WEB_CAPTIVE_PORTAL;
        data.web.use_spiffs     = WEB_USE_SPIFFS;
        memcpy(data.web.lang, DEFAULT_LANG, 3);

        data.cli.enabled     = CLI_ENABLED;
        data.cli.serial_echo = CLI_ECHO;

        data.led.enabled = USE_LED;

        data.display.enabled = USE_DISPLAY;
        data.display.timeout = DISPLAY_TIMEOUT;

        changed = true;

        debuglnF("Settings reset to default");
    }

    void save(bool force) {
        if (force || changed) {
            EEPROMHelper::saveObject(SETTINGS_ADDR, data);

            changed = false;

            String json_buffer;
            get_json(json_buffer, true);

            if (writeFile(SETTINGS_PATH, json_buffer)) {
                debugF("Settings saved in ");
            } else {
                debugF("ERROR: saving ");
            }

            debugln(SETTINGS_PATH);
        }
    }

    void print() {
        String text;

        get_json(text, false);

        debuglnF("[========== Settings ==========]");
        debugln(text);
    }

    // ===== GETTERS ===== //

    const settings_t& getAllSettings() {
        return data;
    }

    const version_t& getVersion() {
        return data.version;
    }

    const autosave_settings_t& getAutosaveSettings() {
        return data.autosave;
    }

    const attack_settings_t& getAttackSettings() {
        return data.attack;
    }

    const wifi_settings_t& getWifiSettings() {
        return data.wifi;
    }

    const sniffer_settings_t& getSnifferSettings() {
        return data.sniffer;
    }

    const access_point_settings_t& getAccessPointSettings() {
        return data.ap;
    }

    const web_settings_t& getWebSettings() {
        return data.web;
    }

    const cli_settings_t& getCLISettings() {
        return data.cli;
    }

    const led_settings_t& getLEDSettings() {
        return data.led;
    }

    const display_settings_t& getDisplaySettings() {
        return data.display;
    }

    // ===== SETTERS ===== //

    void setAllSettings(settings_t& newSettings) {
        newSettings.version = data.version;
        data                = newSettings;
        changed             = true;
    }

    void setAutosaveSettings(const autosave_settings_t& autosave) {
        data.autosave = autosave;
        changed       = true;
    }

    void setAttackSettings(const attack_settings_t& attack) {
        data.attack = attack;
        changed     = true;
    }

    void setWifiSettings(const wifi_settings_t& wifi) {
        data.wifi = wifi;
        changed   = true;
    }

    void setSnifferSettings(const sniffer_settings_t& sniffer) {
        data.sniffer = sniffer;
        changed      = true;
    }

    void setAccessPointSettings(const access_point_settings_t& ap) {
        data.ap = ap;
        changed = true;
    }

    void setWebSettings(const web_settings_t& web) {
        data.web = web;
        changed  = true;
    }

    void setCLISettings(const cli_settings_t& cli) {
        data.cli = cli;
        changed  = true;
    }

    void setLEDSettings(const led_settings_t& led) {
        data.led = led;
        changed  = true;
    }

    void setDisplaySettings(const display_settings_t& display) {
        data.display = display;
        changed      = true;
    }
}