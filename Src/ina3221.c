//
// Created by Kok on 4/14/26.
//

#include "ina3221.h"

#include <stddef.h>

INA3221_ErrorTypeDef read_channel(INA3221_HandleTypeDef *hina3221, uint8_t Register, INA3221_ReadResultTypeDef *Result);
INA3221_ErrorTypeDef read_register(INA3221_HandleTypeDef *hina3221, uint8_t Register, uint16_t *Data);
INA3221_ErrorTypeDef update_register(INA3221_HandleTypeDef *hina3221, uint8_t Register, uint16_t Data);
uint16_t value_to_reg(int32_t Value, uint16_t LSBValue, uint8_t ShiftOffset);
int32_t reg_to_value(uint16_t Value, uint16_t LSBValue, uint8_t ShiftOffset);

INA3221_ErrorTypeDef INA3221_Init(INA3221_HandleTypeDef *hina3221) {
    INA3221_ENSURE_CB(hina3221->Callbacks.I2CSend);
    INA3221_ENSURE_CB(hina3221->Callbacks.I2CRead);
    INA3221_ENSURE_CB(hina3221->Callbacks.LogError);

    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

    uint16_t reg = 0;

    // Config register
    reg |= ((hina3221->Config.EnabledChannels & 0x07) << 12);
    reg |= ((hina3221->Config.AveragingSamples & 0x07) << 9);
    reg |= ((hina3221->Config.BusConvTime & 0x07) << 6);
    reg |= ((hina3221->Config.ShuntConvTime & 0x07) << 3);
    reg |= ((hina3221->Config.Mode & 0x07) << 0);

    if ((ina_err = update_register(hina3221, INA3221_REG_CONFIG, reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    reg = 0;

    // Channel 1 Critical Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.CriticalAlertValueCh1MicroVolts, 40, 3);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH1_CRIT_ALERT_LIMIT, reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    // Channel 2 Critical Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.CriticalAlertValueCh2MicroVolts, 40, 3);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH2_CRIT_ALERT_LIMIT, reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    // Channel 3 Critical Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.CriticalAlertValueCh3MicroVolts, 40, 3);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH3_CRIT_ALERT_LIMIT, reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    // Channel 1 Warning Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.WarningAlertValueCh1MicroVolts, 40, 3);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH1_WARN_ALERT_LIMIT, reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    // Channel 2 Warning Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.WarningAlertValueCh2MicroVolts, 40, 3);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH2_WARN_ALERT_LIMIT, reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    // Channel 3 Warning Alert Limit Register (uV)
    reg = value_to_reg(hina3221->Config.WarningAlertValueCh3MicroVolts, 40, 3);
    if ((ina_err = update_register(hina3221, INA3221_REG_CH3_WARN_ALERT_LIMIT, reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    // Shunt Voltage Sum Limit register (uV)
    reg = value_to_reg(hina3221->Config.VoltageSumAlertValueMicroVolts, 40, 1);
    if ((ina_err = update_register(hina3221, INA3221_REG_SHUNT_VOLT_SUM_LIMIT, reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    reg = 0;

    // Mask/Enable register
    reg |= (hina3221->Config.SummationChanControl << 12);
    INA3221_REG_SET_RESET(reg, 11, hina3221->Config.WarningAlertLatchEnabled);
    INA3221_REG_SET_RESET(reg, 10, hina3221->Config.CriticalAlertLatchEnabled);

    if ((ina_err = update_register(hina3221, INA3221_REG_MASK_ENABLE, reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    // Power Valid Upper Limit register (mV)
    reg = value_to_reg(hina3221->Config.PowerValidUpperValueMilliVolts, 8, 3);
    if ((ina_err = update_register(hina3221, INA3221_REG_POWER_VALID_UPPER_LIMIT, reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    // Power Valid Lower Limit register (mV)
    reg = value_to_reg(hina3221->Config.PowerValidLowerValueMilliVolts, 8, 3);
    if ((ina_err = update_register(hina3221, INA3221_REG_POWER_VALID_LOWER_LIMIT, reg)) != INA3221_ERROR_OK) {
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

    uint16_t curr_reg;
    if ((ina_err = read_register(hina3221, INA3221_REG_CONFIG, &curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    curr_reg = (curr_reg & ~(0x07 << 9)) | ((AvgSamples & 0x07) << 9);

    if ((ina_err = update_register(hina3221, INA3221_REG_CONFIG, curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }
    return ina_err;
}

INA3221_ErrorTypeDef INA3221_ChannelControl(INA3221_HandleTypeDef *hina3221, uint8_t Channels, uint8_t Enabled) {
    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

    uint16_t curr_reg;
    if ((ina_err = read_register(hina3221, INA3221_REG_CONFIG, &curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    if (Enabled) {
        if ((Channels & INA3221_CH1) > 0) curr_reg |= (1 << 14);
        if ((Channels & INA3221_CH2) > 0) curr_reg |= (1 << 13);
        if ((Channels & INA3221_CH3) > 0) curr_reg |= (1 << 12);
    } else {
        if ((Channels & INA3221_CH1) > 0) curr_reg &=~ (1 << 14);
        if ((Channels & INA3221_CH2) > 0) curr_reg &=~ (1 << 13);
        if ((Channels & INA3221_CH3) > 0) curr_reg &=~ (1 << 12);
    }

    if ((ina_err = update_register(hina3221, INA3221_REG_CONFIG, curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }
    return ina_err;
}

INA3221_ErrorTypeDef INA3221_BusConvTimeControl(INA3221_HandleTypeDef *hina3221, INA3221_ConvTimeTypeDef ConvTime) {
    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

    uint16_t curr_reg;
    if ((ina_err = read_register(hina3221, INA3221_REG_CONFIG, &curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    curr_reg = (curr_reg & ~(0x07 << 6)) | ((ConvTime & 0x07) << 6);

    if ((ina_err = update_register(hina3221, INA3221_REG_CONFIG, curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }
    return ina_err;
}

INA3221_ErrorTypeDef INA3221_ShuntConvTimeControl(INA3221_HandleTypeDef *hina3221, INA3221_ConvTimeTypeDef ConvTime) {
    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

    uint16_t curr_reg;
    if ((ina_err = read_register(hina3221, INA3221_REG_CONFIG, &curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    curr_reg = (curr_reg & ~(0x07 << 3)) | ((ConvTime & 0x07) << 3);

    if ((ina_err = update_register(hina3221, INA3221_REG_CONFIG, curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }
    return ina_err;
}

INA3221_ErrorTypeDef INA3221_ModeControl(INA3221_HandleTypeDef *hina3221, INA3221_ModeTypeDef Mode) {
    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

    uint16_t curr_reg;
    if ((ina_err = read_register(hina3221, INA3221_REG_CONFIG, &curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    curr_reg = (curr_reg & ~(0x07)) | (Mode & 0x07);

    if ((ina_err = update_register(hina3221, INA3221_REG_CONFIG, curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }
    return ina_err;
}

INA3221_ErrorTypeDef INA3221_SumChanControl(INA3221_HandleTypeDef *hina3221, uint8_t Channels, uint8_t Enabled) {
    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

    uint16_t curr_reg;
    if ((ina_err = read_register(hina3221, INA3221_REG_MASK_ENABLE, &curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    if (Enabled) {
        if ((Channels & INA3221_SUM_CTRL_CH1) > 0) curr_reg |= (1 << 14);
        if ((Channels & INA3221_SUM_CTRL_CH2) > 0) curr_reg |= (1 << 13);
        if ((Channels & INA3221_SUM_CTRL_CH3) > 0) curr_reg |= (1 << 12);
    } else {
        if ((Channels & INA3221_SUM_CTRL_CH1) > 0) curr_reg &=~ (1 << 14);
        if ((Channels & INA3221_SUM_CTRL_CH2) > 0) curr_reg &=~ (1 << 13);
        if ((Channels & INA3221_SUM_CTRL_CH3) > 0) curr_reg &=~ (1 << 12);
    }

    if ((ina_err = update_register(hina3221, INA3221_REG_MASK_ENABLE, curr_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }
    return ina_err;
}

INA3221_ErrorTypeDef INA3221_SumVoltageAlertControl(INA3221_HandleTypeDef *hina3221, int16_t VoltageSumAlertValueMicroVolts) {
    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

    if ((ina_err = update_register(hina3221, INA3221_REG_SHUNT_VOLT_SUM_LIMIT, value_to_reg(VoltageSumAlertValueMicroVolts, 40, 1))) != INA3221_ERROR_OK) {
        return ina_err;
    }
    return ina_err;
}

INA3221_ErrorTypeDef INA3221_PowerValidValueControl(INA3221_HandleTypeDef *hina3221, int16_t UpperValueMilliVolts,
    int16_t LowerValueMilliVolts) {
    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

    if ((ina_err = update_register(hina3221, INA3221_REG_POWER_VALID_UPPER_LIMIT, value_to_reg(UpperValueMilliVolts, 8, 3))) != INA3221_ERROR_OK) {
        return ina_err;
    }

    if ((ina_err = update_register(hina3221, INA3221_REG_POWER_VALID_LOWER_LIMIT, value_to_reg(LowerValueMilliVolts, 8, 3))) != INA3221_ERROR_OK) {
        return ina_err;
    }
    return ina_err;
}

INA3221_ErrorTypeDef INA3221_CriticalAlertControl(INA3221_HandleTypeDef *hina3221, uint8_t LatchEnabled,
    int16_t ValueCh1MicroVolts, int16_t ValueCh2MicroVolts, int16_t ValueCh3MicroVolts) {
    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

    uint16_t mask_reg;
    if ((ina_err = read_register(hina3221, INA3221_REG_MASK_ENABLE, &mask_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    if ((ina_err = update_register(hina3221, INA3221_REG_CH1_CRIT_ALERT_LIMIT, value_to_reg(ValueCh1MicroVolts, 40, 3))) != INA3221_ERROR_OK) {
        return ina_err;
    }

    if ((ina_err = update_register(hina3221, INA3221_REG_CH2_CRIT_ALERT_LIMIT, value_to_reg(ValueCh2MicroVolts, 40, 3))) != INA3221_ERROR_OK) {
        return ina_err;
    }

    if ((ina_err = update_register(hina3221, INA3221_REG_CH3_CRIT_ALERT_LIMIT, value_to_reg(ValueCh3MicroVolts, 40, 3))) != INA3221_ERROR_OK) {
        return ina_err;
    }

    if (LatchEnabled) mask_reg |= (1 << 10);
    else mask_reg &=~ (1 << 10);

    if ((ina_err = update_register(hina3221, INA3221_REG_MASK_ENABLE, mask_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    return ina_err;
}

INA3221_ErrorTypeDef INA3221_WarningAlertControl(INA3221_HandleTypeDef *hina3221, uint8_t LatchEnabled,
    int16_t ValueCh1MicroVolts, int16_t ValueCh2MicroVolts, int16_t ValueCh3MicroVolts) {
        INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

        uint16_t mask_reg;
        if ((ina_err = read_register(hina3221, INA3221_REG_MASK_ENABLE, &mask_reg)) != INA3221_ERROR_OK) {
            return ina_err;
        }

        if ((ina_err = update_register(hina3221, INA3221_REG_CH1_WARN_ALERT_LIMIT, value_to_reg(ValueCh1MicroVolts, 40, 3))) != INA3221_ERROR_OK) {
            return ina_err;
        }

        if ((ina_err = update_register(hina3221, INA3221_REG_CH2_WARN_ALERT_LIMIT, value_to_reg(ValueCh2MicroVolts, 40, 3))) != INA3221_ERROR_OK) {
            return ina_err;
        }

        if ((ina_err = update_register(hina3221, INA3221_REG_CH3_WARN_ALERT_LIMIT, value_to_reg(ValueCh3MicroVolts, 40, 3))) != INA3221_ERROR_OK) {
            return ina_err;
        }

        if (LatchEnabled) mask_reg |= (1 << 11);
        else mask_reg &=~ (1 << 11);

        if ((ina_err = update_register(hina3221, INA3221_REG_MASK_ENABLE, mask_reg)) != INA3221_ERROR_OK) {
            return ina_err;
        }

        return ina_err;
}

INA3221_ErrorTypeDef INA3221_ReadChan(INA3221_HandleTypeDef *hina3221, uint8_t Channel, INA3221_ReadResultTypeDef *Result) {
    return read_channel(hina3221, Channel, Result);
}

INA3221_ErrorTypeDef read_channel(INA3221_HandleTypeDef *hina3221, uint8_t Channel, INA3221_ReadResultTypeDef *Result) {
    INA3221_ErrorTypeDef ina_err = INA3221_ERROR_OK;

    uint8_t shunt_reg_addr = 0;
    uint8_t bus_reg_addr = 0;
    if ((Channel & (INA3221_CH1)) > 0) {
        shunt_reg_addr = INA3221_REG_CH1_SHUNT_VOLT;
        bus_reg_addr = INA3221_REG_CH1_BUS_VOLT;
    } else if ((Channel & (INA3221_CH2)) > 0) {
        shunt_reg_addr = INA3221_REG_CH2_SHUNT_VOLT;
        bus_reg_addr = INA3221_REG_CH2_BUS_VOLT;
    } else if ((Channel & (INA3221_CH3)) > 0) {
        shunt_reg_addr = INA3221_REG_CH3_SHUNT_VOLT;
        bus_reg_addr = INA3221_REG_CH3_BUS_VOLT;
    }

    uint16_t shunt_reg;
    if ((ina_err = read_register(hina3221, shunt_reg_addr, &shunt_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    uint16_t bus_reg;
    if ((ina_err = read_register(hina3221, bus_reg_addr, &bus_reg)) != INA3221_ERROR_OK) {
        return ina_err;
    }

    int32_t shunt_microvolts = reg_to_value(shunt_reg, 40, 3);

    // Default for CH1
    uint16_t shunt_resistance = hina3221->Config.ShuntResistanceCh1MilliOhms;
    if (Channel == INA3221_CH2) shunt_resistance = hina3221->Config.ShuntResistanceCh2MilliOhms;
    if (Channel == INA3221_CH3) shunt_resistance = hina3221->Config.ShuntResistanceCh3MilliOhms;

    int32_t current_milliamps = shunt_microvolts / shunt_resistance;

    INA3221_ReadResultTypeDef result = {
        .MilliVolts = reg_to_value(bus_reg, 8, 3),
        .MilliAmps = current_milliamps
    };

    *Result = result;

    return ina_err;
}

INA3221_ErrorTypeDef read_register(INA3221_HandleTypeDef *hina3221, uint8_t Register, uint16_t *Data) {
    uint8_t err;
    if ((err = hina3221->Callbacks.I2CRead(hina3221->Config.DeviceAddress, Register, Data)) != 0) {
        hina3221->Callbacks.LogError(INA3221_ERROR_I2C_READ, err);
        return INA3221_ERROR_I2C_READ;
    }
    return INA3221_ERROR_OK;
}

INA3221_ErrorTypeDef update_register(INA3221_HandleTypeDef *hina3221, uint8_t Register, uint16_t Data) {
    uint8_t err;
    if ((err = hina3221->Callbacks.I2CSend(hina3221->Config.DeviceAddress, Register, Data))) {
        hina3221->Callbacks.LogError(INA3221_ERROR_I2C_WRITE, err);
        return INA3221_ERROR_I2C_WRITE;
    }

    return INA3221_ERROR_OK;
}

/**
 * @brief Some registers require the value to be in a specific format (due to two's compliment).
 * This method converts a value to the expected from the device format
 * @param Value Value to convert
 * @param LSBValue LSB Value
 */
uint16_t value_to_reg(int32_t Value, uint16_t LSBValue, uint8_t ShiftOffset) {
    return (uint16_t)((uint32_t)(Value / (int32_t)LSBValue) << ShiftOffset);
}

/**
 * @brief Some registers require the value to be in a specific format (due to two's compliment).
 * This method converts a register value to a decimal format
 * @param Value Value to convert
 * @param LSBValue LSB Value
 */
int32_t reg_to_value(uint16_t Value, uint16_t LSBValue, uint8_t ShiftOffset) {
    // The double cast (int32_t)(int16_t)Value is intentional — first reinterpret the bits as signed (for sign extension),
    // then widen to int32_t so the shift operates on a signed 32-bit value, which is well-defined.
    return ((int32_t)(int16_t)Value >> ShiftOffset) * (int32_t)LSBValue;
}