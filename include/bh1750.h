// HEAD OF FILE //

#ifndef BH1750_H
#define BH1750_H

/**
 * This file declares methods to interact with the BH1750FVI IC as detailed by
 * the Datasheet: http://www.elechouse.com/elechouse/images/product/Digital%20light%20Sensor/bh1750fvi-e.pdf
 * 
 */

#include <fcntl.h>

#include "openi2c.h"

class BH1750 {

	private:
		int i2c_fd;
		uint8_t i2c_addr;

	public:
		enum Mode : unsigned char {
			// -- Resolution 1 lx, measurement time 120 ms (max. 180 ms)
			CONTINUOUSLY_H_RES_MODE = 0x10,

			// -- Resolution 0.5 lx, measurement time 120 ms (max. 180 ms)
			CONTINUOUSLY_H_RES_MODE_2 = 0x11,
			
			// -- Resoltuion 4 lx, measurement time 16 ms (max. 24 ms)
			CONTINUOUSLY_L_RES_MODE = 0x13,

			// -- Resolution 1 lx, measurement time 120 ms (max. 180 ms)
			ONETIME_H_RES_MODE = 0x20,

			// -- Resolution 0.5 lx, measurement time 120 ms (max. 180 ms)
			ONETIME_H_RES_MODE_2 = 0x21,

			// -- Resoltuion 4 lx, measurement time 16 ms (max. 24 ms)
			ONETIME_L_RES_MODE = 0x23
		};

		// -- Constructor : Sets up default values
		BH1750(uint8_t addr = 0x23) : i2c_addr(addr), i2c_fd(-1) {}
		
		// -- Destructor : Close I2C bus file
		~BH1750() {
			if (i2c_fd >= 0) close(i2c_fd);
		}

		// -- Output specifier
		const char* bhout = "BH1750: ";

		// -- Method : Initializes I2C sensor
		bool begin(int adapter = 1, int debug = 0);
		// -- Method : Writes instruction to sensor as specified in datasheet
		bool writeToSensor(Mode mode, int debug = 0);
		// -- Method : Reads light level from sensor
		float readLuxFromSensor(int debug = 0);
};
#endif

// BOTTOM OF FILE //
