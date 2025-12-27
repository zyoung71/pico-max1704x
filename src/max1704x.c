#include "max1704x.h"
#include "hardware/gpio.h"

static uint16_t _i2c_read(const max1704x_t* device, uint8_t reg);
static void _i2c_write(const max1704x_t* device, uint8_t reg, uint16_t write);

static int min(int _1, int _2);
static int max(int _1, int _2);

void max1704x_init(max1704x_t* device, uint8_t sda_pin, uint8_t scl_pin, uint8_t i2c_addr, i2c_inst_t* i2c_bus)
{
    device->sda_pin = sda_pin;
    device->scl_pin = scl_pin;
    device->i2c_bus = i2c_bus;
    device->i2c_addr = i2c_addr;

    gpio_init(sda_pin);
    gpio_init(scl_pin);
    gpio_set_function(sda_pin, GPIO_FUNC_I2C);
    gpio_set_function(scl_pin, GPIO_FUNC_I2C);
    gpio_pull_up(sda_pin);
    gpio_pull_down(scl_pin);
}

void max1704x_quick_start(max1704x_t* device)
{
    _i2c_write(device, MAX1704X_MODE_REG, 0x4000);
}

void max1704x_reset(max1704x_t* device)
{
    _i2c_write(device, MAX1704X_CMD_REG, 0x5400);
    max1704x_clear_alert_flags(device, MAX1704X_ALERTFLAG_RESET_INDICATOR);
}

bool max1704x_is_ready(const max1704x_t* device)
{
    return (max1704x_get_ic_version(device) & 0xFFF0) == 0x0010;
}

uint16_t max1704x_get_ic_version(const max1704x_t* device)
{
    return _i2c_read(device, MAX1704X_VERSION_REG);
}

uint8_t max1704x_get_chip_id(const max1704x_t* device)
{
    return _i2c_read(device, MAX1704X_CHIPID_REG);
}

float max1704x_get_cell_voltage(const max1704x_t* device)
{
    uint16_t raw = _i2c_read(device, MAX1704X_VCELL_REG);
    return (raw >> 4) * 0.00125f;
}

float max1704x_get_cell_percentage(const max1704x_t* device)
{
    uint16_t raw = _i2c_read(device, MAX1704X_SOC_REG);
    return raw / 256.f;
}

float max1704x_get_charge_rate(const max1704x_t* device)
{
    uint16_t raw = _i2c_read(device, MAX1704X_CRATE_REG);
    return raw * 0.208f;
}

uint8_t max1704x_get_alerts(const max1704x_t* device)
{
    return _i2c_read(device, MAX1704X_STATUS_REG) & 0x7F;
}

void max1704x_set_alert_voltages(max1704x_t* device, float vmin, float vmax)
{
    vmin *= 50.f;
    vmax *= 50.f;
    uint8_t vmin_i = min(255, max(0, (int)vmin));
    uint8_t vmax_i = min(255, max(0, (int)vmax));
    _i2c_write(device, MAX1704X_VALERT_REG, vmin_i);
    _i2c_write(device, MAX1704X_VALERT_REG + 1, vmax_i);
}

void max1704x_clear_alert_flags(max1704x_t* device, uint8_t flags)
{
    uint16_t raw = _i2c_read(device, MAX1704X_STATUS_REG);
    _i2c_write(device, MAX1704X_STATUS_REG, raw & ~flags);
}

void max1704x_enter_hibernate(max1704x_t* device)
{
    _i2c_write(device, MAX1704X_HIBRT_REG, 0xFFFF);
}

void max1704x_exit_hibernate(max1704x_t* device)
{
    _i2c_write(device, MAX1704X_HIBRT_REG, 0x0000);
}

void max1704x_enter_sleep(max1704x_t* device)
{
    _i2c_write(device, MAX1704X_MODE_REG, 0x2000);
}

void max1704x_exit_sleep(max1704x_t* device)
{
    _i2c_write(device, MAX1704X_MODE_REG, 0x0000);
}

static uint16_t _i2c_read(const max1704x_t* device, uint8_t reg)
{
    uint8_t buff[2];
    i2c_write_blocking(device->i2c_bus, device->i2c_addr, &reg, 1, true);
    i2c_read_blocking(device->i2c_bus, device->i2c_addr, buff, 2, false);
    return (buff[0] << 8) | buff[1];
}

static void _i2c_write(const max1704x_t* device, uint8_t reg, uint16_t write)
{
    uint8_t data[3];
    data[0] = reg;
    data[1] = write >> 8;
    data[2] = write & 0xFF;
    i2c_write_blocking(device->i2c_bus, device->i2c_addr, data, 3, false);
}

static int min(int _1, int _2)
{
    return _1 < _2 ? _1 : _2;
}

static int max(int _1, int _2)
{
    return _1 < _2 ? _2 : _1;
}