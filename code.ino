#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MAX30105.h>
#include <heartRate.h>
#include <spo2_algorithm.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Arduino_JSON.h>
#include "esp_sleep.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/timers.h"

//----------------------------------------
// Include the web code
#include "PageIndex.h"

// Pin definitions
#define BUTTON_PIN      32
#define LED_PIN         23

// OLED configuration (128x64)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET     -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// MAX30102 sensor
MAX30105 particleSensor;

// WiFi credentials
const char* ssid = "C";
const char* password = "11111111";

// FreeRTOS handles
TaskHandle_t SensorTaskHandle = NULL;
TaskHandle_t DisplayTaskHandle = NULL;
TaskHandle_t WebTaskHandle = NULL;
TaskHandle_t ButtonTaskHandle = NULL;  // Thêm task cho nút nhấn

// Shared variables (protected by mutex)
SemaphoreHandle_t xMutex;
volatile bool sensorActive = false;
volatile bool systemSleep = false;
volatile bool buttonPressed = false;

// Heart rate và SpO2 variables
int32_t spo2 = 0;
int8_t validSPO2 = 0;
int32_t heartRate = 0;
int8_t validHeartRate = 0;
long lastBeat = 0;

// BUFFER TRUNG BÌNH 5 MẪU BPM
#define BPM_BUFFER_SIZE 5
float bpmBuffer[BPM_BUFFER_SIZE] = {0};  // Buffer lưu 5 giá trị BPM gần nhất
int bpmBufferIndex = 0;                   // Vị trí hiện tại trong buffer
int bpmSamplesCount = 0;                  // Số mẫu hợp lệ trong buffer
float averageBPM = 0;                     // Giá trị BPM trung bình

// Display variables
int graphX = 0;
int displayBuffer[128] = {0};
bool fingerDetected = false;

// PPG Signal Processing
float irValues[200];
int valueIndex = 0;
float dcComponent = 0;
float acComponent = 0;

// SpO2 variables
float irACValue = 0;
float redACValue = 0;
float irDCRatio = 0;
float redDCRatio = 0;

// Web server variables
AsyncWebServer server(80);
AsyncEventSource events("/events");
JSONVar JSON_All_Data;
char currentTime[12];

// Timing variables
unsigned long startTime = 0;
unsigned long currentMillis = 0;

// Function prototypes
void sensorTask(void *pvParameters);
void displayTask(void *pvParameters);
void webTask(void *pvParameters);
void buttonTask(void *pvParameters);  // Thêm prototype cho button task
void drawOLEDDisplay();
void updateWebData();
void enterDeepSleep();
void calculateHRandSPO2(uint32_t irValue, uint32_t redValue);
float getPPGSignal(uint32_t irValue);
void updateDCComponent(uint32_t irValue);
void addToBPMMBuffer(float bpmValue);  // Thêm BPM vào buffer
float calculateAverageBPM();           // Tính trung bình BPM

//----------------------------------------
// Thêm giá trị BPM vào buffer (5 mẫu)
void addToBPMMBuffer(float bpmValue) {
  // Thêm giá trị mới vào buffer
  bpmBuffer[bpmBufferIndex] = bpmValue;
  bpmBufferIndex = (bpmBufferIndex + 1) % BPM_BUFFER_SIZE;
  
  // Tăng số mẫu hợp lệ (tối đa 5)
  if (bpmSamplesCount < BPM_BUFFER_SIZE) {
    bpmSamplesCount++;
  }
}

//----------------------------------------
// Tính trung bình của buffer BPM
float calculateAverageBPM() {
  if (bpmSamplesCount == 0) {
    return 0;
  }
  
  float sum = 0;
  int validCount = 0;
  
  for (int i = 0; i < bpmSamplesCount; i++) {
    if (bpmBuffer[i] > 30 && bpmBuffer[i] < 200) {  // Chỉ tính giá trị hợp lệ
      sum += bpmBuffer[i];
      validCount++;
    }
  }
  
  if (validCount == 0) {
    return 0;
  }
  
  return sum / validCount;
}

