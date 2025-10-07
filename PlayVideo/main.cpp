#include <opencv4/opencv2/opencv.hpp>
#include <iostream>


int main(int argc, char *argv[]) {

  cv::VideoCapture video(argv[1]);
  cv::Mat frame;
  cv::Mat resized;
  cv::Mat blurred;

  int wait =  1000 / (double)video.get(cv::CAP_PROP_FPS);

  while (cv::waitKey(wait) != 'q') {
    video >> frame;
    cv::resize(frame, resized, cv::Size(540, 960));
    cv::GaussianBlur(resized, blurred, cv::Size(11,11), 1.5);
    imshow("t", blurred);
  }

  video.release();
  frame.release();
  return 0;
}
