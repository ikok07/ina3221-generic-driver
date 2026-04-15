//
// Created by Kok on 4/14/26.
//

#ifndef STM32_F401_CBU6_INA3221_H
#define STM32_F401_CBU6_INA3221_H

#include <stdint.h>

#define INA3221_REG_CONFIG                                          0x00
#define INA3221_REG_CH1_SHUNT_VOLT                                  0x01
#define INA3221_REG_CH1_BUS_VOLT                                    0x02
#define INA3221_REG_CH2_SHUNT_VOLT                                  0x03
#define INA3221_REG_CH2_BUS_VOLT                                    0x04
#define INA3221_REG_CH3_SHUNT_VOLT                                  0x05
#define INA3221_REG_CH3_BUS_VOLT                                    0x06
#define INA3221_REG_CH1_CRIT_ALERT_LIMIT                            0x07
#define INA3221_REG_CH1_WARN_ALERT_LIMIT                            0x08
#define INA3221_REG_CH2_CRIT_ALERT_LIMIT                            0x09
#define INA3221_REG_CH2_WARN_ALERT_LIMIT                            0x0A
#define INA3221_REG_CH3_CRIT_ALERT_LIMIT                            0x0B
#define INA3221_REG_CH3_WARN_ALERT_LIMIT                            0x0C
#define INA3221_REG_SHUNT_VOLT_SUM                                  0x0D
#define INA3221_REG_SHUNT_VOLT_SUM_LIMIT                            0x0E
#define INA3221_REG_MASK_ENABLE                                     0x0F
#define INA3221_REG_POWER_VALID_UPPER_LIMIT                         0x10
#define INA3221_REG_POWER_VALID_LOWER_LIMIT                         0x11
#define INA3221_REG_MAN_ID                                          0xFE
#define INA3221_DIE_ID                                              0xFF

#define INA3221_REG_SET_RESET(Reg, Offset, Set)           (Set) ? (Reg |= (1U << (Offset))) : (Reg &=~ (1U << (Offset)))
#define INA3221_ENSURE_CB(Cb)                             do {if ((Cb) == NULL) return INA3221_ERROR_MISSING_CB; } while (0)

#define INA3221_CH1                         (1 << 2)
#define INA3221_CH2                         (1 << 1)
#define INA3221_CH3                         (1 << 0)

#define INA3221_SUM_CTRL_CH1                (1 << 2)
#define INA3221_SUM_CTRL_CH2                (1 << 1)
#define INA3221_SUM_CTRL_CH3                (1 << 0)

typedef enum {
    INA3221_ERROR_OK,
    INA3221_ERROR_I2C_WRITE,
    INA3221_ERROR_I2C_READ,
    INA3221_ERROR_MISSING_CB
} INA3221_ErrorTypeDef;

typedef enum {
    INA3221_AVG_SAMPLES_1,
    INA3221_AVG_SAMPLES_4,
    INA3221_AVG_SAMPLES_16,
    INA3221_AVG_SAMPLES_64,
    INA3221_AVG_SAMPLES_128,
    INA3221_AVG_SAMPLES_256,
    INA3221_AVG_SAMPLES_512,
    INA3221_AVG_SAMPLES_1024,
} INA3211_AveragingSamplesTypeDef;

typedef enum {
    INA3221_BUS_CONV_140US,
    INA3221_BUS_CONV_204US,
    INA3221_BUS_CONV_332US,
    INA3221_BUS_CONV_588US,
    INA3221_BUS_CONV_1_1MS,
    INA3221_BUS_CONV_2_116MS,
    INA3221_BUS_CONV_4_156MS,
    INA3221_BUS_CONV_8_244MS,
} INA3221_ConvTimeTypeDef;

typedef enum {
    INA3221_MODE_POWER_DOWN,
    INA3221_MODE_SHUNT_SINGLE_SHOT,
    INA3221_MODE_BUS_SINGLE_SHOT,
    INA3221_MODE_SHUNT_BUS_SINGLE_SHOT,
    INA3221_MODE_SHUNT_CONTINUOUS = 5,
    INA3221_MODE_BUS_CONTINUOUS,
    INA3221_MODE_SHUNT_BUS_CONTINUOUS,
} INA3221_ModeTypeDef;

