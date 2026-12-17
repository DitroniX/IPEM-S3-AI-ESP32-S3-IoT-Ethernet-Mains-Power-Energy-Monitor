/*
  Dave Williams, DitroniX 2019-2026 (ditronix.net)
  Full header information in README

  This test code is OPEN SOURCE and formatted for easier viewing.  Although is is not intended for real world use, it may be freely used, or modified as needed.
  It is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.

  Further information, details and examples can be found on our website ditronix.net, github.com/DitroniX and hackster.io/DitroniX
*/

// Libraries
#include <ATM90E36A.h>
#include "BoardConfig.h"

ATM90E36A::ATM90E36A(void)
{
  // Begin
}

ATM90E36A::~ATM90E36A()
{
  // End
}

// **************** ATM90E - Communication Establishment ****************
/*
  - Defines Register Mask
  - Treats the Register and SPI Comms
  - Outputs the required value in the register
*/
unsigned short ATM90E36A::CommEnergyIC(unsigned char RW, unsigned short address, unsigned short val)
{
  unsigned char *data = (unsigned char *)&val;
  unsigned char *adata = (unsigned char *)&address;
  unsigned short output;
  unsigned short address1;

  // **************** SPI Settings ESP32 ****************
  SPISettings settings(200000, MSBFIRST, SPI_MODE3);

  // Switch MSB and LSB of value
  output = (val >> 8) | (val << 8);
  val = output;

  // Set R/W flag
  address |= RW << 15;

  // Swap byte address
  address1 = (address >> 8) | (address << 8);
  address = address1;

  // Transmit & Receive Data
  SPI.beginTransaction(settings);

  // Chip enable and wait for SPI activation
  digitalWrite(AtmChipSelect, LOW);
  delayMicroseconds(10);

  // Write address byte by byte
  for (byte i = 0; i < 2; i++)
  {
    SPI.transfer(*adata);
    adata++;
  }

  /* Must wait 4 us for data to become valid */
  delayMicroseconds(4);

  // READ Data
  // Do for each byte in transfer
  if (RW)
  {
    for (byte i = 0; i < 2; i++)
    {
      *data = SPI.transfer(0x00);
      data++;
    }
  }
  else
  {
    for (byte i = 0; i < 2; i++)
    {
      SPI.transfer(*data);
      data++;
    }
  }

  // Chip enable and wait for transaction to end
  digitalWrite(AtmChipSelect, HIGH);
  delayMicroseconds(10);

  SPI.endTransaction();

  output = (val >> 8) | (val << 8); // reverse MSB and LSB
  return output;
} // ATM90E36A::CommEnergyIC

// **************** REGISTER FUNCTIONS ****************

int ATM90E36A::Read16Register(signed short regh_addr)
{
  int val, val_h, val_l;
  val_h = CommEnergyIC(READ, regh_addr, 0xFFFF);
  val = CommEnergyIC(READ, regh_addr, 0xFFFF);

  return (val);
} // ATM90E36A::Read16Register

int ATM90E36A::Read32Register(signed short regh_addr, signed short regl_addr)
{
  int val, val_h, val_l;
  val_h = CommEnergyIC(READ, regh_addr, 0xFFFF);
  val_l = CommEnergyIC(READ, regl_addr, 0xFFFF);
  val = CommEnergyIC(READ, regh_addr, 0xFFFF);

  val = val_h << 16;
  val |= val_l; // concatenate the 2 registers to make 1 32 bit number

  return (val);
} // ATM90E36A::Read32Register

double ATM90E36A::CalculateVIOffset(unsigned short regh_addr, unsigned short regl_addr /*, unsigned short offset_reg*/)
{
  // for getting the lower registers of Voltage and Current and calculating the offset
  // should only be run when CT sensors are connected to the meter,
  // but not connected around wires
  uint32_t val, val_h, val_l;
  uint16_t offset;
  val_h = CommEnergyIC(READ, regh_addr, 0xFFFF);
  val_l = CommEnergyIC(READ, regl_addr, 0xFFFF);
  val = CommEnergyIC(READ, regh_addr, 0xFFFF);

  val = val_h << 16; // move high register up 16 bits
  val |= val_l;      // concatenate the 2 registers to make 1 32 bit number
  val = val >> 7;    // right shift 7 bits - lowest 7 get ignored - V & I registers need this
  val = (~val) + 1;  // 2s compliment

  offset = val; // keep lower 16 bits
  // CommEnergyIC(WRITE, offset_reg, (signed short)val);
  return uint16_t(offset);
} // ATM90E36A::CalculateVIOffset

