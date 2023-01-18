#include <iostream>
#include <string>
#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
using namespace cv;
using namespace std;

const string filename = "C:/Users/danie/source/repos/crosshear/data/sample.mp4";

int camera()
{
    VideoCapture video(filename);
    if (!video.isOpened()) {
        cout << "Could not open " + filename;
        return -1;
    }
    Mat frame;
    namedWindow("Video display", WINDOW_AUTOSIZE);
    for (;;) {
        video >> frame;
        imshow("Video display", frame);
        char c = (char)waitKey((int)(1000 / 30));
        if (c == 27) break;
    }
    return 0;
}