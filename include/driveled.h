// HEAD OF FILE //

#ifndef DRIVELED_H
#define DRIVELED_H

class LED {

	public:
		void blinkLed(const int pinLED, int onTime = 1500, int offTime = 5000);

		const char* ledout = "LED: ";

};

#endif

// BOTTOM OF FILE //
