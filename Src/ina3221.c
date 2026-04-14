//
// Created by Kok on 4/14/26.
//

#include "ina3221.h"

#include <stddef.h>

INA3221_ErrorTypeDef update_register(INA3221_HandleTypeDef *hina3221, uint8_t Register, uint16_t Data);
uint16_t value_to_reg(int16_t Value, uint16_t LSBValue);
int16_t reg_to_value(uint16_t Value, uint16_t LSBValue);

INA3221_ErrorTypeDef INA3221_Init(INA3221_HandleTypeDef *hina3221) {
    INA3221_ENSURE_CB(hina3221->Callbacks.I2CSend);
    INA3221_ENSURE_CB(hina3221->Callbacks.LogError);

    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;
    uint8_t err = 0;

    uint16_t reg = 0;

    // Config register
    reg |= ((hina3221->Config.EnabledChannels & 0x07) << 12);
    reg |= ((hina3221->Config.AveragingSamples & 0x07) << 9);
    reg |= ((hina3221->Config.BusConvTime & 0x07) << 6);
    reg |= ((hina3221->Config.ShuntConvTime & 0x07) << 3);
    reg |= ((hina3221->Config.Mode & 0x07) << 0);

    if ((ina_err = update_register(hina3221, INA3221_REG_CONFIG, reg))) {
        return ina_err;
    }

    reg = 0;

    // Channel 1 Critical Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.CriticalAlertValueCh1MicroVolts, 40);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH1_CRIT_ALERT_LIMIT, reg))) {
        return ina_err;
    }

    // Channel 2 Critical Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.CriticalAlertValueCh2MicroVolts, 40);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH2_CRIT_ALERT_LIMIT, reg))) {
        return ina_err;
    }

    // Channel 3 Critical Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.CriticalAlertValueCh3MicroVolts, 40);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH3_CRIT_ALERT_LIMIT, reg))) {
        return ina_err;
    }

    // Channel 1 Warning Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.WarningAlertValueCh1MicroVolts, 40);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH1_WARN_ALERT_LIMIT, reg))) {
        return ina_err;
    }

    // Channel 2 Warning Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.WarningAlertValueCh2MicroVolts, 40);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH2_WARN_ALERT_LIMIT, reg))) {
        return ina_err;
    }

    // Channel 3 Warning Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.WarningAlertValueCh3MicroVolts, 40);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH3_WARN_ALERT_LIMIT, reg))) {
        return ina_err;
    }

    // Shunt Voltage Sum Limit register (uV)
    reg = value_to_reg(hina3221->Config.VoltageSumAlertValueMicroVolts, 40);
    if ((ina_err = update_register(hina3221, INA3221_REG_SHUNT_VOLT_SUM_LIMIT, reg))) {
        return ina_err;
    }

    // Mask/Enable register
    reg |= (hina3221->Config.SummationChanControl << 12);
    INA3221_REG_SET_RESET(reg, 11, hina3221->Config.WarningAlertLatchEnabled);
    INA3221_REG_SET_RESET(reg, 10, hina3221->Config.CriticalAlertLatchEnabled);

    if ((ina_err = update_register(hina3221, INA3221_REG_MASK_ENABLE, reg))) {
        return ina_err;
    }

    // Power Valid Upper Limit register (mV)
    reg = value_to_reg(hina3221->Config.PowerValidUpperValueMilliVolts, 8);
    if ((ina_err = update_register(hina3221, INA3221_REG_POWER_VALID_UPPER_LIMIT, reg))) {
        return ina_err;
    }

    // Power Valid Lower Limit register (mV)
    reg = value_to_reg(hina3221->Config.PowerValidLowerValueMilliVolts, 8);
    if ((ina_err = update_register(hina3221, INA3221_REG_POWER_VALID_LOWER_LIMIT, reg))) {
        return ina_err;
    }

    return ina_err;
}

INA3221_ErrorTypeDef INA3221_Reset(INA3221_HandleTypeDef *hina3221) {
    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

    uint16_t reg = (1 << 15);
    if ((ina_err = update_register(hina3221, INA3221_REG_CONFIG, reg))) {
        return ina_err;
    }

    return ina_err;
}

INA3221_ErrorTypeDef INA3221_AvgSamplesControl(INA3221_HandleTypeDef *hina3221,
    INA3211_AveragingSamplesTypeDef AvgSamples) {
    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;
    // TODO: Read register
    // TODO: Update it
    return ina_err;
}

INA3221_ErrorTypeDef update_register(INA3221_HandleTypeDef *hina3221, uint8_t Register, uint16_t Data) {
    uint8_t err;
    if ((err = hina3221->Callbacks.I2CSend(hina3221->Config.DeviceAddress, Register, Data))) {
        hina3221->Callbacks.LogError(INA3221_ERROR_I2C, err);
        return INA3221_ERROR_I2C;
    }

    return INA3221_ERROR_OK;
}


/**
 * @brief Some registers require the value to be in a specific format (due to two's compliment).
 * This method converts a value to the expected from the device format
 * @param Value Value to convert
 * @param LSBValue LSB Value
 */
uint16_t value_to_reg(int16_t Value, uint16_t LSBValue) {
    return (uint16_t)((int16_t)(Value / LSBValue) << 3);
}

/**
 * @brief Some registers require the value to be in a specific format (due to two's compliment).
 * This method converts a register value to a decimal format
 * @param Value Value to convert
 * @param LSBValue LSB Value
 */
int16_t reg_to_value(uint16_t Value, uint16_t LSBValue) {
    return (int16_t)((uint16_t)(Value >> 3) * LSBValue);
}