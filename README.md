# AAC-Clydespace Avionics Software Challenge
You are given the LIS3MDLTR 3-Axis Magnetometer sensor. The data sheet is
located at `doc/lism3mdl.pdf`

## Task Description
You must use the C API defined in `i2c.h` to operate on an I2C bus.

We provide example stub implementations of this API in `i2c.c`. You are free to
extend the provided stub functions for the API.

Please write a device driver that implements the following API:
- Get the full-scale configuration
- Get and set the output data rate
- Enable or disable the interrupt pin
- Read the output data of a specified axis

## Development
You are provided this minimal repository, `aac-code-challenge`, please perform
your work on branch `<candidate_name>`

Documentation can be found in `aac-code-challenge/doc`

Once complete, please repackage and email back this repo to your interviewers

## Scope
You shouldn't need to spend more than a couple of hours on the task.

This is not a closed book assessment.

## Extra Thoughts
If you have time, answer the following questions:

- What changes you would make to this interfaces for use in an RTOS
environment?

For use in an RTOS environment I would
1. add to the driver functions to read and write the interrupt controlling registers 
2. add to the driver a function to read the status register
3. connect the interrupt pin (7) and the DRDY pin (8) of the sensor to either 1 (shared) or 2 INPUTs of my controller and have it trigger an interrupt routine that awakes a task which reads the interrupt register (INT_SRC 0x31) and/or the data ready register and then selects what to do.


- How might the I2C API be improved

Assuming the controller has a lower level API that operates on the SCL and SDA lines to implement the I2C protocol, capable of single and multi-byte reads and writes as hinted by the printf messages (otherwise the length of packet is useless), the I2C API can be improved by returning a "STATUS_ERROR" result in case of errors during the I2C transaction.