double ATM90E36A::CalculatePowerOffset(unsigned short regh_addr, unsigned short regl_addr /*, unsigned short offset_reg*/)
{
  // for getting the lower registers of energy and calculating the offset
  // should only be run when CT sensors are connected to the meter,
  // but not connected around wires
  uint32_t val, val_h, val_l;
  uint16_t offset;
  val_h = CommEnergyIC(READ, regh_addr, 0xFFFF);
  val_l = CommEnergyIC(READ, regl_addr, 0xFFFF);
  val = CommEnergyIC(READ, regh_addr, 0xFFFF);

  val = val_h << 16; // move high register up 16 bits
  val |= val_l;      // concatenate the 2 registers to make 1 32 bit number
  val = (~val) + 1;  // 2s compliment

  offset = val; // keep lower 16 bits
  // CommEnergyIC(WRITE, offset_reg, (signed short)val);
  return uint16_t(offset);
} // ATM90E36A::CalculatePowerOffset

double ATM90E36A::CalibrateVI(unsigned short reg, unsigned short actualVal)
{
  // input the Voltage or Current register, and the actual value that it should be
  // actualVal can be from a calibration meter or known value from a power supply
  uint16_t gain, val, m, gainReg;
  // sample the reading
  val = CommEnergyIC(READ, reg, 0xFFFF);
  val += CommEnergyIC(READ, reg, 0xFFFF);
  val += CommEnergyIC(READ, reg, 0xFFFF);
  val += CommEnergyIC(READ, reg, 0xFFFF);

  // get value currently in gain register
  switch (reg)
  {
  case URMSCT1:
  {
    gainReg = UGainCT1;
  }
  case URMSCT2:
  {
    gainReg = UGainCT2;
  }
  case URMSCT3:
  {
    gainReg = UGainCT3;
  }
  case IRMSCT1:
  {
    gainReg = IGainCT1;
  }
  case IRMSCT2:
  {
    gainReg = IGainCT2;
  }
  case IRMSCT3:
  {
    gainReg = IGainCT3;
  }
  }

  gain = CommEnergyIC(READ, gainReg, 0xFFFF);
  m = actualVal;
  m = ((m * gain) / val);
  gain = m;

  // write new value to gain register
  CommEnergyIC(WRITE, gainReg, gain);

  return (gain);
} // ATM90E36A::CalibrateVI

bool ATM90E36A::meterConfigurationMatches()
{
  constexpr unsigned short CalibrationMode = 0x5678;
  // Ignore reserved bits when comparing the mode word.
  constexpr unsigned short MMode0WritableBits = 0x3FDF;
  const unsigned short mode = CommEnergyIC(READ, MMode0, 0xFFFF);
  return (mode & MMode0WritableBits) == (_lineFreq & MMode0WritableBits)
      && CommEnergyIC(READ, ConfigStart, 0xFFFF) == CalibrationMode
      && CommEnergyIC(READ, CalStart, 0xFFFF) == CalibrationMode
      && CommEnergyIC(READ, HaRMStart, 0xFFFF) == CalibrationMode
      && CommEnergyIC(READ, AdjStart, 0xFFFF) == CalibrationMode;
}

// **************** PARAMETER FUNCTIONS ****************
// Returns Main Electrical Parameters, such as: Voltage, Current, Power, Energy, and Frequency, and Temperature

// **************** VOLTAGE
double ATM90E36A::GetLineVoltage1()
{
  unsigned short voltage = CommEnergyIC(READ, URMSCT1, 0xFFFF);
  return (double)voltage / 100;
}
double ATM90E36A::GetLineVoltage2()
{
  unsigned short voltage = CommEnergyIC(READ, URMSCT2, 0xFFFF);
  return (double)voltage / 100;
}
double ATM90E36A::GetLineVoltage3()
{
  unsigned short voltage = CommEnergyIC(READ, URMSCT3, 0xFFFF);
  return (double)voltage / 100;
}

