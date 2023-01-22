#include <chrono>
#include <thread>
#include <iostream>
#include <AL/al.h>
#include <AL/alc.h>
#include "imgprocess.h"
using namespace std;
using namespace cv;

ImageProcessing::Target target;
Mat frame;

int temp() {
	ImageProcessing::loadVideo("C:/Users/danie/source/repos/crosshear/data/sample.mp4");
	for (;;) {
		ImageProcessing::captureDevice >> frame;
		target = ImageProcessing::getTarget(frame);
		if (target.exists) cout << target.x << " x " << target.y << endl;
		this_thread::sleep_for(chrono::milliseconds(1000 / 30));
	}
	return 0;
}