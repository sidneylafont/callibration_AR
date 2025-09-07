/*
Sidney La Fontaine
main function for harris corner detection
*/

#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include "util.h"

using namespace cv;
using namespace std;

/*
program to detect and visualize harris corners
*/
int main(int argc, char *argv[]) {
        cv::VideoCapture *capdev;

        // open the video device
        capdev = new cv::VideoCapture(0);
        if( !capdev->isOpened() ) {
                printf("Unable to open video device\n");
                return(-1);
        }

        // get some properties of the image
        cv::Size refS( (int) capdev->get(cv::CAP_PROP_FRAME_WIDTH ),
                        (int) capdev->get(cv::CAP_PROP_FRAME_HEIGHT));
        printf("Expected size: %d %d\n", refS.width, refS.height);

        namedWindow("video", 0); 
        Mat frame;
        Mat gray_img;
        bool detect_harris_corner = false;

        for(;;) {
            *capdev >> frame; // get a new frame from the camera, treat as a stream
            if( frame.empty() ) {
                printf("frame is empty\n");
                break;
            }
                
            // see if there is a waiting keystroke
            char key = cv::waitKey(10);

            // quit if user pressed 'q'
            if (key == 'q') {
                break;
            }
            // display harrist corners if user pressed 'h'
            if (key == 'h') {
                detect_harris_corner = true;
            }

            //detecting and showing harris corners
            if (detect_harris_corner) {
                //converting frame to grayscale
                cvtColor(frame, gray_img, COLOR_BGR2GRAY);

                //creating destination image
                Mat dst = Mat::zeros(gray_img.size(), CV_32FC1);

                //detecting harris corners
                cornerHarris(gray_img, dst, 2, 3, 0.04);

                //normalizing and scaling
                Mat normalized_dst;
                Mat scaled_dst;
                normalize(dst, normalized_dst, 0, 255, NORM_MINMAX, CV_32FC1, Mat());
                convertScaleAbs(normalized_dst, scaled_dst);

                //displaying the harris corners
                for (int i = 0; i < normalized_dst.rows; i++) {
                    for (int j = 0; j < normalized_dst.cols; j++) {
                        if ((int) normalized_dst.at<float>(i, j) > 150) {
                            circle(frame, Point(j, i), 5, Scalar(0), 2);
                        }
                    }
                }
            } 
            //showing normal video output
                imshow("video", frame);
        }


        delete capdev;
        return(0);
}