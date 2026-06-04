#include <Arduino.h>
#include <WiFi.h>
#include "esp_camera.h"
#include "esp_http_server.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

// ================= WIFI =================
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

// ================= GPIO =================
#define LED_FIRE   2
#define LED_FOUR   12
#define LED_TWO    14
#define LED_RAIN   15

// ================= PHONE =================
String phoneNumber = "YOUR_PHONE_NUMBER";

// ================= FLAGS =================
int smsSent = 0;

// ================= AI HANDLER =================
void sendSMS(String msg)
{
  Serial.println("AT+CMGF=1");
    delay(500);

      Serial.print("AT+CMGS=\"");
        Serial.print(phoneNumber);
          Serial.println("\"");
            delay(500);

              Serial.println(msg);
                delay(500);

                  Serial.println((char)26);
                    delay(3000);
                    }

                    void handleAI(String label)
                    {
                      digitalWrite(LED_FIRE, LOW);
                        digitalWrite(LED_FOUR, LOW);
                          digitalWrite(LED_TWO, LOW);
                            digitalWrite(LED_RAIN, LOW);

                              String msg = "";

                                if (label == "fire_accident") {
                                    digitalWrite(LED_FIRE, HIGH);
                                        msg = "Fire Accident Detected!";
                                          }
                                            else if (label == "four_wheeler_crashing") {
                                                digitalWrite(LED_FOUR, HIGH);
                                                    msg = "Four Wheeler Crash Detected!";
                                                      }
                                                        else if (label == "two_wheeler_crashing") {
                                                            digitalWrite(LED_TWO, HIGH);
                                                                msg = "Two Wheeler Crash Detected!";
                                                                  }
                                                                    else if (label == "rainy_night_crash") {
                                                                        digitalWrite(LED_RAIN, HIGH);
                                                                            msg = "Night Crash Detected!";
                                                                              }

                                                                                if (msg != "" && smsSent == 0) {
                                                                                    sendSMS(msg);
                                                                                        smsSent = 1;
                                                                                          }

                                                                                            if (label == "No_Accident") {
                                                                                                smsSent = 0;
                                                                                                  }
                                                                                                  }

                                                                                                  // ================= SETUP =================
                                                                                                  void setup()
                                                                                                  {
                                                                                                    WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);

                                                                                                      Serial.begin(115200);

                                                                                                        pinMode(LED_FIRE, OUTPUT);
                                                                                                          pinMode(LED_FOUR, OUTPUT);
                                                                                                            pinMode(LED_TWO, OUTPUT);
                                                                                                              pinMode(LED_RAIN, OUTPUT);

                                                                                                                WiFi.begin(ssid, password);

                                                                                                                  while (WiFi.status() != WL_CONNECTED) {
                                                                                                                      delay(500);
                                                                                                                        }

                                                                                                                          Serial.println("WiFi Connected");
                                                                                                                            Serial.println(WiFi.localIP());

                                                                                                                              camera_config_t config;
                                                                                                                                config.ledc_channel = LEDC_CHANNEL_0;
                                                                                                                                  config.ledc_timer = LEDC_TIMER_0;

                                                                                                                                    config.pin_d0 = 5;
                                                                                                                                      config.pin_d1 = 18;
                                                                                                                                        config.pin_d2 = 19;
                                                                                                                                          config.pin_d3 = 21;
                                                                                                                                            config.pin_d4 = 36;
                                                                                                                                              config.pin_d5 = 39;
                                                                                                                                                config.pin_d6 = 34;
                                                                                                                                                  config.pin_d7 = 35;

                                                                                                                                                    config.pin_xclk = 0;
                                                                                                                                                      config.pin_pclk = 22;
                                                                                                                                                        config.pin_vsync = 25;
                                                                                                                                                          config.pin_href = 23;

                                                                                                                                                            config.pin_sscb_sda = 26;
                                                                                                                                                              config.pin_sscb_scl = 27;

                                                                                                                                                                config.pin_pwdn = 32;
                                                                                                                                                                  config.pin_reset = -1;

                                                                                                                                                                    config.xclk_freq_hz = 20000000;
                                                                                                                                                                      config.pixel_format = PIXFORMAT_JPEG;

                                                                                                                                                                        config.frame_size = FRAMESIZE_QVGA;
                                                                                                                                                                          config.jpeg_quality = 12;
                                                                                                                                                                            config.fb_count = 1;

                                                                                                                                                                              esp_camera_init(&config);
                                                                                                                                                                              }

                                                                                                                                                                              // ================= LOOP =================
                                                                                                                                                                              void loop()
                                                                                                                                                                              {
                                                                                                                                                                                // Example test (replace with real AI input)
                                                                                                                                                                                  String detected = "No_Accident";

                                                                                                                                                                                    handleAI(detected);
                                                                                                                                                                                      delay(2000);
                                                                                                                                                                                      }