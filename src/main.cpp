#include <Arduino.h>

#define UART_RX_PIN 16 // GPIO16 (RX2 pin)
#define UART_TX_PIN 17 // GPIO17 (TX2 pin)
#define UART_BAUDRATE 115200

void setup()
{
  // Serial connects to the computer
  Serial.begin(UART_BAUDRATE);
  // Serial2 is the hardware UART port that connects to external circuitry
  Serial2.begin(UART_BAUDRATE, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);

  Serial.println("Esp32 USB-To-UART started.");
}

void loop()
{
  // Copy byte incoming via PC serial
  while (Serial.available() > 0)
  {
    Serial2.write(Serial.read());
  }

  // Copy bytes incoming via UART serial
  while (Serial2.available() > 0)
  {
    Serial.write(Serial2.read());
  }
}
