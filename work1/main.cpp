#include "OpticalCommunication.h"
#include <iostream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

void cleanupFiles()
{
    try
    {
        if (fs::exists("send"))
        {
            for (auto& p : fs::directory_iterator("send"))
            {
                if (p.is_regular_file())
                    fs::remove(p.path());
            }
        }
        if (fs::exists("receive"))
        {
            for (auto& p : fs::directory_iterator("receive"))
            {
                if (p.is_regular_file())
                    fs::remove(p.path());
            }
        }
        std::cout << "Files cleaned up." << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Cleanup failed: " << e.what() << std::endl;
    }
}

void runCommunication()
{
    std::cout << "\nSelect Protocol:" << std::endl;
    std::cout << "  1. Binary Protocol (Black=1, White=0)" << std::endl;
    std::cout << "  2. Octal Protocol (0-7: Black,White,Red,Blue,Green,Purple,Yellow,Cyan)" << std::endl;
    std::cout << "\nEnter choice (1 or 2): ";

    int choice;
    std::cin >> choice;

    std::string protocol = (choice == 1) ? "binary" : "octal";

    std::cout << "\nEnter message to send (";
    if (choice == 1)
        std::cout << "0 or 1): ";
    else
        std::cout << "0-7): ";

    int msg;
    std::cin >> msg;

    std::cout << "\n--- Sending ---" << std::endl;
    send(msg, protocol, "send/image.png");
    std::cout << "Image saved to send/image.png" << std::endl;

    std::cout << "\nPlease copy send/image.png to receive/image.png" << std::endl;
    std::cout << "Press Enter when ready..." << std::endl;
    std::cin.ignore();
    std::cin.get();

    std::cout << "\n--- Receiving ---" << std::endl;
    int received = receive(protocol, "receive/image.png");

    std::cout << "\n--- Result ---" << std::endl;
    std::cout << "Sent:     " << msg << std::endl;
    std::cout << "Received: " << received << std::endl;
    std::cout << "Status:   " << (msg == received ? "SUCCESS" : "FAIL") << std::endl;

    std::cout << "\n--- Cleanup ---" << std::endl;
    cleanupFiles();
}

int main(int argc, char* argv[])
{
    std::cout << "========================================" << std::endl;
    std::cout << "   Optical Communication Simulator" << std::endl;
    std::cout << "========================================" << std::endl;

    while (true)
    {
        runCommunication();

        std::cout << "\n========================================" << std::endl;
        std::cout << "  1. Exit" << std::endl;
        std::cout << "  2. Restart" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "Enter choice (1 or 2): ";

        int choice;
        std::cin >> choice;

        if (choice == 1)
        {
            std::cout << "Program exited." << std::endl;
            break;
        }
    }

    return 0;
}
