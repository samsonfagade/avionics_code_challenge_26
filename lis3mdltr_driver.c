
#include "lis3mdltr_driver.h"
#include "i2c.h"

#include <stddef.h>

#define LIS3MDLTR_AUTO_INCREMENT 0x80

// Register addresses for the LIS3MDLTR sensor
#define LIS3MDLTR_CTRL_REG1   0x20
#define LIS3MDLTR_CTRL_REG2   0x21
#define LIS3MDLTR_CTRL_REG3   0x22
#define LIS3MDLTR_CTRL_REG4   0x23
#define LIS3MDLTR_CTRL_REG5   0x24

#define LIS3MDLTR_REG_OUT_X_L 0x28
#define LIS3MDLTR_REG_OUT_X_H 0x29
#define LIS3MDLTR_REG_OUT_Y_L 0x2A
#define LIS3MDLTR_REG_OUT_Y_H 0x2B
#define LIS3MDLTR_REG_OUT_Z_L 0x2C
#define LIS3MDLTR_REG_OUT_Z_H 0x2D

#define LIS3MDLTR_INT_CFG     0x30


static uint8_t is_handle_valid(lis3mdltr_handle_t *dev_handle)
{
    return (dev_handle != NULL && dev_handle->is_initialised == 1);
}


lis3mdltr_status_t  lis3mdltr_initialise(uint8_t i2c_address, lis3mdltr_handle_t *dev_handle)
{
    if (dev_handle == NULL || dev_handle->is_initialised == 1) {
        return LIS3MDLTR_ERROR;
    }

    dev_handle->device_addr = i2c_address;
    dev_handle->is_initialised = 1;

    return LIS3MDLTR_OK;
}


lis3mdltr_status_t  lis3mdltr_deinitialise(lis3mdltr_handle_t *dev_handle)
{
    if (!is_handle_valid(dev_handle)) {
        return LIS3MDLTR_ERROR;
    }

    dev_handle->is_initialised = 0;

    return LIS3MDLTR_OK;
}


lis3mdltr_status_t lis3mdltr_get_fullscale(lis3mdltr_handle_t *dev_handle, lis3mdltr_fullscale_t *fullscale)
{
    lis3mdltr_status_t status = LIS3MDLTR_ERROR;

    if (!is_handle_valid(dev_handle) || fullscale == NULL) {
        return status;
    }

    uint8_t buffer[1] = {0};
    if (i2c_read(dev_handle->device_addr, LIS3MDLTR_CTRL_REG2, 1, buffer) == STATUS_OK) {

        *fullscale = (lis3mdltr_fullscale_t)((buffer[0] >> 5) & 0x03);
        status = LIS3MDLTR_OK;
    }

    return status;
}

lis3mdltr_status_t lis3mdltr_get_datarate(lis3mdltr_handle_t *dev_handle, lis3mdltr_datarate_t *datarate)
{
    lis3mdltr_status_t status = LIS3MDLTR_ERROR;

    if (!is_handle_valid(dev_handle) || datarate == NULL) {
        return status;
    }

    uint8_t buffer = {0};
    if (i2c_read(dev_handle->device_addr, LIS3MDLTR_CTRL_REG1, 1, &buffer) == STATUS_OK)
    {
        const uint8_t fast_odr = (buffer >> 1) & 0x01;

        if (fast_odr == 1)
        {
            const uint8_t om_bits = (buffer >> 5) & 0x03;
            switch(om_bits) {
                case 0:
                    *datarate = e1000_0;
                    break;
                case 1:
                    *datarate = e560_0;
                    break;
                case 2:
                    *datarate = e300_0;
                    break;
                case 3:
                    *datarate = e155_0;
                    break;
                default:
                    return LIS3MDLTR_ERROR;
            }
        }
        else
        {
            const uint8_t do_bits = (buffer >> 2) & 0x07;
            *datarate = (lis3mdltr_datarate_t)do_bits;
        }
        
        status = LIS3MDLTR_OK;
    }

    return status;
}