//----------------------------------------
// Update DC Component
void updateDCComponent(uint32_t irValue) {
  irValues[valueIndex] = irValue;
  valueIndex = (valueIndex + 1) % 200;
  
  float sum = 0;
  int count = 0;
  for (int i = 0; i < 200; i++) {
    if (irValues[i] > 0) {
      sum += irValues[i];
      count++;
    }
  }
  
  if (count > 0) {
    dcComponent = sum / count;
  }
}

//----------------------------------------
// Get PPG Signal
float getPPGSignal(uint32_t irValue) {
  if (irValue > 10000) {
    fingerDetected = true;
    
    updateDCComponent(irValue);
    
    float acRaw = irValue - dcComponent;
    
    static float filteredAC = 0;
    float alpha = 0.1;
    filteredAC = alpha * acRaw + (1 - alpha) * filteredAC;
    
    return filteredAC;
  } else {
    fingerDetected = false;
    return 0;
  }
}

//----------------------------------------
// Calculate Heart Rate and SpO2 - TRUNG BÌNH 5 MẪU BPM
void calculateHRandSPO2(uint32_t irValue, uint32_t redValue) {
  static int beatDetectedCount = 0;  // Đếm số beat đã phát hiện
  static float lastBPMValues[5] = {0};  // Lưu 5 giá trị BPM gần nhất
  
  if (fingerDetected) {
    // Phát hiện beat
    if (checkForBeat(irValue) == true) {
      long delta = millis() - lastBeat;
      lastBeat = millis();
      
      // Chỉ tính BPM nếu delta hợp lệ (300ms - 1500ms, tương ứng 40-200 BPM)
      if (delta > 300 && delta < 1500) {
        float currentBPM = 60000.0 / delta;  // 60,000ms = 1 phút
        
        // Chỉ tính từ beat thứ 2 trở đi
        if (beatDetectedCount >= 1) {
          // Thêm vào buffer chính
          addToBPMMBuffer(currentBPM);
          
          // Cập nhật mảng phụ
          static int valueIndex = 0;
          lastBPMValues[valueIndex] = currentBPM;
          valueIndex = (valueIndex + 1) % 5;
          
          // Chỉ tính trung bình khi đã có đủ 2 beat
          if (beatDetectedCount >= 2) {
            // Tính trung bình của 5 mẫu gần nhất
            float sum = 0;
            int count = 0;
            
            for (int i = 0; i < 5; i++) {
              if (lastBPMValues[i] > 30 && lastBPMValues[i] < 200) {
                sum += lastBPMValues[i];
                count++;
              }
            }
            
            if (count >= 2) {  // Cần ít nhất 2 mẫu hợp lệ
              averageBPM = sum / count;
              
              // Làm mượt thêm một chút
              static float smoothedBPM = averageBPM;
              smoothedBPM = 0.7 * smoothedBPM + 0.3 * averageBPM;
              
              // Gán giá trị heartRate
              heartRate = (int32_t)smoothedBPM;
              validHeartRate = 1;
              
              Serial.print("Beat ");
              Serial.print(beatDetectedCount + 1);
              Serial.print(" - BPM: ");
              Serial.print(currentBPM);
              Serial.print(" - Avg5: ");
              Serial.println(smoothedBPM);
            }
          }
        }
        
        // Tăng số beat đã phát hiện
        beatDetectedCount++;
      }
    }
    
    // Tính SpO2 đơn giản
    static float irDC = 0, redDC = 0;
    static float irAC = 0, redAC = 0;
    
    float alphaDC = 0.01;
    irDC = alphaDC * irValue + (1 - alphaDC) * irDC;
    redDC = alphaDC * redValue + (1 - alphaDC) * redDC;
    
    float irACRaw = irValue - irDC;
    float redACRaw = redValue - redDC;
    
    float alphaAC = 0.1;
    irAC = alphaAC * irACRaw + (1 - alphaAC) * irAC;
    redAC = alphaAC * redACRaw + (1 - alphaAC) * redAC;
    
    if (irDC > 0 && redDC > 0 && abs(irAC) > 10 && abs(redAC) > 10) {
      float R = (redAC / redDC) / (irAC / irDC);
      
      float calculatedSpO2 = 110 - 25 * R;
      
      if (calculatedSpO2 >= 70 && calculatedSpO2 <= 100) {
        static float smoothedSpO2 = calculatedSpO2;
        smoothedSpO2 = 0.9 * smoothedSpO2 + 0.1 * calculatedSpO2;
        
        spo2 = (int32_t)smoothedSpO2;
        validSPO2 = 1;
      }
    }
    
    irACValue = irAC;
    redACValue = redAC;
    irDCRatio = (irDC > 0) ? (irAC / irDC) * 100 : 0;
    redDCRatio = (redDC > 0) ? (redAC / redDC) * 100 : 0;
    
  } else {
    // Reset khi không có ngón tay
    fingerDetected = false;
    heartRate = 0;
    spo2 = 0;
    validHeartRate = 0;
    validSPO2 = 0;
    
    // Reset buffer BPM
    bpmSamplesCount = 0;
    bpmBufferIndex = 0;
    beatDetectedCount = 0;
    for (int i = 0; i < 5; i++) {
      lastBPMValues[i] = 0;
      bpmBuffer[i] = 0;
    }
    
    irACValue = 0;
    redACValue = 0;
    irDCRatio = 0;
    redDCRatio = 0;
  }
}

