#include "OpticalCommunication.h"
#include <iostream>
#include <cmath>

namespace BinaryProtocol//二进制
{
    cv::Scalar encode(int msg)
    {
        if (msg != 0 && msg != 1)
        {
            std::cerr << "Binary Protocol: message must be 0 or 1" << std::endl;
            return cv::Scalar(0, 0, 0);
        }
        return (msg == 1) ? cv::Scalar(0, 0, 0) : cv::Scalar(255, 255, 255);
    }

    int decode(cv::Scalar color)
    {
        double brightness = (color[0] + color[1] + color[2]) / 3.0;
        return (brightness < 128) ? 1 : 0;
    }
}

namespace OctalProtocol//八进制
{
    cv::Scalar getOctalColor(int value)
    {
        switch (value)
        {
            case 0: return cv::Scalar(0, 0, 0);
            case 1: return cv::Scalar(255, 255, 255);
            case 2: return cv::Scalar(0, 0, 255);
            case 3: return cv::Scalar(255, 0, 0);
            case 4: return cv::Scalar(0, 255, 0);
            case 5: return cv::Scalar(255, 0, 255);
            case 6: return cv::Scalar(0, 255, 255);
            case 7: return cv::Scalar(255, 255, 0);
            default:
                std::cerr << "Octal Protocol: message must be 0-7" << std::endl;
                return cv::Scalar(0, 0, 0);
        }
    }

    int closestValue(cv::Scalar color)
    {
        double minDist = 1e10;
        int closest = 0;
        for (int i = 0; i <= 7; i++)
        {
            cv::Scalar target = getOctalColor(i);
            double dist = std::sqrt(
                std::pow(color[0] - target[0], 2) +
                std::pow(color[1] - target[1], 2) +
                std::pow(color[2] - target[2], 2)
            );
            if (dist < minDist)
            {
                minDist = dist;
                closest = i;
            }
        }
        return closest;
    }

    cv::Scalar encode(int msg)
    {
        if (msg < 0 || msg > 7)
        {
            std::cerr << "Octal Protocol: message must be 0-7" << std::endl;
            return cv::Scalar(0, 0, 0);
        }
        return getOctalColor(msg);
    }

    int decode(cv::Scalar color)
    {
        return closestValue(color);
    }
}

bool send(int msg, const std::string& protocol, const std::string& sendPath)
{
    cv::Scalar color;
    if (protocol == "binary")
    {
        color = BinaryProtocol::encode(msg);
    }
    else
    {
        color = OctalProtocol::encode(msg);
    }

    cv::Mat image(100, 100, CV_8UC3, color);
    bool success = cv::imwrite(sendPath, image);

    std::cout << "Send: message=" << msg
              << ", color=(" << color[0] << "," << color[1] << "," << color[2] << ")"
              << ", saved to " << sendPath << std::endl;

    return success;
}

std::string getColorName(int msg, const std::string& protocol)
{
    if (protocol == "binary")
    {
        return (msg == 1) ? "Black" : "White";
    }
    else
    {
        const char* names[] = {"Black", "White", "Red", "Blue", "Green", "Purple", "Yellow", "Cyan"};
        return names[msg];
    }
}

int receive(const std::string& protocol, const std::string& receivePath)
{
    cv::Mat image = cv::imread(receivePath);

    if (image.empty())
    {
        std::cerr << "Failed to load image: " << receivePath << std::endl;
        return -1;
    }

    cv::Scalar pixel = image.at<cv::Vec3b>(image.rows / 2, image.cols / 2);

    int msg;
    if (protocol == "binary")
    {
        msg = BinaryProtocol::decode(cv::Scalar(pixel[0], pixel[1], pixel[2]));
    }
    else
    {
        msg = OctalProtocol::decode(cv::Scalar(pixel[0], pixel[1], pixel[2]));
    }

    std::string colorName = getColorName(msg, protocol);
    std::cout << "Received color (B,G,R): (" << pixel[0] << ", " << pixel[1] << ", " << pixel[2] << ") - " << colorName << std::endl;
    std::cout << "Decoded message: " << msg << std::endl;

    return msg;
}
