
#include "esp_camera.h"
#include "FS.h"
#include "SD_MMC.h"
#include <WiFi.h>
#include <WebServer.h>

// ---------------- Wi-Fi Settings ----------------
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// ---------------- AI Thinker ESP32-CAM Pins ----------------
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27

#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5

#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// ---------------- Project Pins ----------------
#define PIR_PIN       13
#define FLASH_LED_PIN 4

// ---------------- Timing ----------------
const unsigned long PIR_WARMUP_TIME = 30000;
const unsigned long CAPTURE_COOLDOWN = 5000;

unsigned long bootTime = 0;
unsigned long lastCaptureTime = 0;

bool previousMotionState = false;
bool sdReady = false;
bool cameraReady = false;

String latestImagePath = "";
unsigned long imageCount = 0;

// ---------------- Wi-Fi Server ----------------
WebServer server(80);

// ---------------- Camera Initialization ----------------
bool initializeCamera() {

  camera_config_t config = {};

  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;

  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;

  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;

  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;

  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;

  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  if (psramFound()) {
    config.frame_size = FRAMESIZE_VGA;
    config.jpeg_quality = 12;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 15;
    config.fb_count = 1;
  }

  esp_err_t result = esp_camera_init(&config);

  if (result != ESP_OK) {
    Serial.printf("Camera init failed: 0x%x\n", result);
    return false;
  }

  Serial.println("Camera initialized successfully");
  return true;
}

// ---------------- SD Card Initialization ----------------
bool initializeSDCard() {

  // true enables 1-bit SD_MMC mode.
  if (!SD_MMC.begin("/sdcard", true)) {
    Serial.println("microSD mount failed");
    return false;
  }

  uint8_t cardType = SD_MMC.cardType();

  if (cardType == CARD_NONE) {
    Serial.println("No microSD card detected");
    return false;
  }

  Serial.print("microSD Card Size: ");
  Serial.print(SD_MMC.cardSize() / (1024 * 1024));
  Serial.println(" MB");

  return true;
}

// ---------------- Capture and Save Image ----------------
bool captureImage() {

  if (!cameraReady || !sdReady) {
    Serial.println("Camera or SD card not ready");
    return false;
  }

  camera_fb_t* fb = esp_camera_fb_get();

  if (!fb) {
    Serial.println("Camera capture failed");
    return false;
  }

  if (fb->format != PIXFORMAT_JPEG) {
    Serial.println("Captured frame is not JPEG");
    esp_camera_fb_return(fb);
    return false;
  }

  String path = "/MOTION_" + String(millis()) + ".jpg";

  File imageFile = SD_MMC.open(path.c_str(), FILE_WRITE);

  if (!imageFile) {
    Serial.println("Unable to create image file");
    esp_camera_fb_return(fb);
    return false;
  }

  size_t written = imageFile.write(fb->buf, fb->len);

  imageFile.close();
  esp_camera_fb_return(fb);

  if (written == 0) {
    Serial.println("Image write failed");
    return false;
  }

  if (written != fb->len) {
    Serial.println("Warning: Image may be incomplete");
  }

  latestImagePath = path;
  imageCount++;

  Serial.println("Motion image saved: " + path);

  // Brief visual indication using onboard flash LED.
  digitalWrite(FLASH_LED_PIN, HIGH);
  delay(200);
  digitalWrite(FLASH_LED_PIN, LOW);

  return true;
}

// ---------------- Web Dashboard ----------------
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Motion Camera</title>

<style>
body {
  background: #101820;
  color: white;
  font-family: Arial, sans-serif;
  text-align: center;
  padding: 15px;
  margin: 0;
}

.container {
  max-width: 520px;
  margin: auto;
  background: #1e2b38;
  padding: 20px;
  border-radius: 15px;
}

h2 {
  color: #ff4545;
}

.card {
  background: #263c50;
  padding: 15px;
  margin: 12px 0;
  border-radius: 10px;
}

img {
  width: 100%;
  max-width: 460px;
  border-radius: 10px;
  background: black;
}

.value {
  font-size: 20px;
  font-weight: bold;
  color: #42d9ff;
}

button {
  padding: 12px 20px;
  margin: 8px;
  background: #ff4545;
  color: white;
  border: none;
  border-radius: 8px;
}

.footer {
  color: #bbb;
  font-size: 13px;
  margin-top: 20px;
}
</style>
</head>