// **************** CURRENT
double ATM90E36A::GetLineCurrentCT1()
{
  unsigned short current = CommEnergyIC(READ, IRMSCT1, 0xFFFF);
  return (double)current / 1000;
}
double ATM90E36A::GetLineCurrentCT2()
{
  unsigned short current = CommEnergyIC(READ, IRMSCT2, 0xFFFF);
  return (double)current / 1000;
}
double ATM90E36A::GetLineCurrentCT3()
{
  unsigned short current = CommEnergyIC(READ, IRMSCT3, 0xFFFF);
  return (double)current / 1000;
}

double ATM90E36A::GetLineCurrentCTN()
{
  unsigned short current = CommEnergyIC(READ, IRMSN, 0xFFFF);
  return (double)current / 1000;
}

// **************** ACTIVE POWER

double ATM90E36A::GetActivePowerCT1()
{
  signed short apower = (signed short)CommEnergyIC(READ, PmeanCT1, 0xFFFF);
  return (double)apower / 1000;
}
double ATM90E36A::GetActivePowerCT2()
{
  signed short apower = (signed short)CommEnergyIC(READ, PmeanCT2, 0xFFFF);
  return (double)apower / 1000;
}
double ATM90E36A::GetActivePowerCT3()
{
  signed short apower = (signed short)CommEnergyIC(READ, PmeanCT3, 0xFFFF);
  return (double)apower / 1000;
}
double ATM90E36A::GetTotalActivePower()
{
  signed short apower = (signed short)CommEnergyIC(READ, PmeanT, 0xFFFF);
  return (double)apower / 250;
}

// **************** REACTIVE POWER ****************

double ATM90E36A::GetReactivePowerCT1()
{
  signed short apower = (signed short)CommEnergyIC(READ, QmeanCT1, 0xFFFF);
  return (double)apower / 1000;
}
double ATM90E36A::GetReactivePowerCT2()
{
  signed short apower = (signed short)CommEnergyIC(READ, QmeanCT2, 0xFFFF);
  return (double)apower / 1000;
}
double ATM90E36A::GetReactivePowerCT3()
{
  signed short apower = (signed short)CommEnergyIC(READ, QmeanCT3, 0xFFFF);
  return (double)apower / 1000;
}
double ATM90E36A::GetTotalReactivePower()
{
  signed short apower = (signed short)CommEnergyIC(READ, QmeanT, 0xFFFF);
  return (double)apower / 250;
}

// **************** APPARENT POWER ****************

double ATM90E36A::GetApparentPowerCT1()
{
  signed short apower = (signed short)CommEnergyIC(READ, SmeanCT1, 0xFFFF);
  return (double)apower / 1000;
}
double ATM90E36A::GetApparentPowerCT2()
{
  signed short apower = (signed short)CommEnergyIC(READ, SmeanCT2, 0xFFFF);
  return (double)apower / 1000;
}
double ATM90E36A::GetApparentPowerCT3()
{
  signed short apower = (signed short)CommEnergyIC(READ, SmeanCT3, 0xFFFF);
  return (double)apower / 1000;
}
double ATM90E36A::GetTotalApparentPower()
{
  signed short apower = (signed short)CommEnergyIC(READ, SmeanT, 0xFFFF);
  return (double)apower / 250;
}

// **************** FREQUENCY ****************
double ATM90E36A::GetFrequency()
{
  unsigned short freq = CommEnergyIC(READ, Freq, 0xFFFF);
  return (double)freq / 100;
}

// **************** POWER FACTOR ****************
double ATM90E36A::GetPowerFactorCT1()
{
  signed short pf = (signed short)CommEnergyIC(READ, PFmeanCT1, 0xFFFF);
  return (double)pf / 1000;
}
double ATM90E36A::GetPowerFactorCT2()
{
  signed short pf = (signed short)CommEnergyIC(READ, PFmeanCT2, 0xFFFF);
  return (double)pf / 1000;
}
double ATM90E36A::GetPowerFactorCT3()
{
  signed short pf = (signed short)CommEnergyIC(READ, PFmeanCT3, 0xFFFF);
  return (double)pf / 1000;
}
double ATM90E36A::GetTotalPowerFactor()
{
  signed short pf = (signed short)CommEnergyIC(READ, PFmeanT, 0xFFFF);
  return (double)pf / 1000;
}

