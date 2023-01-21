#pragma once
#include <opencv2/imgproc.hpp>
#include <opencv2/features2d.hpp>
#ifndef MODIMGPROCESS_H_
#define MODIMGPROCESS_H_
using namespace cv;

struct ImageProcessing {
	class Target {
		public:
			bool exists;
			float x;
			float y;
	};
	static Target getTarget(Mat frame);
};

#endif
