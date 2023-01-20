#include <opencv2/core.hpp>
#include <opencv2/features2d.hpp>
#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
#include "opencv2/videoio.hpp"
#include <iostream>
#include <string>
using namespace cv;
using namespace std;

/*
* HSV values for Scatt red dot:
* h: 0-128, s: 255-255, v: 128-196
*/

int low_h = 0,
	high_h = 128,
	low_s = 255,
	high_s = 255,
	low_v = 128,
	high_v = 196;

Mat frame, frame_crop, frame_hsv, frame_threshold, frame_detected;

int frame_width, frame_height;

SimpleBlobDetector::Params params;
Ptr<SimpleBlobDetector> detector;
vector<KeyPoint> keypoints;

int main() {
	params.filterByColor = true;
	params.blobColor = 255;
	params.filterByArea = false;
	params.filterByArea = false;
	params.filterByCircularity = false;
	params.filterByConvexity = false;
	params.filterByInertia = false;
	detector = SimpleBlobDetector::create(params);
	
	VideoCapture cap("C:/Users/danie/source/repos/crosshear/data/sample.mp4");
	
	cap >> frame;
	frame_height = frame.size().height;
	frame_width = frame.size().width;
	for (;;) {
		cap >> frame;
		frame_crop = frame(
			Range(
				(frame_height / 2) - 200,
				(frame_height / 2) + 200
			),
			Range(
				(frame_width / 2) - 200,
				(frame_width / 2) + 200
			)
		);
		cvtColor(frame_crop, frame_hsv, COLOR_BGR2HSV);
		inRange(frame_hsv, Scalar(low_h, low_s, low_v), Scalar(high_h, high_s, high_v), frame_threshold);
		detector->detect(frame_threshold, keypoints);
		
		if (keypoints.size()) {
			cout << keypoints[0].pt.x << " x " << keypoints[0].pt.y << endl;
		}
		waitKey(1000 / 30);
	}
	return 0;
}