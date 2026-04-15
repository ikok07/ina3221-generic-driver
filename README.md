# INA3221 Driver

This is a C driver for the **INA3221** triple-channel, high-side voltage and shunt current monitor with I2C interface.

## Features
- Support for 3 independent channels.
- Voltage (Bus) and Current (Shunt) measurement.
- Configurable averaging and conversion times.
- Programmable alert thresholds (Critical, Warning, Power Valid, Summation).
- Callback-based I2C communication for portability.

## Configuration

The driver uses an `INA3221_HandleTypeDef` structure which contains a `Config` and `Callbacks` sub-structures.

### Config (`INA3211_ConfigTypeDef`)
- `DeviceAddress`: I2C address of the INA3221 (e.g., `0x40` if A0 is GND).
- `ShuntResistanceMilliOhms`: Resistance of the shunt resistor in mΩ (used for mA calculation).
- `EnabledChannels`: Bitmask of enabled channels (`INA3221_CH1`, `INA3221_CH2`, `INA3221_CH3`).
- `AveragingSamples`: Number of samples to average (1 to 1024).
- `BusConvTime`: Conversion time for bus voltage (140µs to 8.244ms).
- `ShuntConvTime`: Conversion time for shunt voltage (140µs to 8.244ms).
- `Mode`: Operating mode (Power-down, Single-shot, or Continuous).
- `SummationChanControl`: Channels included in the shunt voltage summation.
- `VoltageSumAlertValueMicroVolts`: Threshold for the summation alert (in µV).
- `PowerValidUpperValueMilliVolts` / `PowerValidLowerValueMilliVolts`: Thresholds for the Power Valid (PV) pin.
- `CriticalAlertValueCh1-3MicroVolts`: Individual shunt voltage thresholds for fast overcurrent detection.
- `WarningAlertValueCh1-3MicroVolts`: Individual shunt voltage thresholds for averaged overcurrent detection.
- `CriticalAlertLatchEnabled` / `WarningAlertLatchEnabled`: Enable/Disable latching for alert pins.

### Callbacks (`INA3221_CallbacksTypeDef`)
The driver requires three mandatory callbacks to be implemented for your specific hardware (e.g., STM32 HAL):
- `I2CSend`: Function to write a 16-bit value to a register.
- `I2CRead`: Function to read a 16-bit value from a register.
- `LogError`: Function to log errors encountered during operation.

## Usage

### 1. Initialization
```c
INA3221_HandleTypeDef hina3221;

// Define callbacks
uint8_t my_i2c_send(uint8_t addr, uint8_t reg, uint16_t data) { /* ... */ }
uint8_t my_i2c_read(uint8_t addr, uint8_t reg, uint16_t *data) { /* ... */ }
void my_log_error(INA3221_ErrorTypeDef err, uint8_t code) { /* ... */ }

// Setup configuration
hina3221.Callbacks.I2CSend = my_i2c_send;
hina3221.Callbacks.I2CRead = my_i2c_read;
hina3221.Callbacks.LogError = my_log_error;

hina3221.Config.DeviceAddress = 0x80; // 0x40 << 1
hina3221.Config.ShuntResistanceMilliOhms = 100; // 100mOhm
hina3221.Config.EnabledChannels = INA3221_CH1 | INA3221_CH2 | INA3221_CH3;
hina3221.Config.AveragingSamples = INA3221_AVG_SAMPLES_16;
hina3221.Config.BusConvTime = INA3221_BUS_CONV_1_1MS;
hina3221.Config.ShuntConvTime = INA3221_SHUNT_CONV_1_1MS;
hina3221.Config.Mode = INA3221_MODE_SHUNT_BUS_CONTINUOUS;

// Initialize
if (INA3221_Init(&hina3221) != INA3221_ERROR_OK) {
    // Error handling
}
```

### 2. Reading Data
```c
INA3221_ReadResultTypeDef result;

if (INA3221_ReadChan1(&hina3221, &result) == INA3221_ERROR_OK) {
    printf("Channel 1: %ld mV, %ld mA\n", result.MilliVolts, result.MilliAmps);
}
```

## API Methods

### Core Functions
- `INA3221_Init(hina3221)`: Configures the device according to the handle's configuration.
- `INA3221_Reset(hina3221)`: Triggers a software reset.
- `INA3221_ReadChan1/2/3(hina3221, result)`: Reads bus voltage and calculates current for the specific channel.

### Dynamic Control
- `INA3221_AvgSamplesControl(hina3221, samples)`: Change averaging settings on the fly.
- `INA3221_ChannelControl(hina3221, channels, enabled)`: Enable or disable channels.
- `INA3221_ModeControl(hina3221, mode)`: Change power/sampling mode.
- `INA3221_BusConvTimeControl(hina3221, time)` / `INA3221_ShuntConvTimeControl(hina3221, time)`: Change conversion timings.

### Alert Management
- `INA3221_CriticalAlertControl(...)`: Configure critical alert thresholds and latching.
- `INA3221_WarningAlertControl(...)`: Configure warning alert thresholds and latching.
- `INA3221_PowerValidValueControl(...)`: Configure Power Valid thresholds.
- `INA3221_SumVoltageAlertControl(...)`: Configure summation threshold.
- `INA3221_SumChanControl(...)`: Select which channels contribute to the summation.