<body>
<div class="container">

<h2>RAJAN ROBOTICS</h2>
<h3>Smart Motion Detection Camera</h3>

<div class="card">
  Motion Status:
  <div class="value" id="motion">Waiting...</div>
</div>

<div class="card">
  Total Captures:
  <div class="value" id="count">0</div>
</div>

<div class="card">
  Latest Captured Image
  <br><br>
  <img id="photo" alt="No image captured yet">
</div>

<button onclick="refreshData()">REFRESH</button>

<div id="updated">Connecting...</div>

<div class="footer">
Vision to Reality<br>
Rajan Robotics
</div>

</div>

<script>
let previousImage = "";

async function refreshData() {
  try {
    const response = await fetch('/status', {
      cache: 'no-store'
    });

    if (!response.ok) throw new Error('Status unavailable');

    const data = await response.json();

    document.getElementById('motion').innerText =
      data.motion ? 'MOTION DETECTED' : 'NO MOTION';

    document.getElementById('motion').style.color =
      data.motion ? '#ff5555' : '#39df83';

    document.getElementById('count').innerText =
      data.count;

    if (data.hasImage && data.latest !== previousImage) {
      document.getElementById('photo').src =
        '/latest?t=' + Date.now();

      previousImage = data.latest;
    }

    document.getElementById('updated').innerText =
      'Last updated: ' + new Date().toLocaleTimeString();

  } catch(error) {
    document.getElementById('updated').innerText =
      'Connection unavailable';
  }
}

refreshData();
setInterval(refreshData, 2000);
</script>

</body>
</html>
)rawliteral";

// ---------------- HTTP Handlers ----------------
void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

void handleStatus() {

  bool motion = digitalRead(PIR_PIN) == HIGH;

  String json = "{";

  json += "\"motion\":";
  json += (motion ? "true" : "false");

  json += ",\"count\":";
  json += String(imageCount);

  json += ",\"hasImage\":";
  json += (latestImagePath.length() > 0 ? "true" : "false");

  json += ",\"latest\":\"";
  json += latestImagePath;
  json += "\"}";

  server.send(200, "application/json", json);
}

void handleLatestImage() {

  if (!sdReady || latestImagePath.length() == 0) {
    server.send(404, "text/plain", "No image captured yet");
    return;
  }

  File imageFile = SD_MMC.open(
    latestImagePath.c_str(),
    FILE_READ
  );

  if (!imageFile) {
    server.send(404, "text/plain", "Image file not found");
    return;
  }

  server.streamFile(imageFile, "image/jpeg");
  imageFile.close();
}

// ---------------- Setup ----------------
void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("ESP32-CAM Motion Detection Camera");

  pinMode(PIR_PIN, INPUT);
  pinMode(FLASH_LED_PIN, OUTPUT);

  digitalWrite(FLASH_LED_PIN, LOW);

  // Initialize camera
  cameraReady = initializeCamera();

  if (!cameraReady) {
    Serial.println("Camera initialization failed.");
    while (true) {
      delay(1000);
    }
  }

  // Initialize microSD
  sdReady = initializeSDCard();

  if (!sdReady) {
    Serial.println("Insert a compatible FAT32 microSD card.");
    while (true) {
      delay(1000);
    }
  }

  // Start Wi-Fi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("Wi-Fi Access Point Started");

  Serial.print("SSID: ");
  Serial.println(ssid);

  Serial.print("Dashboard: http://");
  Serial.println(WiFi.softAPIP());

  // Start Web Server
  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.on("/latest", handleLatestImage);

  server.begin();

  Serial.println("Web server started");

  bootTime = millis();

  Serial.println("Allow PIR sensor to stabilize.");
}

// ---------------- Main Loop ----------------
void loop() {

  server.handleClient();

  // PIR stabilization period
  if (millis() - bootTime < PIR_WARMUP_TIME) {
    return;
  }

  bool currentMotionState =
    digitalRead(PIR_PIN) == HIGH;

  // Capture only on a new motion event.
  if (currentMotionState && !previousMotionState) {

    if (millis() - lastCaptureTime >= CAPTURE_COOLDOWN) {

      Serial.println("Motion detected!");

      if (captureImage()) {
        lastCaptureTime = millis();
      }
    }
  }

  previousMotionState = currentMotionState;
}
