#include <iostream>
#include <opencv2/highgui.hpp>
#include "imgprocess.h"
#include <opencv2/videoio.hpp>
using namespace std;
using namespace cv;

ImageProcessing::Target target;

int main() {
	Mat frame;
	VideoCapture cap("C:/Users/danie/source/repos/crosshear/data/sample.mp4");
	
	for (;;) {
		cap >> frame;
		target = ImageProcessing::getTarget(frame);
		if (target.exists) cout << target.x << " x " << target.y << endl;
		char c = (char)waitKey(1000 / 30);
		if (c == 27) break;
	}
	return 0;
}