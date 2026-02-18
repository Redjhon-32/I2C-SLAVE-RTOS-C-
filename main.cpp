  #include <Arduino.h>
  #include <FreeRTOS.h>
  #include <task.h>
  #include <Wire.h>

  int led = LED_BUILTIN;
  int I2C_SLAVE_ADDR = 0x42;

  volatile uint16_t ValorSensor = 0;   

  void blink(void *pvParameters);
  void i2cRequest();
  void readSensorValue(void *pvParameters);

  void setup() {
    pinMode(led, OUTPUT);
    Serial.begin(9600);
    Serial.println("I2C Slave iniciado");

    Wire.begin(I2C_SLAVE_ADDR);
    Wire.onRequest(i2cRequest);   // Solo respondemos a lecturas del maestro

    xTaskCreate(blink, "Blink", 1024, NULL, 1, NULL);
    xTaskCreate(readSensorValue, "ReadSensor", 1024, NULL, 1, NULL);

    vTaskStartScheduler();
  }

  void loop() {}

  void blink(void *pvParameters) {
    while (1) {
      digitalWrite(led, HIGH);
      vTaskDelay(1000 / portTICK_PERIOD_MS);
      digitalWrite(led, LOW);
      vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
  }

  void i2cRequest() {
    uint16_t v = ValorSensor;               
    uint8_t data[2] = { (uint8_t)(v & 0xFF), (uint8_t)(v >> 8) };
    Wire.write(data, 2);
  }

  void readSensorValue(void *pvParameters) {
    while (1) {
      ValorSensor = analogRead(A1);
      Serial.printf("Valor del sensor: %u\n", (unsigned)ValorSensor);
      vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
  }