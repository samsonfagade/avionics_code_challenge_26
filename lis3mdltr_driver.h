

#ifndef LIS3MDLTR_DRIVER_H
#define LIS3MDLTR_DRIVER_H


#include "lis3mdltr_driver_cfg.h"

#include <stdint.h>


typedef enum {

    LIS3MDLTR_OK = 0,
    LIS3MDLTR_ERROR = 1

} lis3mdltr_status_t;


typedef struct
{
    /// @brief The 7-bit I2C address of the LIS3MDLTR sensor
    uint8_t  device_addr;

    // With modern C this could be a bool, but an uint8_t is backwards compatible with older C standards.
    uint8_t  is_initialised; 
} lis3mdltr_handle_t;

 
/// @brief Initialize the LIS3MDLTR sensor handle
/// @param i2c_address The I2C address of the LIS3MDLTR sensor
/// @param dev_handle  Pointer to the device handle to be initialized
/// @return Operation result
lis3mdltr_status_t  lis3mdltr_initialise(uint8_t i2c_address, lis3mdltr_handle_t *dev_handle);

/// @brief Deinitialize the LIS3MDLTR sensor handle
/// @param dev_handle Pointer to the device handle to be deinitialized
/// @return Operation result
lis3mdltr_status_t  lis3mdltr_deinitialise(lis3mdltr_handle_t *dev_handle);


/// @brief Get the current full scale of the LIS3MDLTR sensor
/// @param dev_handle  Pointer to the device handle
/// @param fullscale Pointer to store the full scale value
/// @return Operation result
lis3mdltr_status_t lis3mdltr_get_fullscale(lis3mdltr_handle_t *dev_handle, lis3mdltr_fullscale_t *fullscale);


/// @brief Get the current data rate of the LIS3MDLTR sensor
/// @param dev_handle  Pointer to the device handle
/// @param datarate Pointer to store the data rate value
/// @return Operation result
lis3mdltr_status_t lis3mdltr_get_datarate(lis3mdltr_handle_t *dev_handle, lis3mdltr_datarate_t *datarate);

/// @brief Set the data rate of the LIS3MDLTR sensor
/// @param dev_handle  Pointer to the device handle
/// @param datarate The desired data rate
/// @return Operation result
lis3mdltr_status_t lis3mdltr_set_datarate(lis3mdltr_handle_t *dev_handle, lis3mdltr_datarate_t datarate);


/// @brief Enable the interrupt for the LIS3MDLTR sensor
/// @param dev_handle  Pointer to the device handle
/// @return Operation result
lis3mdltr_status_t enable_lis3mdltr_int(lis3mdltr_handle_t *dev_handle);

/// @brief Disable the interrupt for the LIS3MDLTR sensor
/// @param dev_handle  Pointer to the device handle
/// @return Operation result
lis3mdltr_status_t disable_lis3mdltr_int(lis3mdltr_handle_t *dev_handle);


/// @brief Read the value of a specific axis from the LIS3MDLTR sensor
/// @param dev_handle  Pointer to the device handle
/// @param axis The axis to read
/// @param value Pointer to store the read value
/// @return Operation result
lis3mdltr_status_t lis3mdltr_read_axis(lis3mdltr_handle_t *dev_handle, lis3mdltr_axis_t axis, int16_t *value);


#endif // LIS3MDLTR_DRIVER_H