// **************** Voltage Harmonics ****************
double ATM90E36A::GetVHarmCT1()
{
  unsigned short value = CommEnergyIC(READ, THDNUCT1, 0xFFFF);
  return (double)value;
}
double ATM90E36A::GetVHarmCT2()
{
  unsigned short value = CommEnergyIC(READ, THDNUCT2, 0xFFFF);
  return (double)value;
}
double ATM90E36A::GetVHarmCT3()
{
  unsigned short value = CommEnergyIC(READ, THDNUCT3, 0xFFFF);
  return (double)value;
}

// **************** Current Harmonics ****************
double ATM90E36A::GetCHarmCT1()
{
  unsigned short value = CommEnergyIC(READ, THDNICT1, 0xFFFF);
  return (double)value;
}
double ATM90E36A::GetCHarmCT2()
{
  unsigned short value = CommEnergyIC(READ, THDNICT2, 0xFFFF);
  return (double)value;
}
double ATM90E36A::GetCHarmCT3()
{
  unsigned short value = CommEnergyIC(READ, THDNICT3, 0xFFFF);
  return (double)value;
}

// **************** MEAN PHASE ANGLE ****************
double ATM90E36A::GetPhaseCT1()
{
  unsigned short angleA = (unsigned short)CommEnergyIC(READ, PAngleCT1, 0xFFFF);
  return (double)angleA / 10;
}
double ATM90E36A::GetPhaseCT2()
{
  unsigned short angleB = (unsigned short)CommEnergyIC(READ, PAngleCT2, 0xFFFF);
  return (double)angleB / 10;
}
double ATM90E36A::GetPhaseCT3()
{
  unsigned short angleC = (unsigned short)CommEnergyIC(READ, PAngleCT3, 0xFFFF);
  return (double)angleC / 10;
}

// **************** TEMPERATURE ****************
double ATM90E36A::GetTemperature()
{
  short int atemp = (short int)CommEnergyIC(READ, Temp, 0xFFFF);
  return (double)atemp;
}

// **************** GET REGISTER VALUE ****************
double ATM90E36A::GetValueRegister(unsigned short registerRead)
{
  return (double)CommEnergyIC(READ, registerRead, 0xFFFF); // returns value register
}

// REGULAR ENERGY MEASUREMENT

// **************** FORWARD ACTIVE ENERGY ****************
// these registers accumulate energy and are cleared after being read
double ATM90E36A::GetImportEnergy()
{
  unsigned short ienergyT = CommEnergyIC(READ, APenergyT, 0xFFFF);
  // unsigned short ienergyCT1 = CommEnergyIC(READ, APenergyCT1, 0xFFFF);
  // unsigned short ienergyCT2 = CommEnergyIC(READ, APenergyCT2, 0xFFFF);
  // unsigned short ienergyCT3 = CommEnergyIC(READ, APenergyCT3, 0xFFFF);

  // unsigned short renergyT = CommEnergyIC(READ, RPenergyT, 0xFFFF);
  // unsigned short renergyCT1 = CommEnergyIC(READ, RPenergyCT1, 0xFFFF);
  // unsigned short renergyCT2 = CommEnergyIC(READ, RPenergyCT2, 0xFFFF);
  // unsigned short renergyCT3 = CommEnergyIC(READ, RPenergyCT3, 0xFFFF);

  // unsigned short senergyT = CommEnergyIC(READ, SAenergyT, 0xFFFF);
  // unsigned short senergyCT1 = CommEnergyIC(READ, SenergyCT1, 0xFFFF);
  // unsigned short senergyCT2 = CommEnergyIC(READ, SenergyCT2, 0xFFFF);
  // unsigned short senergyCT3 = CommEnergyIC(READ, SenergyCT3, 0xFFFF);

  return (double)(((double)ienergyT / 32) * 3600); // returns kWh
}

// **************** FORWARD REACTIVE ENERGY ****************

