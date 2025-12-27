#ifndef _MAX17048_H_
#define _MAX17048_H_
#ifdef __cplusplus
extern "C"
{
#endif

#include <hardware/i2c.h>

// Macros copied from Adafruit's Arduino library.
#define MAX1704X_I2CADDR_DEFAULT 0x36 ///< MAX17048 default i2c address

#define MAX1704X_VCELL_REG 0x02   ///< Register that holds cell voltage
#define MAX1704X_SOC_REG 0x04     ///< Register that holds cell state of charge
#define MAX1704X_MODE_REG 0x06    ///< Register that manages mode
#define MAX1704X_VERSION_REG 0x08 ///< Register that has IC version
#define MAX1704X_HIBRT_REG 0x0A   ///< Register that manages hibernation
#define MAX1704X_CONFIG_REG 0x0C  ///< Register that manages configuration
#define MAX1704X_VALERT_REG 0x14  ///< Register that holds voltage alert values
#define MAX1704X_CRATE_REG 0x16   ///< Register that holds cell charge rate
#define MAX1704X_VRESET_REG 0x18  ///< Register that holds reset voltage setting
#define MAX1704X_CHIPID_REG 0x19  ///< Register that holds semi-unique chip ID
#define MAX1704X_STATUS_REG 0x1A  ///< Register that holds current alert/status
#define MAX1704X_CMD_REG 0xFE ///< Register that can be written for special commands
#define MAX1704X_ALERTFLAG_SOC_CHANGE 0x20 ///< Alert flag for state-of-charge change
#define MAX1704X_ALERTFLAG_SOC_LOW 0x10 ///< Alert flag for state-of-charge low
#define MAX1704X_ALERTFLAG_VOLTAGE_RESET 0x08 ///< Alert flag for voltage reset dip
#define MAX1704X_ALERTFLAG_VOLTAGE_LOW 0x04 ///< Alert flag for cell voltage low
#define MAX1704X_ALERTFLAG_VOLTAGE_HIGH 0x02 ///< Alert flag for cell voltage high
#define MAX1704X_ALERTFLAG_RESET_INDICATOR 0x01 ///< Alert flag for IC reset notification

typedef struct max1704x
{
    uint8_t sda_pin;
    uint8_t scl_pin;
    uint8_t i2c_addr;
    i2c_inst_t* i2c_bus;
} max1704x_t;

void max1704x_init(max1704x_t* device, uint8_t sda_pin, uint8_t scl_pin, uint8_t i2c_addr, i2c_inst_t* i2c_bus);

void max1704x_quick_start(max1704x_t* device);

void max1704x_reset(max1704x_t* device);

bool max1704x_is_ready(const max1704x_t* device);

uint16_t max1704x_get_ic_version(const max1704x_t* device);

uint8_t max1704x_get_chip_id(const max1704x_t* device);

float max1704x_get_cell_voltage(const max1704x_t* device);

float max1704x_get_cell_percentage(const max1704x_t* device);

float max1704x_get_charge_rate(const max1704x_t* device);

void max1704x_set_alert_voltages(max1704x_t* device, float vmin, float vmax);

void max1704x_clear_alert_flags(max1704x_t* device, uint8_t flags);

void max1704x_enter_hibernate(max1704x_t* device);

void max1704x_exit_hibernate(max1704x_t*);

void max1704x_enter_sleep(max1704x_t* device);

void max1704x_exit_sleep(max1704x_t* device);

#ifdef __cplusplus
}
#endif
#endif