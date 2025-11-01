//
// Created by   bar cohen on 01/11/2025.
//

#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    cv::VideoCapture cap(1, cv::CAP_AVFOUNDATION);
    if (!cap.isOpened()) {
        std::cerr << "Failed to open default camera.\n";
        return 1;
    }
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 720);

    cv::Mat frame;
    const std::string win = "OpenCV Camera Demo (press 'q' to quit)";
    cv::namedWindow(win, cv::WINDOW_AUTOSIZE);

    while (true) {
        if (!cap.read(frame) || frame.empty()) {
            std::cerr << "Failed to grab frame.\n";
            break;
        }
        cv::putText(frame, "OpenCV on macOS (CLion)", {30,50},
                    cv::FONT_HERSHEY_SIMPLEX, 1.0, {0,255,0}, 2);
        cv::imshow(win, frame);
        char c = (char)cv::waitKey(1);
        if (c=='q' || c=='Q') break;
    }
    return 0;
}
