

#ifndef LIS3MDLTR_DRIVER_H
#define LIS3MDLTR_DRIVER_H

#include <stdint.h>


typedef enum {

    LIS3MDLTR_OK = 0,
    LIS3MDLTR_ERROR = 1

} lis3mdltr_status_t;


typedef enum {

    e4G = 0,
    e8G = 1,
    e12G = 2,
    e16G = 3,

    MAX_SCALE
} lis3mdltr_fullscale_t;

typedef enum {

    e0_625 = 0,
    e1_25 = 1,
    e2_5 = 2,
    e5_0 = 3,
    e10_0 = 4,
    e20_0 = 5,
    e40_0 = 6,
    e80_0 = 7,
    e155_0 = 8,
    e300_0 = 9,
    e560_0 = 10,
    e1000_0 = 11,

    MAX_DATARATE
} lis3mdltr_datarate_t;

typedef enum {

    eAxis_X = 0,
    eAxis_Y = 1,
    eAxis_Z = 2,

    MAX_AXIS
} lis3mdltr_axis_t;


/// @brief Get the current full scale of the LIS3MDLTR sensor
/// @param op_result Pointer to store the operation result
/// @return The current full scale
lis3mdltr_status_t lis3mdltr_get_fullscale(lis3mdltr_fullscale_t *fullscale);


/// @brief Get the current data rate of the LIS3MDLTR sensor
/// @param op_result Pointer to store the operation result
/// @return The current data rate
lis3mdltr_status_t lis3mdltr_get_datarate(lis3mdltr_datarate_t *datarate);

/// @brief Set the data rate of the LIS3MDLTR sensor
/// @param datarate The desired data rate
/// @return Operation result
lis3mdltr_status_t lis3mdltr_set_datarate(lis3mdltr_datarate_t datarate);


/// @brief Enable the interrupt for the LIS3MDLTR sensor
/// @return Operation result
lis3mdltr_status_t enable_lis3mdltr_int(void);

/// @brief Disable the interrupt for the LIS3MDLTR sensor
/// @return Operation result
lis3mdltr_status_t disable_lis3mdltr_int(void);


/// @brief Read the value of a specific axis from the LIS3MDLTR sensor
/// @param axis The axis to read
/// @param value Pointer to store the read value
/// @return Operation result
lis3mdltr_status_t lis3mdltr_read_axis(lis3mdltr_axis_t axis, int16_t *value);


#endif // LIS3MDLTR_DRIVER_H