#include <Wire.h>
#include "I2C_GPIO.h"

// MPU6050 address while AD0 = GND.
static const uint8_t MPU_ADDR        = 0x68;

// ----------------------------------------------------------------------------
// Global Variable
// ----------------------------------------------------------------------------
bool systemEnabled = false;
bool scanExecuted  = false;


void address_scanner();
// ----------------------------------------------------------------------------
// Arduino Initialization
// ----------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  while (!Serial);

  Serial.println("Part 1 ready. Send 'start' or 'stop'.");
}

// ----------------------------------------------------------------------------
// Arduino main loop
// ----------------------------------------------------------------------------
void loop() {
  // -- Processing Serial Port Command --
  // Enter "start" to wake up the MPU6050 and test once.
  // Enter "stop" to stop.
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd.equalsIgnoreCase("start")) {
      systemEnabled = true;
      scanExecuted = false;

      Serial.println("System -> START");

      delay(100);
    }
    else if (cmd.equalsIgnoreCase("stop")) {
      systemEnabled = false;
      scanExecuted = false;

      Serial.println("System -> STOP");
    }
  }

  // Do nothing if system disabled
  if (!systemEnabled) return;

  // Run address scanner once after start
  if (!scanExecuted) {
    address_scanner();
    scanExecuted = true;
  }
}

// Scan all 7-bit I2C addresses from 0x00 to 0x7F and report which addresses ACK.
// Requirements:
// 1) Must use your GPIO-based I2C functions (NO Wire.h).
// 2) For each address, send a minimal probe transaction:
//    - START
//    - SLA+W (address + write bit)
//    - check ACK
//    - STOP
// 3) Print results via UART in BOTH decimal and hex.
// 4) If only one slave device is connected, exactly one address should ACK.
//
// Output format requirement (example):
//   "Addr: 104 (0x68) ACK"
//   "Scan done. Found: 1 device(s)"
void address_scanner()
{
  // Your implemteation
  int device_count = 0;
  
  for (uint8_t addr = 0; addr < 128; addr++) {
    I2C_start();

    uint8_t slave_recall = (addr << 1) | 0x00; 
    
    bool ack = I2C_write_byte(slave_recall);  // if there's a response
    
    I2C_stop();

    if (ack) {
      Serial.print("Addr: ");
      Serial.print(addr);
      Serial.print(" (0x");
      Serial.print(addr, HEX);
      Serial.println(") ACK");
      
      device_count++;
    }
  }

  Serial.print("Scan done. Found: ");
  Serial.print(device_count);
  Serial.println(" device(s)");
  
}