// **************** REVERSE ACTIVE ENERGY ****************
double ATM90E36A::GetExportEnergy()
{
  unsigned short eenergyT = CommEnergyIC(READ, ANenergyT, 0xFFFF);
  // unsigned short eenergyCT1 = CommEnergyIC(READ, ANenergyCT1, 0xFFFF);
  // unsigned short eenergyCT2 = CommEnergyIC(READ, ANenergyCT2, 0xFFFF);
  // unsigned short eenergyCT3 = CommEnergyIC(READ, ANenergyCT3, 0xFFFF);

  // unsigned short reenergyT = CommEnergyIC(READ, RNenergyT, 0xFFFF);
  // unsigned short reenergyCT1 = CommEnergyIC(READ, RNenergyCT1, 0xFFFF);
  // unsigned short reenergyCT2 = CommEnergyIC(READ, RNenergyCT2, 0xFFFF);
  // unsigned short reenergyCT3 = CommEnergyIC(READ, RNenergyCT3, 0xFFFF);

  return (double)(((double)eenergyT / 32) * 3600); // returns kWh
}

// **************** REVERSE REACTIVE ENERGY ****************

// **************** System Status Registers ****************

unsigned short ATM90E36A::GetSysStatus0()
{
  return CommEnergyIC(READ, SysStatus0, 0xFFFF);
}
unsigned short ATM90E36A::GetSysStatus1()
{
  return CommEnergyIC(READ, SysStatus1, 0xFFFF);
}
unsigned short ATM90E36A::GetMeterStatus0()
{
  return CommEnergyIC(READ, EnStatus0, 0xFFFF);
}
unsigned short ATM90E36A::GetMeterStatus1()
{
  return CommEnergyIC(READ, EnStatus1, 0xFFFF);
}

// **************** Configuration ****************