typedef struct {
    uint8_t DeviceAddress;
    uint16_t ShuntResistanceMilliOhms;
    uint8_t EnabledChannels;
    INA3211_AveragingSamplesTypeDef AveragingSamples;                                       // These bits set the number of samples that are collected and averaged together.
    INA3221_ConvTimeTypeDef BusConvTime;                                                    // These bits set the conversion time for the bus-voltage measurement.
    INA3221_ConvTimeTypeDef ShuntConvTime;                                                  // These bits set the conversion time for the shunt-voltage measurement.
    INA3221_ModeTypeDef Mode;                                                               // These bits select continuous, single-shot (triggered), or power-down mode of operation.

    uint8_t SummationChanControl;                                                           // These bits determine which shunt voltage measurement channels are enabled to fill the Shunt-Voltage Sum register. The selection of these bits does not impact the individual channel enable or disable status, or the corresponding channel measurements
    int16_t VoltageSumAlertValueMicroVolts;                                                  // The sum of the single conversion shunt voltages of the selected channels

    /*
     * The power-valid condition is reached when all bus-voltage channels exceed the value set in this limit register.
     * When the powervalid condition is met, the PV alert pin asserts high to indicate that the INA3221 has confirmed
     * all bus voltage channels are above the power-valid upper-limit value
     */
    int16_t PowerValidUpperValueMilliVolts;                                                     // The value used to determine if the power-valid conditions are met
    int16_t PowerValidLowerValueMilliVolts;                                                     // The value used to determine if any of the bus-voltage channels drops below the power-valid lower-limit when the power-valid conditions are met

    uint8_t CriticalAlertLatchEnabled;                                                          // These bits configure the latching feature of the Critical alert pin
    int16_t CriticalAlertValueCh1MicroVolts;                                                    // The value used to compare to each shunt voltage conversion on channel 1 to detect fast overcurrent events.
    int16_t CriticalAlertValueCh2MicroVolts;                                                    // The value used to compare to each shunt voltage conversion on channel 2 to detect fast overcurrent events.
    int16_t CriticalAlertValueCh3MicroVolts;                                                    // The value used to compare to each shunt voltage conversion on channel 3 to detect fast overcurrent events.

    uint8_t WarningAlertLatchEnabled;                                                           // These bits configure the latching feature of the Warning alert pin
    int16_t WarningAlertValueCh1MicroVolts;                                                     // The value used to compare to the averaged shunt voltage value of channel 1 to detect a longer duration overcurrent event.
    int16_t WarningAlertValueCh2MicroVolts;                                                     // The value used to compare to the averaged shunt voltage value of channel 2 to detect a longer duration overcurrent event.
    int16_t WarningAlertValueCh3MicroVolts;                                                     // The value used to compare to the averaged shunt voltage value of channel 3 to detect a longer duration overcurrent event.
} INA3211_ConfigTypeDef;

typedef struct {
    uint8_t (*I2CSend)(uint8_t DeviceAddress, uint8_t RegisterAddress, uint16_t Data);
    uint8_t (*I2CRead)(uint8_t DeviceAddress, uint8_t RegisterAddress, uint16_t *RegContents);
    void (*LogError)(INA3221_ErrorTypeDef DeviceError, uint8_t SpecificErrorCode);
} INA3221_CallbacksTypeDef;

typedef struct {
    int32_t MilliVolts;
    int32_t MilliAmps;
} INA3221_ReadResultTypeDef;

typedef struct {
    INA3211_ConfigTypeDef Config;
    INA3221_CallbacksTypeDef Callbacks;
} INA3221_HandleTypeDef;

/**
 * @brief Initializes the device using the provided config in the device's handle
 * @param hina3221 Device Handle
 */
INA3221_ErrorTypeDef INA3221_Init(INA3221_HandleTypeDef *hina3221);

/**
 * @brief Resets all device registers. Same as power-on reset (POR)
 * @param hina3221 Device Handle
 */
INA3221_ErrorTypeDef INA3221_Reset(INA3221_HandleTypeDef *hina3221);

/**
 * @brief Controls the number of samples that are collected and averaged together
 * @param hina3221 Device Handle
 * @param AvgSamples Number of samples for averaging (1, 4, 16, 128, 256, 512, or 1024)
 */
INA3221_ErrorTypeDef INA3221_AvgSamplesControl(INA3221_HandleTypeDef *hina3221, INA3211_AveragingSamplesTypeDef AvgSamples);

/**
 * @brief Enables or disables specific measurement channels
 * @param hina3221 Device Handle
 * @param Channels Channel selection (use INA3221_CH1, INA3221_CH2, INA3221_CH3 or combinations)
 * @param Enabled 1 to enable, 0 to disable the selected channels
 */
INA3221_ErrorTypeDef INA3221_ChannelControl(INA3221_HandleTypeDef *hina3221, uint8_t Channels, uint8_t Enabled);

/**
 * @brief Sets the conversion time for bus voltage measurements
 * @param hina3221 Device Handle
 * @param ConvTime Bus voltage conversion time (140µs to 8.244ms)
 */
INA3221_ErrorTypeDef INA3221_BusConvTimeControl(INA3221_HandleTypeDef *hina3221, INA3221_ConvTimeTypeDef ConvTime);

/**
 * @brief Sets the conversion time for shunt voltage measurements
 * @param hina3221 Device Handle
 * @param ConvTime Shunt voltage conversion time (140µs to 8.244ms)
 */