//----------------------------------------
// Sensor Task
void sensorTask(void *pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = 10; // 100Hz
  
  static float minAC = -500;
  static float maxAC = 500;
  static unsigned long lastScaleTime = 0;
  
  while (1) {
    xTaskDelayUntil(&xLastWakeTime, xFrequency);
    
    if (systemSleep) {
      vTaskDelay(pdMS_TO_TICKS(1000));
      continue;
    }
    
    if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {
      if (sensorActive) {
        uint32_t irValue = particleSensor.getIR();
        uint32_t redValue = particleSensor.getRed();
        Serial.println((particleSensor.getIR()*3.3)/262144);
        if (irValue > 10000) {
          float ppgSignal = getPPGSignal(irValue);
          acComponent = ppgSignal;

          
          if (millis() - lastScaleTime > 2000) {
            minAC = ppgSignal - 300;
            maxAC = ppgSignal + 300;
            lastScaleTime = millis();
          }
          
          if (ppgSignal < minAC) minAC = ppgSignal * 0.95;
          if (ppgSignal > maxAC) maxAC = ppgSignal * 1.05;
          
          float range = maxAC - minAC;
          if (range < 100) {
            minAC = ppgSignal - 50;
            maxAC = ppgSignal + 50;
          }
          
          int y = 0;
          if (range > 0) {
            y = map(ppgSignal, minAC, maxAC, 50, 0);
          } else {
            y = 25;
          }
          y = constrain(y, 0, 50);
          
          displayBuffer[graphX] = y;
          graphX = (graphX + 1) % 128;
          
          calculateHRandSPO2(irValue, redValue);
          
        } else {
          fingerDetected = false;
          heartRate = 0;
          spo2 = 0;
          validHeartRate = 0;
          validSPO2 = 0;
          displayBuffer[graphX] = 25;
          graphX = (graphX + 1) % 128;
          
          for (int i = 0; i < 200; i++) {
            irValues[i] = 0;
          }
          valueIndex = 0;
          dcComponent = 0;
        }
      }
      xSemaphoreGive(xMutex);
    }
  }
}

