/*
 * ESP32 WiFiManager Captive Portal
 * --------------------------------
 * No hardcoded WiFi credentials. On first boot (or when it can't connect)
 * the ESP32 opens its own access point and a captive-portal config page.
 * You join the AP from your phone, pick your network, and enter the password.
 * Credentials are saved to flash and reused on every later boot.
 *
 * Required libraries (install via Library Manager):
 *   - "WiFiManager" by tzapu
 *
 * Board: any ESP32 dev board (ESP32 core for Arduino installed via Boards Mgr)
 *
 * No wiring required — uses only the on-board LED (GPIO2 on most dev boards)
 * to show connection state.
 *
 * Setup:
 *   1. Flash this sketch (no config.h needed — there are no secrets).
 *   2. Open Serial Monitor at 115200.
 *   3. On your phone, join the "Fluidwire-Setup" WiFi network.
 *   4. A config page opens automatically. Tap "Configure WiFi", pick your
 *      network, enter the password, Save. The ESP32 reboots and connects.
 *
 * To wipe saved credentials and re-run the portal, hold BOOT (GPIO0) low
 * at reset, or call wm.resetSettings() — see RESET_PIN below.
 *
 * (c) 2026 Fluidwire. Released under the MIT License.
 * https://github.com/fluidwire
 */

#include <WiFi.h>
#include <WiFiManager.h>   // tzapu/WiFiManager

#define LED_PIN        2     // on-board LED on most ESP32 dev boards
#define RESET_PIN      0     // BOOT button — hold low at reset to clear creds
#define AP_NAME        "Fluidwire-Setup"
#define PORTAL_TIMEOUT 180   // seconds to wait in the portal before giving up

WiFiManager wm;

void setup() {
  Serial.begin(115200);
  delay(200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(RESET_PIN, INPUT_PULLUP);
  digitalWrite(LED_PIN, LOW);

  // Hold the BOOT button at reset to forget the saved network.
  if (digitalRead(RESET_PIN) == LOW) {
    Serial.println("BOOT held: clearing saved WiFi credentials");
    wm.resetSettings();
  }

  // Close the portal after PORTAL_TIMEOUT so a headless device isn't stuck.
  wm.setConfigPortalTimeout(PORTAL_TIMEOUT);

  Serial.printf("Starting WiFiManager. If no saved network, join AP \"%s\"\n",
                AP_NAME);

  // Tries saved creds first; if none/again-fails, opens the captive portal.
  bool connected = wm.autoConnect(AP_NAME);

  if (!connected) {
    Serial.println("Portal timed out, no connection. Restarting...");
    delay(1000);
    ESP.restart();
  }

  Serial.printf("WiFi connected: ip=%s\n", WiFi.localIP().toString().c_str());
  digitalWrite(LED_PIN, HIGH);   // solid LED = connected
}

void loop() {
  // If WiFi drops, blink the LED and let it reconnect with saved creds.
  if (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    delay(250);
    return;
  }

  digitalWrite(LED_PIN, HIGH);

  // ---- Your application code goes here ----
  // WiFi is up with credentials the user entered through the portal.
  delay(1000);
}