void ATM90E36A::begin(unsigned short lineFreq, unsigned short pgagain, unsigned short uGainCT1, unsigned short uGainCT2, unsigned short uGainCT3, unsigned short iGainCT1, unsigned short iGainCT2, unsigned short iGainCT3, unsigned short igainN)
{
  _lineFreq = lineFreq; // frequency of power
  _pgagain = pgagain;   // PGA Gain for current channels#

#if ATM_SINGLE_PHASE == true
  _uGainCT1 = uGainCT1; // Voltage RMS Gain
  _uGainCT2 = uGainCT1; // Duplicate uGainCT1 Values to _uGainCT2 and _uGainCT3.
  _uGainCT3 = uGainCT1; // Duplicate uGainCT1 Values to _uGainCT2 and _uGainCT3.
#else
  _uGainCT1 = uGainCT1; // Voltage 1 RMS Gain
  _uGainCT2 = uGainCT2; // Voltage 2 RMS Gain
  _uGainCT3 = uGainCT3; // Voltage 3 RMS Gain
#endif

  _iGainCT1 = iGainCT1; // CT1 or CT1 for single split phase meter
  _iGainCT2 = iGainCT2; // CT2 - NOT used for single split phase meter
  _iGainCT3 = iGainCT3; // CT3 or CT2 for single split phase meter

  _iGainN = igainN; // CTN (Only used on the ATM90E36)

  pinMode(AtmChipSelect, OUTPUT);

  /* Enable SPI */
  SPI.begin(AtmSpiClock, AtmSpiMiso, AtmSpiMosi); // (SCK, AtmSpiMiso, AtmSpiMosi, SS)

  // **************** Initialize registers ****************
  CommEnergyIC(WRITE, SoftReset, 0x789A); // 70 Perform soft reset

  // SagTh = Vth * 100 * sqrt(2) / (2 * Ugain / 32768)
  CommEnergyIC(WRITE, FuncEn0, 0x0000); // Voltage sag
  CommEnergyIC(WRITE, FuncEn1, 0x0000); // Voltage sag
  CommEnergyIC(WRITE, SagTh, 0x0001);   // Voltage sag threshold

// **************** Set metering config values (CONFIG) ****************

  CommEnergyIC(WRITE, ConfigStart, 0x5678); // Metering calibration startup (factory 0x6886)
  CommEnergyIC(WRITE, PLconstH, 0x0861);    // PL Constant MSB (default)
  CommEnergyIC(WRITE, PLconstL, 0xC468);    // PL Constant LSB (default)
  CommEnergyIC(WRITE, MMode0, _lineFreq);   // 0x1087.  Mode Config (60 Hz, 3P4W)
  CommEnergyIC(WRITE, MMode1, _pgagain);    // 0x1500.  0x5555 (x2) // 0x0000 (1x)
  CommEnergyIC(WRITE, PStartTh, 0x0000);    // Active Startup Power Threshold
  CommEnergyIC(WRITE, QStartTh, 0x0000);    // Reactive Startup Power Threshold
  CommEnergyIC(WRITE, SStartTh, 0x0000);    // Apparent Startup Power Threshold
  CommEnergyIC(WRITE, PPhaseTh, 0x0000);    // Active Phase Threshold
  CommEnergyIC(WRITE, QPhaseTh, 0x0000);    // Reactive Phase Threshold
  CommEnergyIC(WRITE, SPhaseTh, 0x0000);    // Apparent  Phase Threshold
  CommEnergyIC(WRITE, CSZero, 0x4741);      // Checksum 0

// **************** Set Metering Calibration Register Values (CALIBRATION) ****************

  CommEnergyIC(WRITE, CalStart, 0x5678); // Metering calibration startup

  CommEnergyIC(WRITE, PoffsetCT1, 0x0000); // CT1 line active power offset
  CommEnergyIC(WRITE, QoffsetCT1, 0x0000); // CT1 line reactive power offset
  CommEnergyIC(WRITE, PoffsetCT2, 0x0000); // CT2 line active power offset
  CommEnergyIC(WRITE, QoffsetCT2, 0x0000); // CT2 line reactive power offset
  CommEnergyIC(WRITE, PoffsetCT3, 0x0000); // CT3 line active power offset
  CommEnergyIC(WRITE, QoffsetCT3, 0x0000); // CT3 line reactive power offset
  CommEnergyIC(WRITE, GainCT1, 0x0000);    // Line calibration gain
  CommEnergyIC(WRITE, PhiCT1, 0x0000);     // Line calibration angle
  CommEnergyIC(WRITE, GainCT2, 0x0000);    // Line calibration gain
  CommEnergyIC(WRITE, PhiCT2, 0x0000);     // Line calibration angle
  CommEnergyIC(WRITE, GainCT3, 0x0000);    // Line calibration gain
  CommEnergyIC(WRITE, PhiCT3, 0x0000);     // Line calibration angle

  CommEnergyIC(WRITE, CSOne, 0x0000); // Checksum 1

// **************** FUNDAMENTAL/HARMONIC & ENERGY CALIBRATION REGISTERS ****************

  CommEnergyIC(WRITE, HaRMStart, 0x5678);   // Metering calibration startup
  CommEnergyIC(WRITE, PoffsetCT1F, 0x0000); // CT1 Fund. active power offset
  CommEnergyIC(WRITE, PoffsetCT2F, 0x0000); // CT2 Fund. active power offset
  CommEnergyIC(WRITE, PoffsetCT3F, 0x0000); // CT3 Fund. active power offset
  CommEnergyIC(WRITE, PGainCT1F, 0x0000);   // CT1 Fund. active power gain
  CommEnergyIC(WRITE, PGainCT2F, 0x0000);   // CT2 Fund. active power gain
  CommEnergyIC(WRITE, PGainCT3F, 0x0000);   // CT3 Fund. active power gain
  CommEnergyIC(WRITE, CSTwo, 0x0000);       // Checksum 2

// **************** MEASUREMENT CALIBRATION REGISTERS ****************

  CommEnergyIC(WRITE, AdjStart, 0x5678); // Measurement calibration

  // A
  CommEnergyIC(WRITE, UGainCT1, _uGainCT1); // CT1 SVoltage RMS gain
  CommEnergyIC(WRITE, IGainCT1, _iGainCT1); // CT1 line current gain.
  CommEnergyIC(WRITE, UoffsetCT1, 0x0000);  // CT1 Voltage offset
  CommEnergyIC(WRITE, IoffsetCT1, 0x0000);  // CT1 line current offset
  // B
  CommEnergyIC(WRITE, UGainCT2, _uGainCT2); // CT2 Voltage RMS gain.
  CommEnergyIC(WRITE, IGainCT2, _iGainCT2); // CT2 line current gain
  CommEnergyIC(WRITE, UoffsetCT2, 0x0000);  // CT2 Voltage offset
  CommEnergyIC(WRITE, IoffsetCT2, 0x0000);  // CT2 line current offset
  // C
  CommEnergyIC(WRITE, UGainCT3, _uGainCT3); // CT3 Voltage RMS gain
  CommEnergyIC(WRITE, IGainCT3, _iGainCT3); // CT3 line current gain
  CommEnergyIC(WRITE, UoffsetCT3, 0x0000);  // CT3 Voltage offset
  CommEnergyIC(WRITE, IoffsetCT3, 0x0000);  // CT3 line current offset
  // N
  CommEnergyIC(WRITE, IgainN, _iGainN); // D line current gain
  // CommEnergyIC(WRITE, IgainN, 0xFD7F); // D line current gain

  CommEnergyIC(WRITE, CSThree, 0x02F6); // Checksum 3
}

