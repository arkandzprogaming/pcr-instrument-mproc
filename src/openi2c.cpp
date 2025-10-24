// HEAD OF FILE //

#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <string>

#include <linux/i2c-dev.h>
#include <i2c/smbus.h> // Unused as long as smbus protocol is not performed
#include <sys/ioctl.h>

#include "openi2c.h"

using std::cout;
using std::cerr;
using std::endl;

/**
 * Method : Opens I2C device through file descriptor
 * @param <int> adapter I2C adapter found in /sys/class/i2c-dev/ 
 * @param <int> debug 1 for debug, 0 for no debug
 *
 */
int I2CDEV::openI2CDevice (int adapter, int debug) {

	int file;
	char filename[16];

	snprintf(filename, 15, "/dev/i2c-%d", adapter);
	file = open(filename, O_RDWR);
	if (file < 0) {
		cerr << i2cout << "I2C bus " << filename << " does not exist. Try look into /sys/class/i2c-dev/" << endl;
	} else {
			if (debug == 2) cout << i2cout << "I2C bus successfully opened on /dev/i2c-" << std::dec << adapter << endl;
	}

	return file;
}

/**
 * Method : Makes bus connection with addressed neighboring device
 * @param <int> fd File descriptor opened by method I2CDEV::openI2CDevice
 * @param <uint8_t> addr 7-bit I2C address 
 * @param <int> debug 1 for debug, 0 for no debug
 *
 */
bool I2CDEV::makeConnection (int fd, uint8_t addr, int debug) {

	int done = ioctl(fd, I2C_SLAVE, addr);
	if (done < 0) {
		cerr << i2cout << "Failed to assume bus connection with device 0x" << std::hex << addr << endl;
	} else {
		if (debug == 2) cout << i2cout << "Bus connection is made" << endl;
	}

	return (done >= 0) ? true : false;
}

// BOTTOM OF FILE //
