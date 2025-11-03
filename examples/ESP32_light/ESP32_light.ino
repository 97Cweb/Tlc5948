#include "Tlc5948.h"

// If you want to declare pins here instead of build flags:
#undef  TLC5948_LAT_PIN
#undef  TLC5948_GSCLK_PIN
#undef  TLC5948_SCLK_PIN
#undef  TLC5948_MOSI_PIN
#define TLC5948_LAT_PIN   5
#define TLC5948_GSCLK_PIN 22
#define TLC5948_SCLK_PIN  20
#define TLC5948_MOSI_PIN  21

Tlc5948 tlc;

void setup() {
  Serial.begin(115200);
  delay(50);

  tlc.begin(/*usingSPI*/ true, /*numberTlcs*/ 1);

  tlc.setDcData(Channels::all, 0x7f);
  tlc.setBcData(0x7f);

  Fctrls f = tlc.getFctrlBits();
  f &= ~(Fctrls::dsprpt_mask);  f |= Fctrls::dsprpt_mode_1;
  f &= ~(Fctrls::tmgrst_mask);  f |= Fctrls::tmgrst_mode_1;
  f &= ~(Fctrls::espwm_mask);   f |= Fctrls::espwm_mode_1;
  f &= ~(Fctrls::blank_mask);   f |= Fctrls::blank_mode_0;
  tlc.setFctrlBits(f);

  tlc.writeControlBufferSPI();
  tlc.startBuiltinGsclk();

  static uint16_t gs[16];
  for (int i=0;i<16;i++) gs[i]=0;
  gs[0]=65535;
  tlc.writeGsBufferSPI16(gs, 16);
}

void loop() {
  static uint16_t gs[16];
  static int ch = 0;
  for (int i=0;i<16;i++) gs[i]=0;
  gs[ch] = 65535;
  tlc.writeGsBufferSPI16(gs, 16);
  ch = (ch+1) & 15;
  delay(40);
}
