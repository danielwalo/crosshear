#pragma once
#include <string>
#include <opencv2/imgproc.hpp>
#include <opencv2/features2d.hpp>
#include <opencv2/videoio.hpp>
#ifndef MODIMGPROCESS_H_
#define MODIMGPROCESS_H_
using namespace cv;
using namespace std;

struct ImageProcessing {
	class Target {
		public:
			bool exists;
			float x;
			float y;
	};
	static VideoCapture captureDevice;
	static void loadVideo(string filename);
	static Target getTarget(Mat frame);
};

#endif
