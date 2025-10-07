#include <opencv4/opencv2/opencv.hpp>
#include <iostream>


const std::string characters = "$@B%8&WM#*oahkbdpqwmZ0OQLCJUYXzcvunxrjft/|()1{}[]?-_+~<>i!lI;:,\"^`'. ";
const int res_width = 240;
const int res_height = 120;

const int wait = 30;

std::string print_col(unsigned char r, unsigned char g, unsigned char b)
{
  return "\x1b[38;2;" + std::to_string(r)+";" + std::to_string(g)+";" + std::to_string(b)+";m";
}

int main(int argc, char *argv[])
{
  cv::VideoCapture video(0);
  if (argc > 1)
  {
    video.open(argv[1]);
  }

  if (!video.isOpened())
  {
    std::cerr << "Could not open camera" << std::endl;
    return -1;
  }

  cv::Mat frame;
  video >> frame;
  

  std::string output = "";
  while (1)
  {
  video >> frame;
  if (frame.empty())
  {
    std::cerr << "Frame empty" << std::endl;
    return -1;
  }

  cv::Mat gray;
  cv::Mat resized;

  cv::resize(frame, resized, cv::Size(res_width, res_height));
  cv::GaussianBlur(resized, gray, cv::Size(5,5), 1.5);
  output = "";
  output += "\033[2J\033[H";
  
  for (int y = 0; y < res_height; y++)
  {
    for (int x = 0; x < res_width; x++)
    {
      cv::Vec3b color = gray.at<cv::Vec3b>(y, x);
      unsigned char raw_bright = (color[0] + color[1] + color[2]) / 3;
      float normal = 1-(raw_bright / 255.0f);
      output += print_col(color[2], color[1], color[1]) + characters[(int)(normal * (characters.size() - 1))] + "\033[0m";
    }
    output += "\n";
  }

  std::cout << output << std::flush;


  if (cv::waitKey(wait) == 'q')
  {
    break;
  }
  }
}