int ATM90E36A::ReadRegister(signed short regh_addr, String reg_desc)
{

  Serial.print("0x");
  if (regh_addr < 0x10)
    Serial.print('0');
  Serial.print(regh_addr, HEX);

  Serial.print("\t\t");

  Serial.print("0x");
  Serial.print(Read16Register(regh_addr), HEX);

  Serial.print("\t\t\t" + reg_desc);
  Serial.print("\n");

  return (0);
}

unsigned short ATM90E36A::GetRegisters()
{

  Serial.println("ATM Specific Registers");
  Serial.println("Address\t\tValue\t\tDescription");

  ReadRegister(0x60, "");
  ReadRegister(0x61, "");
  ReadRegister(0x62, "");
  ReadRegister(0x63, "");
  ReadRegister(0x64, "");
  ReadRegister(0x65, "");
  ReadRegister(0x66, "");
  ReadRegister(0x67, "");
  ReadRegister(0x68, "");
  ReadRegister(0x69, "");
  ReadRegister(0x6A, "");
  ReadRegister(0x6B, "");
  ReadRegister(0x6C, "");
  ReadRegister(0x6D, "");
  ReadRegister(0x6E, "");
  ReadRegister(0x6F, "");

  // Serial.println("All ATM Registers");

  // for (int i = 0; i <= 0x7F; i++)
  // {
  //   ReadRegister(i, "");
  //   delay(10);
  // }

  return (0);
}