//----------------------------------------
// Display Task
void drawOLEDDisplay() {
  display.clearDisplay();
  
  for (int i = 1; i < 128; i++) {
    int x1 = i - 1;
    int x2 = i;
    int y1 = displayBuffer[x1];
    int y2 = displayBuffer[x2];
    
    y1 = constrain(y1, 0, 50);
    y2 = constrain(y2, 0, 50);
    
    display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
  }
  
  display.drawLine(0, 51, 127, 51, SSD1306_WHITE);
  
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  if (!sensorActive) {
    display.setCursor(100, 0);
    display.print("PAUSED");
  } else if (!fingerDetected) {
    display.setCursor(85, 0);
    display.print("NO FINGER");
  }
  
  // Hiển thị BPM (đã được trung bình 5 mẫu)
  display.setCursor(0, 54);
  display.print("HR:");
  if (validHeartRate && fingerDetected) {
    display.print(heartRate);
  } else {
    display.print("--");
  }
  display.print("bpm");
  
  display.setCursor(70, 54);
  display.print("O2:");
  if (validSPO2 && fingerDetected) {
    display.print(spo2);
  } else {
    display.print("--");
  }
  display.print("%");
  
  display.display();
}

//----------------------------------------
// Display Task
void displayTask(void *pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = 50; // 20Hz
  
  while (1) {
    xTaskDelayUntil(&xLastWakeTime, xFrequency);
    
    if (systemSleep) {
      vTaskDelay(pdMS_TO_TICKS(1000));
      continue;
    }
    
    if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {
      drawOLEDDisplay();
      xSemaphoreGive(xMutex);
    }
  }
}

//----------------------------------------
//----------------------------------------
//----------------------------------------
// Button Task - ĐÃ SỬA: Xử lý cả nhấn ngắn và nhấn dài trong task
void buttonTask(void *pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = 50; // 20Hz
  
  bool lastButtonState = HIGH;
  uint32_t buttonDownTime = 0;
  bool longPressHandled = false;
  
  // Biến để debug output
  static unsigned long lastPrint = 0;
  
  while (1) {
    xTaskDelayUntil(&xLastWakeTime, xFrequency);
    
    bool currentButtonState = digitalRead(BUTTON_PIN);
    
    // Phát hiện nút nhấn xuống
    if (currentButtonState == LOW && lastButtonState == HIGH) {
      buttonDownTime = millis();
      longPressHandled = false;
    }
    
    // Phát hiện nút đang được giữ
    if (currentButtonState == LOW && !longPressHandled) {
      uint32_t holdDuration = millis() - buttonDownTime;
      
      // Feedback LED khi giữ nút (2-3 giây)
      if (holdDuration > 500 && holdDuration < 1000) {
        // LED nhấp nháy nhanh khi sắp vào sleep
        static uint32_t lastBlink = 0;
        if (millis() - lastBlink > 200) { // 5Hz blink
          lastBlink = millis();
          static bool ledState = false;
          ledState = !ledState;
          digitalWrite(LED_PIN, ledState);
        }
      }
     
      if (holdDuration > 1000) {  
        
        // Vào deep sleep sau 0.1 giây
        vTaskDelay(pdMS_TO_TICKS(100));
        
        // Vào deep sleep
        enterDeepSleep();
        longPressHandled = true;
        
        // Task này sẽ dừng sau khi vào deep sleep
        vTaskDelete(NULL); // Xóa task hiện tại
      }
    }
    
    // Phát hiện nút thả ra
    if (currentButtonState == HIGH && lastButtonState == LOW) {
      uint32_t pressDuration = millis() - buttonDownTime;
      
      
      // Nhấn ngắn (50ms - 3 giây) - Toggle sensor
      if (pressDuration > 50 && pressDuration < 1000) {
        if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {
          sensorActive = !sensorActive;
          xSemaphoreGive(xMutex);
        }
      }
    }

    
    lastButtonState = currentButtonState;
  }
}
//----------------------------------------
// Web Task
void webTask(void *pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = 100; // 10Hz
  
  while (1) {
    xTaskDelayUntil(&xLastWakeTime, xFrequency);
    
    if (systemSleep) {
      vTaskDelay(pdMS_TO_TICKS(1000));
      continue;
    }
    
    updateWebData();
  }
}
// Update Web Data
void updateWebData() {
  if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {
    currentMillis = millis() - startTime;
    unsigned long seconds = currentMillis / 1000;
    unsigned long minutes = seconds / 60;
    unsigned long hours = minutes / 60;
    
    seconds %= 60;
    minutes %= 60;
    hours %= 24;
    
    snprintf(currentTime, sizeof(currentTime), "%02lu:%02lu:%02lu", hours, minutes, seconds);
    
    uint32_t irValue = particleSensor.getIR();
    float ppgSignal = getPPGSignal(irValue);
    
    float voltage = (ppgSignal / 5000.0) + 1.65;
    
    JSON_All_Data["voltage"] = String(voltage, 3);
    JSON_All_Data["timestamp"] = String(currentMillis);
    JSON_All_Data["formatted_time"] = currentTime;
    JSON_All_Data["heart_rate"] = (validHeartRate && fingerDetected) ? String(heartRate) : "0";
    JSON_All_Data["spo2"] = (validSPO2 && fingerDetected) ? String(spo2) : "0";
    JSON_All_Data["sensor_active"] = sensorActive ? "true" : "false";
    JSON_All_Data["finger_detected"] = fingerDetected ? "true" : "false";
    JSON_All_Data["system_status"] = systemSleep ? "SLEEPING" : "ACTIVE";
    JSON_All_Data["ir_value"] = String(irValue);
    JSON_All_Data["dc_component"] = String(dcComponent, 0);
    JSON_All_Data["ac_component"] = String(acComponent, 0);
    JSON_All_Data["ppg_signal"] = String(ppgSignal, 0);
    JSON_All_Data["ir_ac"] = String(irACValue, 0); 
    JSON_All_Data["avg_bpm"] = String(averageBPM, 1);
    
    String JSON_All_Data_Send = JSON.stringify(JSON_All_Data);
    events.send(JSON_All_Data_Send.c_str(), "allDataJSON", millis());
    
    xSemaphoreGive(xMutex);
  }
}

