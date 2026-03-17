#ifndef OPTICAL_COMMUNICATION_H
#define OPTICAL_COMMUNICATION_H

#include <opencv2/opencv.hpp>
#include <string>

namespace BinaryProtocol
{
    cv::Scalar encode(int msg);
    int decode(cv::Scalar color);
}

namespace OctalProtocol
{
    cv::Scalar encode(int msg);
    int decode(cv::Scalar color);
    cv::Scalar getOctalColor(int value);
    int closestValue(cv::Scalar color);
}

std::string getColorName(int msg, const std::string& protocol);
bool send(int msg, const std::string& protocol, const std::string& sendPath);
int receive(const std::string& protocol, const std::string& receivePath);

#endif