unsigned short ATM90E36A::GetCalibrationRegisters()
{
  float LineVoltage, LineCurrentCT, CalculatedPowerCT;
  int16_t Address;

  Serial.println("\nCalibration Register Check");
  Serial.println("");

  // Voltage Registers

// #if ATM_SINGLE_PHASE == true || ATM_SPLIT_PHASE == true

#if ATM_SINGLE_PHASE == true // Single Mains Voltage for all Current Measurements
  Serial.println("Single Phase Mains Voltage Selected.  Only V1 is used, for CT1, CT2, CT3\n");
  Serial.println("Remember to use PCB Jumpers to link V1, V2 and V3");
  Serial.println("or use external wire jumpers in V1, V2, and V3.\n");
#endif

#if (ATM_SINGLE_PHASE == false && ATM_SPLIT_PHASE == true) // Split Phase Mains Voltage for all Current Measurements
  Serial.println("Split Phase Mains Voltage Selected.  Only V1/CT1 and V3/CT3 are used.\n");
#endif

#if (ATM_SINGLE_PHASE == false && ATM_SPLIT_PHASE == false) // Three Phase Mains Voltage for all Current Measurements
  Serial.println("Three Phase Mains Voltage Selected.  V1/CT1, V2/CT2 and V3/CT3 are used.\n");
#endif

// #endif

// Single, Split or Three Phase  
LineVoltage = GetLineVoltage1();
  Address = 0x61;
  Serial.println("AC Mains Extrapolated Voltage: " + String(LineVoltage) + " V\n");
  Serial.print("UGain V1\t0x");
  Serial.print(Address, HEX);
  Serial.print("\t0x");
  Serial.print(Read16Register(Address), HEX);
  Serial.print(" (");
  Serial.print(Read16Register(Address), DEC);
  Serial.print(")\t");
  Serial.print(LineVoltage);
  Serial.println(" V\n");

// Three Phase
  #if ATM_SINGLE_PHASE == false && ATM_SPLIT_PHASE == false
  LineVoltage = GetLineVoltage2();
  Address = 0x65;
  Serial.print("UGain V1\t0x");
  Serial.print(Address, HEX);
  Serial.print("\t0x");
  Serial.print(Read16Register(Address), HEX);
  Serial.print(" (");
  Serial.print(Read16Register(Address), DEC);
  Serial.print(")\t");
  Serial.print(LineVoltage);
  Serial.println(" V");
#endif

// Split or Three Phase  
#if (ATM_SINGLE_PHASE == false && ATM_SPLIT_PHASE == true) || (ATM_SINGLE_PHASE == false && ATM_SPLIT_PHASE == false)
  LineVoltage = GetLineVoltage3();
  Address = 0x69;
  Serial.print("UGain V1\t0x");
  Serial.print(Address, HEX);
  Serial.print("\t0x");
  Serial.print(Read16Register(Address), HEX);
  Serial.print(" (");
  Serial.print(Read16Register(Address), DEC);
  Serial.print(")\t");
  Serial.print(LineVoltage);
  Serial.println(" V\n");
#endif

  // Current Registers

  LineCurrentCT = GetLineCurrentCT1();
  Address = 0x62;
  CalculatedPowerCT = LineVoltage * LineCurrentCT;
  Serial.print("IGain CT1\t0x");
  Serial.print(Address, HEX);
  Serial.print("\t0x");
  Serial.print(Read16Register(Address), HEX);
  Serial.print(" (");
  Serial.print(Read16Register(Address), DEC);
  Serial.print(")\t");
  Serial.print(LineCurrentCT);
  Serial.print(" A\t");
  Serial.print(CalculatedPowerCT);
  Serial.println(" W");

#if ATM_SINGLE_PHASE == true || (ATM_SINGLE_PHASE == false && ATM_SPLIT_PHASE == false)
  LineCurrentCT = GetLineCurrentCT2();
  Address = 0x66;
  CalculatedPowerCT = LineVoltage * LineCurrentCT;
  Serial.print("IGain CT2\t0x");
  Serial.print(Address, HEX);
  Serial.print("\t0x");
  Serial.print(Read16Register(Address), HEX);
  Serial.print(" (");
  Serial.print(Read16Register(Address), DEC);
  Serial.print(")\t");
  Serial.print(LineCurrentCT);
  Serial.print(" A\t");
  Serial.print(CalculatedPowerCT);
  Serial.println(" W");
#endif

// Single, Split or Three Phase
// #if ATM_SINGLE_PHASE == true || (ATM_SINGLE_PHASE == false && ATM_SPLIT_PHASE == true) || (ATM_SINGLE_PHASE == false && ATM_SPLIT_PHASE == false)
  LineCurrentCT = GetLineCurrentCT3();
  Address = 0x6A;
  CalculatedPowerCT = LineVoltage * LineCurrentCT;
  Serial.print("IGain CT3\t0x");
  Serial.print(Address, HEX);
  Serial.print("\t0x");
  Serial.print(Read16Register(Address), HEX);
  Serial.print(" (");
  Serial.print(Read16Register(Address), DEC);
  Serial.print(")\t");
  Serial.print(LineCurrentCT);
  Serial.print(" A\t");
  Serial.print(CalculatedPowerCT);
  Serial.println(" W\n");
// #endif

// Three Phase
#if ATM_SINGLE_PHASE == false && ATM_SPLIT_PHASE == false
  LineCurrentCT = GetLineCurrentCTN();
  Address = 0x6D;
  CalculatedPowerCT = LineVoltage * LineCurrentCT;
  Serial.print("IGain CTN\t0x");
  Serial.print(Address, HEX);
  Serial.print("\t0x");
  Serial.print(Read16Register(Address), HEX);
  Serial.print(" (");
  Serial.print(Read16Register(Address), DEC);
  Serial.print(")\t");
  Serial.print(LineCurrentCT);
  Serial.print(" A\t");
  Serial.print(CalculatedPowerCT);
  Serial.println(" W");
#endif

  return (0);
}
