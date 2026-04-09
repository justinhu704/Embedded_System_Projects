#include "I2C_GPIO.h"

// ----------------------------------------------------------------------------
// GPIO Tool APIs for Software I2C
// ----------------------------------------------------------------------------

void SDA_Low()
{
  // TODO: Configure SDA as output and drive it LOW.
  pinMode(I2C_SDA, OUTPUT);
  digitalWrite(I2C_SDA, LOW);
}

// Release SDA (High-Z). SDA will be pulled HIGH by pull-up resistor.
void SDA_Release()
{
  // TODO: Configure SDA as input (high-impedance).
  pinMode(I2C_SDA, INPUT);
}

// Drive SCL LOW
void SCL_Low()
{
  // TODO: Configure SCL as output and drive it LOW.
  pinMode(I2C_SCL, OUTPUT);
  digitalWrite(I2C_SCL, LOW);
}

// Release SCL (High-Z). SCL will be pulled HIGH by pull-up resistor.
void SCL_Release()
{
  // TODO: Configure SCL as input (high-impedance).
  pinMode(I2C_SCL, INPUT);
}

// Read SDA logic level
bool SDA_Read()
{
  // TODO: Return true if SDA is HIGH, false if SDA is LOW.
  // NOTE: ACK = LOW (0), NACK = HIGH (1)
  return digitalRead(I2C_SDA);
}

// Read SCL logic level (optional, but useful for debug / clock stretching)
bool SCL_Read()
{
  // TODO: Return true if SCL is HIGH, false if SCL is LOW.
  return digitalRead(I2C_SCL);
}

// Timing delay
void delay_t()
{
  delayMicroseconds(10);
}



// ----------------------------------------------------------------------------
// Software I2C Primitive Operations

// ----------------------------------------------------------------------------

// Generate I2C START condition
void I2C_start()
{
  // TODO:
  // START condition: SDA goes LOW while SCL is HIGH, then pull SCL LOW to enter data phase.
  SDA_Release();
  SCL_Release();
  delay_t();

  SDA_Low();
  delay_t();

  SCL_Low();
  delay_t();
}

// Generate I2C REPEATED START condition
void I2C_repeated_start()
{
  // TODO:
  // Repeated START is the same electrical condition as START,
  // but the timing of use is different.
  SDA_Release();
  delay_t();

  SCL_Release();
  delay_t();

  SDA_Low();
  delay_t();

  SCL_Low();
  delay_t();
}

// Generate I2C STOP condition
void I2C_stop()
{
  // TODO:
  // STOP condition: SDA goes HIGH while SCL is HIGH.
  SDA_Low();
  delay_t();

  SCL_Release(); 
  delay_t();
  SDA_Release(); 
  delay_t();
}

// Read a single bit from SDA during SCL high phase
bool I2C_read_bit()
{
  // TODO:
  // 1) Release SDA (slave drives SDA)
  SDA_Release();
  delay_t();
  // 2) Raise SCL (release SCL)
  SCL_Release();
  delay_t();
  // 3) Sample SDA while SCL is HIGH
  bool bit = SDA_Read();
  // 4) Pull SCL LOW
  SCL_Low();
  delay_t();
  // 5) Return sampled bit
  return bit;
}

// Write one byte (MSB-first) and read ACK/NACK from slave
// Return true if ACK received (ACK=0), false if NACK (ACK=1)
bool I2C_write_byte(uint8_t data)
{
  // TODO:
  // 1) Send 8 data bits (MSB-first) on SDA, toggling SCL for each bit
  for(int i = 0; i < 8; i++){
    if(data & 0x80){
      SDA_Release();  // send 1
    }
    else {
      SDA_Low();  // send 0
    }
    delay_t();
    SCL_Release();
    delay_t();
    SCL_Low();
    delay_t();
    // Shift next bit into MSB position
    data <<= 1;
  }
  // 2) Release SDA for ACK phase
  SDA_Release(); 
  delay_t();
  // 3) Read ACK bit from slave on 9th clock
  SCL_Release(); 
  delay_t();
  bool ack = !SDA_Read(); 

  SCL_Low(); 
  delay_t();
  // 4) Return true if ACK (LOW), false if NACK (HIGH)
  return ack;
}

// Read one byte (MSB-first) and then drive ACK/NACK on 9th clock
// ack=true  -> master sends ACK (LOW) to request more bytes
// ack=false -> master sends NACK (HIGH) to end reading
uint8_t I2C_read_byte(bool ack)
{
  // TODO:
  // 1) For 8 bits: read bit-by-bit while toggling SCL
  uint8_t data = 0;
  for (int i = 0; i < 8; i++) {
    data <<= 1; 
    if (I2C_read_bit()) {
      data |= 0x01; 
    }
  }
  // 2) On 9th clock: master drives ACK (LOW) or releases SDA for NACK
  if (ack) {
    SDA_Low();    // ready for next bit
  } else {
    SDA_Release();  // ready to end
  }
  delay_t();

  SCL_Release();
  delay_t();
  SCL_Low();     
  delay_t();
  // 3) Return the byte
  SDA_Release(); 
  return data;
}
