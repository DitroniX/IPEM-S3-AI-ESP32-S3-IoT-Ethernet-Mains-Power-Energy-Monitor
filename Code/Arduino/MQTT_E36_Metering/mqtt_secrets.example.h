/* DitroniX | IPEM S3-AI MQTT E36 Metering | 0.1.0-dev.1
 * Copy to mqtt_secrets.h and edit that private copy. Never commit passwords.
 * https://ditronix.net | https://docs.ditronix.net/projects/ipem-s3-ai/MQTT
 */
#pragma once
#define DEMO_WIFI_SSID "CHANGE_ME"
#define DEMO_WIFI_PASSWORD "CHANGE_ME"
#define DEMO_MQTT_HOST "CHANGE_ME"
#define DEMO_MQTT_PORT 1883
#define DEMO_MQTT_USERNAME ""
#define DEMO_MQTT_PASSWORD ""
/* Wi-Fi TLS only: select IPEM_MQTT_TLS=1, the broker's TLS port, and a valid CA.
 * Certificate verification is never disabled. Leave empty for the LAN TCP demo.
 */
#define DEMO_MQTT_ROOT_CA ""
#define DEMO_NTP_SERVER "pool.ntp.org"
/* Optional Domoticz Custom sensor IDX for uptime in seconds. Zero disables it.
 * Use a dedicated demonstration sensor, never an equipment-control device.
 */
#define DEMO_DOMOTICZ_UPTIME_IDX 0
