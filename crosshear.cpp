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
Ptr<FeatureDetector> detector;
vector<KeyPoint> keypoints;

int main() {
	params.blobColor = 255;
	detector = SimpleBlobDetector::create(params);
	frame = imread("C:/Users/danie/source/repos/crosshear/data/sample.png");
	frame_height = frame.size().height;
	frame_width = frame.size().width;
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
	return 0;
}