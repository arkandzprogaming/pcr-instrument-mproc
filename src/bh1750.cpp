// HEAD OF FILE //

#include <iostream>
#include <unistd.h>
#include <linux/i2c-dev.h>

#include "bh1750.h"
#include "openi2c.h"

using std::cout;
using std::cerr;
using std::endl;

I2CDEV openiic;

// -- Constructor : Sets up default values
BH1750::BH1750(uint8_t addr) : i2c_addr(addr), i2c_fd(-1) {}

// -- Destructor : Close I2C bus file
BH1750::~BH1750() {
    cout << bhout << "Destructor called" << endl;
	if (i2c_fd >= 0) close(i2c_fd);
}

/**
 * Method : Initializes I2C sensor
 * @param <int> adapter I2C adapter found in /sys/class/i2c-dev/ 
 * @param <int> debug 1 for debug, 0 for no debug
 *
 */
bool BH1750::begin (int adapter, int debug) {

	// -- i2c_fd is a private member of BH1750
	i2c_fd = openiic.openI2CDevice(adapter, debug);
	if (i2c_fd < 0) return false; 
	else {
		bool connected = openiic.makeConnection(i2c_fd, i2c_addr, debug);
		if (connected) return true;
		else return false;
	}
}

/**
 * Method : Writes instruction to sensor as specified in datasheet
 * @param <Mode> mode Sensor mode instrcution specified in datasheet
 * @param <int> debug 1 for debug, 0 for no debug
 *
 */
bool BH1750::writeToSensor (Mode mode, int debug) {
	
	int writer;	
	int fd = i2c_fd;
	unsigned char modechar = static_cast<unsigned char>(mode);
	int length = 1;

	writer = write(fd, &modechar, length);
	if (debug == 1) {
		if (writer < 0) cerr << bhout << "Failed writing through bus. Device might not be stationed here" << endl;
		else if (writer != 1) cerr << bhout << "Short write to sensor" << endl;
		else cout << bhout << "Instruction written successfully" << endl;
	}
	
	return (writer == 1) ? true : false;
}

/**
 * Method : Reads light level from sensor
 * @param <int> debug 1 for debug, 0 for no debug
 * [WARNING] Currently supports only ONETIME_* modes
 *
 */
float BH1750::readLuxFromSensor (int debug) {

	int length = 2;
	int fd = i2c_fd;
	unsigned char sensordata[length];

	// -- We expect 16-bit data from sensor
	if (read(fd, sensordata, length) != length) {	 
		cerr << bhout << "Failed reading from device. Device might not be stationed here" << endl;
	}

	/**
	 * Data from sensor includes:
	 * High Byte [15:8]
	 * Low Byte [7:0]
	 *
	 * Formula from datasheet:
	 * lux = (High Byte | Low Byte) / 1.2
	 *
	 */
	uint16_t raw = (sensordata[0] << 8) | sensordata[1];
	float lux = raw / 1.2;

	if (debug == 1) {
		cout << bhout << "sensordata[0] = " << static_cast<int>(sensordata[0]) << endl;
		cout << bhout << "sensordata[1] = " << static_cast<int>(sensordata[1]) << endl;
        cout << bhout << "(Low Byte | High Byte) = " << raw << endl;
	}
	cout << bhout << "Light detected: " << lux << " lx" << endl;

	return lux;
}

// BOTTOM OF FILE //
