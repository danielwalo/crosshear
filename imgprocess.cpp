#include "imgprocess.h"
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

Mat frame_crop, frame_hsv, frame_threshold;

VideoCapture ImageProcessing::captureDevice;
SimpleBlobDetector::Params params;
Ptr<SimpleBlobDetector> detector;
vector<KeyPoint> keypoints;

float getGridPoint(float point, int ratio) {
	float newPoint = point-(ratio/2);
	if (newPoint) return newPoint / (ratio/2);
	else return 0;
}

void ImageProcessing::loadVideo(string filename) {
	ImageProcessing::captureDevice.open(filename);
}

ImageProcessing::Target ImageProcessing::getTarget(Mat frame) {
	params.filterByColor = true;
	params.blobColor = 255;
	params.filterByArea = false;
	params.filterByArea = false;
	params.filterByCircularity = false;
	params.filterByConvexity = false;
	params.filterByInertia = false;
	detector = SimpleBlobDetector::create(params);

	frame_crop = frame(
		Range(
			(frame.size().height / 2) - 200,
			(frame.size().height / 2) + 200
		),
		Range(
			(frame.size().width / 2) - 200,
			(frame.size().width / 2) + 200
		)
	);
	cvtColor(frame_crop, frame_hsv, COLOR_BGR2HSV);
	inRange(frame_hsv, Scalar(low_h, low_s, low_v), Scalar(high_h, high_s, high_v), frame_threshold);
	detector->detect(frame_threshold, keypoints);

	ImageProcessing::Target retvalue;
	if (keypoints.size()) {
		retvalue.exists = true;
		retvalue.x = getGridPoint(keypoints[0].pt.x, frame_crop.size().width);
		retvalue.y = getGridPoint(keypoints[0].pt.y, frame_crop.size().height);
	}
	else {
		retvalue.exists = false;
		retvalue.x = -1;
		retvalue.y = -1;
	}
	return retvalue;
}