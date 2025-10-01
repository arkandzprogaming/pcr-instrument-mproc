// HEAD OF FILE //

#ifndef OPENI2C_H
#define OPENI2C_H


/**
 * This file declares methods to open I2C busses defined in the convenient file descriptor
 * using IOCTL.
 * 
 */

class I2CDEV {

public:
	// -- Method : Opens I2C device through file descriptor
	int openI2CDevice(int adapter, int debug);
	// -- Method : Makes bus connection with addressed slave device
	bool makeConnection(int fd, uint8_t addr, int debug);

	// -- Output specifier
	const char* i2cout = "I2CDEV: ";

};

#endif

// BOTTOM OF FILE //