lis3mdltr_status_t lis3mdltr_set_datarate(lis3mdltr_handle_t *dev_handle, lis3mdltr_datarate_t datarate)
{
    lis3mdltr_status_t status = LIS3MDLTR_ERROR;

    if (!is_handle_valid(dev_handle) || datarate >= MAX_DATARATE) {
        return status;
    }

    uint8_t rd_buffer = 0;
    if (i2c_read(dev_handle->device_addr, LIS3MDLTR_CTRL_REG1, 1, &rd_buffer) == STATUS_OK)
    {
        uint8_t wr_buffer = rd_buffer & 0x81;
        if (datarate >= e155_0) {
            wr_buffer |= 0x02;
            switch(datarate)
            {
                case e155_0:
                    wr_buffer |= (3 << 5);
                    break;
                case e300_0:
                    wr_buffer |= (2 << 5);
                    break;
                case e560_0:
                    wr_buffer |= (1 << 5);
                    break;
                case e1000_0:
                    wr_buffer |= (0 << 5);
                    break;
                default:
                    return LIS3MDLTR_ERROR;
            }
        }
        else 
        {
            wr_buffer |= ((uint8_t)(datarate & 0x07) << 2);
        }

        if (i2c_write(dev_handle->device_addr, LIS3MDLTR_CTRL_REG1, 1, &wr_buffer) == STATUS_OK) {
            status = LIS3MDLTR_OK;
        }

        // From the datasheet it's not clear (to me) if CTRL_REG3 must be set before or after CTRL_REG1.
        // I am assuming it doesn't matter and it can be set after CTRL_REG1.
        if (status == LIS3MDLTR_OK)
        {
            // From the datasheet it's not clear what to set the MD[1:0] bits for fast ODR.
             if (datarate >= e0_625 && datarate <= e80_0)
             {
                uint8_t scm_rd_buffer = 0;
                if (i2c_read(dev_handle->device_addr, LIS3MDLTR_CTRL_REG3, 1, &scm_rd_buffer) == STATUS_OK)
                {
                    uint8_t scm_wr_buffer = scm_rd_buffer & 0x04;
                    scm_wr_buffer |= 0x01;

                    if (i2c_write(dev_handle->device_addr, LIS3MDLTR_CTRL_REG3, 1, &scm_wr_buffer) == STATUS_OK)
                    {
                        status = LIS3MDLTR_OK;
                    }
                    else
                    {
                        status = LIS3MDLTR_ERROR;
                    }
                }
                else
                {
                    status = LIS3MDLTR_ERROR;
                }
            }
            // From the datasheet is not clear if CTRL_REG5 must be set for fast ODR 
            // or is only for "compressing" the DATA OUT, regardless of fast or normal data rate.
        }
    }

    return status;
}


static lis3mdltr_status_t set_lis3mdltr_int(lis3mdltr_handle_t *dev_handle, uint8_t value)
{
    lis3mdltr_status_t status = LIS3MDLTR_ERROR;

    if (!is_handle_valid(dev_handle))
    {
        return status;
    }

    uint8_t rd_buffer = 0;
    if (i2c_read(dev_handle->device_addr, LIS3MDLTR_INT_CFG, 1, &rd_buffer) == STATUS_OK)
    {
        uint8_t wr_buffer = (rd_buffer & 0xEE) | 0x08;
        if (value)
        {
            wr_buffer |= 0x01;
        }

        if (i2c_write(dev_handle->device_addr, LIS3MDLTR_INT_CFG, 1, &wr_buffer) == STATUS_OK) {
            status = LIS3MDLTR_OK;
        }
    }

    return status;
}

lis3mdltr_status_t enable_lis3mdltr_int(lis3mdltr_handle_t *dev_handle)
{
    return set_lis3mdltr_int(dev_handle, 1);
}

lis3mdltr_status_t disable_lis3mdltr_int(lis3mdltr_handle_t *dev_handle)
{
    return set_lis3mdltr_int(dev_handle, 0);
}

// Assumes that the status register (0x27) has already been read and reports new data is present.
lis3mdltr_status_t lis3mdltr_read_axis(lis3mdltr_handle_t *dev_handle, lis3mdltr_axis_t axis, int16_t *value)
{
    lis3mdltr_status_t status = LIS3MDLTR_ERROR;

    if (!is_handle_valid(dev_handle) || value == NULL || axis >= MAX_AXIS) {
        return status;
    }

    uint8_t endianness = {0};
    {
        uint8_t buffer = {0};

        if (i2c_read(dev_handle->device_addr, LIS3MDLTR_CTRL_REG4, 1, buffer) == STATUS_OK)
        {
            endianness = (buffer >> 1) & 0x01;
        }
        else
        {
            return status;
        }
    }

    uint8_t buffer[2] = {0};
    const uint8_t reg_address = LIS3MDLTR_REG_OUT_X_L + (axis * 2) | LIS3MDLTR_AUTO_INCREMENT;

    // This read assumes that the I2C API auto increments the register address for multi-byte reads.
    if (i2c_read(dev_handle->device_addr, reg_address, 2, buffer) == STATUS_OK)
    {
        if (endianness == 1)
        {
            *value = (int16_t)((buffer[0] << 8) | buffer[1]);
        }
        else
        {
            *value = (int16_t)((buffer[1] << 8) | buffer[0]);
        }
        
        status = LIS3MDLTR_OK;
    }

    return status;
}


