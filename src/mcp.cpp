#include <Wire.h>
#include<connections.h>
#define MCP_ADDR 0x20

// Register addresses (IOCON.BANK = 0, the default)
#define GPIOA  0x12
#define GPIOB  0x13
#define IODIRA 0x00   // direction, port A   (1 = input, 0 = output)
#define IODIRB 0x01   // direction, port B
#define GPPUA  0x0C   // pull-ups, port A    (1 = pull-up on, inputs only)
#define GPPUB  0x0D   // pull-ups, port B

// Copies of the registers, so changing one pin doesn't disturb the others.
// Start at the chip's power-on state: all inputs, no pull-ups.
static uint8_t iodir[2] = {0xFF, 0xFF};
static uint8_t gppu[2]  = {0x00, 0x00};

void mcpPinMode(uint8_t pin, uint8_t mode) {
  uint8_t port = pin / 8;            // 0 = port A, 1 = port B
  uint8_t mask = 1 << (pin % 8);     // the one bit for this pin

  if (mode == OUTPUT) iodir[port] &= ~mask;   // clear bit -> output
  else                iodir[port] |=  mask;   // set bit   -> input

  if (mode == INPUT_PULLUP) gppu[port] |=  mask;   // pull-up on
  else                      gppu[port] &= ~mask;   // pull-up off

  mcpWrite(port == 0 ? IODIRA : IODIRB, iodir[port]);
  mcpWrite(port == 0 ? GPPUA  : GPPUB,  gppu[port]);
}

// Usage: setup_mcp() becomes one line per pin.
void mcpWrite(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MCP_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

uint8_t mcpRead(uint8_t reg) {
  Wire.beginTransmission(MCP_ADDR);
  Wire.write(reg);
  Wire.endTransmission();
  Wire.requestFrom((uint8_t)MCP_ADDR, (uint8_t)1);
  return Wire.read();
}

void setup_mcp() {

mcpPinMode(3, INPUT_PULLUP);  

}

bool mcpDigitalRead(uint8_t pin) {
  uint8_t reg = (pin < 8) ? GPIOA : GPIOB;
  uint8_t bit = pin % 8;
  return (mcpRead(reg) >> bit) & 0x01;
}
void mcpBegin() {
  Wire.begin();
  Wire.setClock(400000);

  // Safe default: everything input until you set modes
  Wire.beginTransmission(MCP_ADDR);
  Wire.write(IODIRA);
  Wire.write(0xFF);   // IODIRA
  Wire.write(0xFF);   // IODIRB (address auto-increments in the default mode)
  Wire.endTransmission();
}