INA3221_ErrorTypeDef INA3221_ShuntConvTimeControl(INA3221_HandleTypeDef *hina3221, INA3221_ConvTimeTypeDef ConvTime);

/**
 * @brief Sets the operating mode of the INA3221 device
 * @param hina3221 Device Handle
 * @param Mode Operating mode
 */
INA3221_ErrorTypeDef INA3221_ModeControl(INA3221_HandleTypeDef *hina3221, INA3221_ModeTypeDef Mode);

/**
 * @brief Controls which channels are included in the voltage summation calculation
 * @param hina3221 Device Handle
 * @param Channels Channel selection for summation (use INA3221_SUM_CTRL_CH1, INA3221_SUM_CTRL_CH2, INA3221_SUM_CTRL_CH3, or combinations)
 * @param Enabled 1 to enable summation for selected channels, 0 to disable
 */
INA3221_ErrorTypeDef INA3221_SumChanControl(INA3221_HandleTypeDef *hina3221, uint8_t Channels, uint8_t Enabled);

/**
 * @brief Sets the alert threshold for the sum of shunt voltages
 * @param hina3221 Device Handle
 * @param VoltageSumAlertValueMicroVolts The threshold value for voltage sum alert trigger
 */
INA3221_ErrorTypeDef INA3221_SumVoltageAlertControl(INA3221_HandleTypeDef *hina3221, int16_t VoltageSumAlertValueMicroVolts);

/**
 * @brief Sets the power-valid upper and lower threshold values
 * @param hina3221 Device Handle
 * @param UpperValueMilliVolts The upper threshold value for power-valid condition
 * @param LowerValueMilliVolts The lower threshold value for power-valid condition
 * @note Power-valid condition is reached when all bus-voltage channels exceed the upper value.
 *       Alert triggers if any channel drops below the lower value when power-valid conditions are met.
 */
INA3221_ErrorTypeDef INA3221_PowerValidValueControl(INA3221_HandleTypeDef *hina3221, int16_t UpperValueMilliVolts, int16_t LowerValueMilliVolts);

/**
 * @brief Configures critical alert thresholds and latching behavior
 * @param hina3221 Device Handle
 * @param LatchEnabled 1 to enable alert latching, 0 to disable
 * @param ValueCh1MicroVolts Critical alert threshold value for channel 1
 * @param ValueCh2MicroVolts Critical alert threshold value for channel 2
 * @param ValueCh3MicroVolts Critical alert threshold value for channel 3
 * @note Critical alerts are used to detect fast overcurrent events by comparing individual shunt voltage conversions to the threshold values.
 */
INA3221_ErrorTypeDef INA3221_CriticalAlertControl(INA3221_HandleTypeDef *hina3221, uint8_t LatchEnabled, int16_t ValueCh1MicroVolts, int16_t ValueCh2MicroVolts, int16_t ValueCh3MicroVolts);

/**
 * @brief Configures warning alert thresholds and latching behavior
 * @param hina3221 Device Handle
 * @param LatchEnabled 1 to enable alert latching, 0 to disable
 * @param ValueCh1MicroVolts Warning alert threshold value for channel 1
 * @param ValueCh2MicroVolts Warning alert threshold value for channel 2
 * @param ValueCh3MicroVolts Warning alert threshold value for channel 3
 * @note Warning alerts are used to detect longer duration overcurrent events by comparing averaged shunt voltage values to the threshold values.
 */
INA3221_ErrorTypeDef INA3221_WarningAlertControl(INA3221_HandleTypeDef *hina3221, uint8_t LatchEnabled, int16_t ValueCh1MicroVolts, int16_t ValueCh2MicroVolts, int16_t ValueCh3MicroVolts);

/**
 * @brief Measures the voltage and current on channel 1
 * @param hina3221 Device Handle
 * @param Result Result containing measured data
 * @note If some measurement is disabled (e.g., bus or shunt), the field in the result will be set to 0
 */
INA3221_ErrorTypeDef INA3221_ReadChan1(INA3221_HandleTypeDef *hina3221, INA3221_ReadResultTypeDef *Result);

/**
 * @brief Measures the voltage and current on channel 2
 * @param hina3221 Device Handle
 * @param Result Result containing measured data
 * @note If some measurement is disabled (e.g., bus or shunt), the field in the result will be set to 0
 */
INA3221_ErrorTypeDef INA3221_ReadChan2(INA3221_HandleTypeDef *hina3221, INA3221_ReadResultTypeDef *Result);

/**
 * @brief Measures the voltage and current on channel 3
 * @param hina3221 Device Handle
 * @param Result Result containing measured data
 * @note If some measurement is disabled (e.g., bus or shunt) the field in the result will be set to 0
 */
INA3221_ErrorTypeDef INA3221_ReadChan3(INA3221_HandleTypeDef *hina3221, INA3221_ReadResultTypeDef *Result);

#endif //STM32_F401_CBU6_INA3221_H