//----------------------------------------
//----------------------------------------
// Enter Deep Sleep - Sửa lại
void enterDeepSleep() {
  Serial.println("Entering deep sleep...");
  
  sensorActive = false;
  systemSleep = true;
  
  display.clearDisplay();
  display.display();
  display.ssd1306_command(SSD1306_DISPLAYOFF);
  
  digitalWrite(LED_PIN, LOW);
  
  // ĐỔI: Wake-up khi nút được NHẤN XUỐNG (LOW) nhưng đã đợi thả nút trước đó
  // Nên bây giờ nút đang ở HIGH, khi nhấn xuống (HIGH → LOW) sẽ wake-up
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_32, LOW);
  
  Serial.println("Device is now in deep sleep. Press button to wake up.");
  delay(100); // Đợi Serial ghi xong
  
  esp_deep_sleep_start();
}

//----------------------------------------
// Setup
void setup() {
  Serial.begin(115200);
  delay(1000);
  
  startTime = millis();
  
  xMutex = xSemaphoreCreateMutex();
  
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  display.println("Initializing...");
  display.display();
  
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 not found");
    display.clearDisplay();
    display.setCursor(0, 20);
    display.println("Sensor Error!");
    display.display();
    while (1);
  }
  
  byte ledBrightness = 0x1F;
  byte sampleAverage = 4;
  byte ledMode = 2;
  int sampleRate = 400;
  int pulseWidth = 411;
  int adcRange = 4096;
  
  particleSensor.setup(ledBrightness, sampleAverage, ledMode, sampleRate, pulseWidth, adcRange);
  particleSensor.enableDIETEMPRDY();
  
  for (int i = 0; i < 200; i++) {
    irValues[i] = 0;
  }
  
  for (int i = 0; i < 128; i++) {
    displayBuffer[i] = 25;
  }
  
  WiFi.begin(ssid, password);
  display.clearDisplay();
  display.setCursor(0, 20);
  display.println("Connecting WiFi");
  display.display();
  
  int timeout = 0;
  while (WiFi.status() != WL_CONNECTED && timeout < 20) {
    delay(500);
    Serial.print(".");
    timeout++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    
    display.clearDisplay();
    display.setCursor(0, 20);
    display.println("WiFi Connected");
    display.setCursor(0, 35);
    display.println(WiFi.localIP());
    display.display();
    delay(2000);
  } else {
    Serial.println("\nWiFi failed");
    display.clearDisplay();
    display.setCursor(0, 20);
    display.println("WiFi Failed");
    display.display();
    delay(2000);
  }
  
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", MAIN_page);
  });
  
  server.on("/control", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (request->hasParam("action")) {
      String action = request->getParam("action")->value();
      
      if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {
        if (action == "start") {
          sensorActive = true;
        } else if (action == "stop") {
          sensorActive = false;
        } else if (action == "sleep") {
          enterDeepSleep();
        }
        xSemaphoreGive(xMutex);
      }
    }
    request->send(200, "text/plain", "OK");
  });
  
  server.on("/data.csv", HTTP_GET, [](AsyncWebServerRequest *request) {
    String csv = "Timestamp(ms),Voltage(V),HeartRate(BPM),SpO2(%),IR_Value,DC_Component,AC_Component,BPM_Buffer_Count,Avg_BPM\n";
    
    if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {
      uint32_t irValue = particleSensor.getIR();
      float ppgSignal = getPPGSignal(irValue);
      float voltage = (ppgSignal / 5000.0) + 1.65;
      csv += String(currentMillis) + ",";
      csv += String(voltage, 3) + ",";
      csv += String((validHeartRate && fingerDetected) ? heartRate : 0) + ",";
      csv += String((validSPO2 && fingerDetected) ? spo2 : 0) + ",";
      csv += String(irValue) + ",";
      csv += String(dcComponent, 0) + ",";
      csv += String(acComponent, 0) + ",";
      csv += String(bpmSamplesCount) + ",";
      csv += String(averageBPM, 1);
      xSemaphoreGive(xMutex);
    }
    
    request->send(200, "text/csv", csv);
  });
  
  server.addHandler(&events);
  server.begin();
  
  // Tạo các tasks
  xTaskCreatePinnedToCore(
    sensorTask,
    "SensorTask",
    4096,
    NULL,
    2,
    &SensorTaskHandle,
    0
  );
  
  xTaskCreatePinnedToCore(
    displayTask,
    "DisplayTask",
    4096,
    NULL,
    1,
    &DisplayTaskHandle,
    1
  );
  
  xTaskCreatePinnedToCore(
    webTask,
    "WebTask",
    8192,
    NULL,
    1,
    &WebTaskHandle,
    1
  );
  
  // Tạo button task - QUAN TRỌNG
  xTaskCreatePinnedToCore(
    buttonTask,
    "ButtonTask",
    2048,
    NULL,
    1,
    &ButtonTaskHandle,
    1
  );
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(10, 15);
  display.println("MAX30102 Monitor");
  display.setCursor(15, 30);
  display.println("Place finger on");
  display.setCursor(30, 40);
  display.println("sensor");
  display.setCursor(5, 50);
  display.println("Press button to start");
  display.display();
  
  Serial.println("\n=== MAX30102 PPG Monitor ===");
  Serial.println("Button Control:");
  Serial.println("  - Short press (< 3s): Toggle sensor");
  Serial.println("  - Long press (>= 3s): Deep sleep");
  Serial.println("BPM AVERAGING: 5 samples starting from 2nd beat");
  Serial.println("Display: Average of last 5 BPM values");
  Serial.println("============================\n");
}

//----------------------------------------
// Main loop
void loop() {
}