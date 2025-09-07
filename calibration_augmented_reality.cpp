/*
Sidney La Fontaine
main function for calibration and augmented reality
*/

#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include "util.h"

using namespace cv;
using namespace std;


/*
program to:
extract corners from checkerboard
save calibration images
calibrate camera
calculate distance of camera
project corners onto checkerboard
project 3d word "HI" onto checkerboard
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

        cv::namedWindow("corners", 2); 
        cv::Mat frame;

        // size of the checkerboard
        Size board_size(9, 6);
        // vector of corners
        vector<Point2f> corner_set;
        // initializing vectors to save corner information
        vector<Vec3f> point_set;
        for (int i = 0; i > -6; i--) {
            for (int j = 0; j < 9; j++) {
                point_set.push_back(Vec3f(j, i, 0));
            }
        }

	    vector<vector<Vec3f>> point_list;
	    vector<vector<Point2f>> corner_list;

        //csv used to save calibration information
        string csv_name = "data.csv";
        char* csv_file = &csv_name[0];

        // mode of program infomation
        bool calibrated = false;
        bool pos_found = false;
        bool display_edge_points = false;
        bool display_obj_plus = false;
        bool display_obj_hi = false;
        bool display_obj_pyramid = false;

        // calculating camera position data
        Mat camera_matrix_from_csv;
        Mat distortion_coef_from_csv;
        Mat rotation_PNP;
        Mat translation_PNP;

        //reading camera and distortion matrices
        if (calibrated) {
            double camera_matrix_2D_from_csv[3][3];
            double distortion_coef_2D_from_csv[1][5];
            vector<vector<float>> parameters_from_csv;

            //reading data from csv
            read_image_data_csv(csv_file, parameters_from_csv, 0);
            int x = 0;
            while (x < parameters_from_csv[0].size()) {
                for (int i = 0; i < 3; i++) {
                    for (int j = 0; j < 3; j++) {
                        camera_matrix_2D_from_csv[i][j] = parameters_from_csv[0][x];
                        x++;
                    }
                }
            }

            int y = 0;
            while (y < parameters_from_csv[1].size()) {
                for (int i = 0; i < 1; i++) {
                    for (int j = 0; j < 5; j++) {
                        distortion_coef_2D_from_csv[i][j] = parameters_from_csv[1][y];
                        y++;
                    }
                }
            }

            //saving camera matrix and distortion coeffiecents in right datatype
            camera_matrix_from_csv = Mat(3, 3, CV_64FC1, &camera_matrix_2D_from_csv);
            distortion_coef_from_csv = Mat(1, 5, CV_64FC1, &distortion_coef_2D_from_csv);
        }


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

            //detect and extract checkerboard corners
            Mat corner_frame = frame.clone();
            detect_extract_corners(frame, corner_frame, board_size, corner_set);

            //displaying corner points
            if (display_edge_points) {

                //using solvePNP to get rotation and translation matrices
                solvePnP(point_set, corner_set, camera_matrix_from_csv, distortion_coef_from_csv, rotation_PNP, translation_PNP);

                //creating points vector to project into
                vector<Vec3f> board_edges;
                board_edges.push_back(Vec3f(-1, 1, 0));
                board_edges.push_back(Vec3f(board_size.width, 1, 0));
                board_edges.push_back(Vec3f(-1, -1*board_size.height, 0));
                board_edges.push_back(Vec3f(board_size.width,-1*board_size.height, 0));

                //projecting points
                vector<Point2f> edge_points;
                projectPoints(board_edges, rotation_PNP, translation_PNP, camera_matrix_from_csv, distortion_coef_from_csv, edge_points);

                //drawing points
                for(int i=0; i<edge_points.size(); i++){
                    circle(corner_frame, edge_points[i], 7, Scalar(0,0,255), 3);
                }
            }

            //displaying virtual object (plus sign)
            if (display_obj_plus) {
                //using solvePNP to get rotation and translation matrices
                solvePnP(point_set, corner_set, camera_matrix_from_csv, distortion_coef_from_csv, rotation_PNP, translation_PNP);

                //creating points vector to project into
                vector<Vec3f> bottom;
                bottom.push_back(Vec3f(3, -2, 0));
                bottom.push_back(Vec3f(3, -3, 0));
                bottom.push_back(Vec3f(4, -2, 0));
                bottom.push_back(Vec3f(4, -3, 0));
                bottom.push_back(Vec3f(3, -2, 1));
                bottom.push_back(Vec3f(3, -3, 1));
                bottom.push_back(Vec3f(4, -2, 1));
                bottom.push_back(Vec3f(4, -3, 1));

                //projecting points
                vector<Point2f> draw_bottom;
                projectPoints(bottom, rotation_PNP, translation_PNP, camera_matrix_from_csv, distortion_coef_from_csv, draw_bottom);

                //drawing points
                for (int i = 0; i < draw_bottom.size(); i++) {
                    for (int j = 0; j < draw_bottom.size(); j++) {
                        line(corner_frame, draw_bottom[i], draw_bottom[j], Scalar(0, 0, 255), 2);
                    }
                }

                //creating points vector to project into
                vector<Vec3f> mid;
                mid.push_back(Vec3f(2, -2, 1));
                mid.push_back(Vec3f(2, -3, 1));
                mid.push_back(Vec3f(5, -2, 1));
                mid.push_back(Vec3f(5, -3, 1));
                mid.push_back(Vec3f(2, -2, 2));
                mid.push_back(Vec3f(2, -3, 2));
                mid.push_back(Vec3f(5, -2, 2));
                mid.push_back(Vec3f(5, -3, 2));

                //projecting points
                vector<Point2f> draw_mid;
                projectPoints(mid, rotation_PNP, translation_PNP, camera_matrix_from_csv, distortion_coef_from_csv, draw_mid);

                //drawing points
                for (int i = 0; i < draw_mid.size(); i++) {
                    for (int j = 0; j < draw_mid.size(); j++) {
                        line(corner_frame, draw_mid[i], draw_mid[j], Scalar(0, 0, 255), 2);
                    }
                }

                //creating points vector to project into
                vector<Vec3f> top;
                top.push_back(Vec3f(3, -2, 2));
                top.push_back(Vec3f(3, -3, 2));
                top.push_back(Vec3f(4, -2, 2));
                top.push_back(Vec3f(4, -3, 2));
                top.push_back(Vec3f(3, -2, 3));
                top.push_back(Vec3f(3, -3, 3));
                top.push_back(Vec3f(4, -2, 3));
                top.push_back(Vec3f(4, -3, 3));

                //projecting points
                vector<Point2f> draw_top;
                projectPoints(top, rotation_PNP, translation_PNP, camera_matrix_from_csv, distortion_coef_from_csv, draw_top);

                //drawing points
                for (int i = 0; i < draw_top.size(); i++) {
                    for (int j = 0; j < draw_top.size(); j++) {
                        line(corner_frame, draw_top[i], draw_top[j], Scalar(0, 0, 255), 2);
                    }
                }
            }

            //displaying virtual object (plus sign)
            if (display_obj_pyramid) {
                //using solvePNP to get rotation and translation matrices
                solvePnP(point_set, corner_set, camera_matrix_from_csv, distortion_coef_from_csv, rotation_PNP, translation_PNP);

                //creating points vector to project into
                vector<Vec3f> pyramid;
                pyramid.push_back(Vec3f(2, -2, 0));
                pyramid.push_back(Vec3f(2, -6, 0));
                pyramid.push_back(Vec3f(6, -2, 0));
                pyramid.push_back(Vec3f(6, -6, 0));
                pyramid.push_back(Vec3f(4, -4, 5));
                

                //projecting points
                vector<Point2f> draw_pyramid;
                projectPoints(pyramid, rotation_PNP, translation_PNP, camera_matrix_from_csv, distortion_coef_from_csv, draw_pyramid);

                //drawing points
                for (int i = 0; i < draw_pyramid.size(); i++) {
                    for (int j = 0; j < draw_pyramid.size(); j++) {
                        line(corner_frame, draw_pyramid[i], draw_pyramid[j], Scalar(0, 0, 255), 2);
                    }
                }
            }

            //displaying virtual object (3D word 'hi')
            if (display_obj_hi) {

                //using solvePNP to get rotation and translation matrices
                solvePnP(point_set, corner_set, camera_matrix_from_csv, distortion_coef_from_csv, rotation_PNP, translation_PNP);

                //creating points vector to project into
                vector<Vec3f> H_left;
                H_left.push_back(Vec3f(5, -2, 0));
                H_left.push_back(Vec3f(5, -3, 0));
                H_left.push_back(Vec3f(6, -2, 0));
                H_left.push_back(Vec3f(6, -3, 0));
                H_left.push_back(Vec3f(5, -2, 5));
                H_left.push_back(Vec3f(5, -3, 5));
                H_left.push_back(Vec3f(6, -2, 5));
                H_left.push_back(Vec3f(6, -3, 5));

                //projecting points
                vector<Point2f> draw_H_left;
                projectPoints(H_left, rotation_PNP, translation_PNP, camera_matrix_from_csv, distortion_coef_from_csv, draw_H_left);

                //drawing points
                for (int i = 0; i < draw_H_left.size(); i++) {
                    for (int j = 0; j < draw_H_left.size(); j++) {
                        line(corner_frame, draw_H_left[i], draw_H_left[j], Scalar(0, 0, 255), 2);
                    }
                }

                vector<Vec3f> H_mid;
                H_mid.push_back(Vec3f(4, -2, 2));
                H_mid.push_back(Vec3f(4, -3, 2));
                H_mid.push_back(Vec3f(5, -2, 2));
                H_mid.push_back(Vec3f(5, -3, 2));
                H_mid.push_back(Vec3f(4, -2, 3));
                H_mid.push_back(Vec3f(4, -3, 3));
                H_mid.push_back(Vec3f(5, -2, 3));
                H_mid.push_back(Vec3f(5, -3, 3));

                //projecting points
                vector<Point2f> draw_H_mid;
                projectPoints(H_mid, rotation_PNP, translation_PNP, camera_matrix_from_csv, distortion_coef_from_csv, draw_H_mid);

                //drawing points
                for (int i = 0; i < draw_H_mid.size(); i++) {
                    for (int j = 0; j < draw_H_mid.size(); j++) {
                        line(corner_frame, draw_H_mid[i], draw_H_mid[j], Scalar(0, 0, 255), 2);
                    }
                }

                //creating points vector to project into
                vector<Vec3f> H_right;
                H_right.push_back(Vec3f(3, -2, 0));
                H_right.push_back(Vec3f(3, -3, 0));
                H_right.push_back(Vec3f(4, -2, 0));
                H_right.push_back(Vec3f(4, -3, 0));
                H_right.push_back(Vec3f(3, -2, 5));
                H_right.push_back(Vec3f(3, -3, 5));
                H_right.push_back(Vec3f(4, -2, 5));
                H_right.push_back(Vec3f(4, -3, 5));

                //projecting points
                vector<Point2f> draw_H_right;
                projectPoints(H_right, rotation_PNP, translation_PNP, camera_matrix_from_csv, distortion_coef_from_csv, draw_H_right);

                //drawing points
                for (int i = 0; i < draw_H_right.size(); i++) {
                    for (int j = 0; j < draw_H_right.size(); j++) {
                        line(corner_frame, draw_H_right[i], draw_H_right[j], Scalar(0, 0, 255), 2);
                    }
                }

                //creating points vector to project into
                vector<Vec3f> I_base;
                I_base.push_back(Vec3f(1, -2, 0));
                I_base.push_back(Vec3f(1, -3, 0));
                I_base.push_back(Vec3f(2, -2, 0));
                I_base.push_back(Vec3f(2, -3, 0));
                I_base.push_back(Vec3f(1, -2, 3));
                I_base.push_back(Vec3f(1, -3, 3));
                I_base.push_back(Vec3f(2, -2, 3));
                I_base.push_back(Vec3f(2, -3, 3));

                //projecting points
                vector<Point2f> draw_I_base;
                projectPoints(I_base, rotation_PNP, translation_PNP, camera_matrix_from_csv, distortion_coef_from_csv, draw_I_base);

                //drawing points
                for (int i = 0; i < draw_I_base.size(); i++) {
                    for (int j = 0; j < draw_I_base.size(); j++) {
                        line(corner_frame, draw_I_base[i], draw_I_base[j], Scalar(0, 0, 255), 2);
                    }
                }

                //creating points vector to project into
                vector<Vec3f> I_top;
                I_top.push_back(Vec3f(1, -2, 4));
                I_top.push_back(Vec3f(1, -3, 4));
                I_top.push_back(Vec3f(2, -2, 4));
                I_top.push_back(Vec3f(2, -3, 4));
                I_top.push_back(Vec3f(1, -2, 5));
                I_top.push_back(Vec3f(1, -3, 5));
                I_top.push_back(Vec3f(2, -2, 5));
                I_top.push_back(Vec3f(2, -3, 5));

                //projecting points
                vector<Point2f> draw_I_top;
                projectPoints(I_top, rotation_PNP, translation_PNP, camera_matrix_from_csv, distortion_coef_from_csv, draw_I_top);

                //drawing points
                for (int i = 0; i < draw_I_top.size(); i++) {
                    for (int j = 0; j < draw_I_top.size(); j++) {
                        line(corner_frame, draw_I_top[i], draw_I_top[j], Scalar(0, 0, 255), 2);
                    }
                }

            }

            //displaying frame with corners detected
            imshow("corners", corner_frame);

            //saving corners
            if (key == 's') {
                save_corners(point_set, point_list, corner_set, corner_list);
            }

            //calibrating camera
            if (key == 'c') {
                //ignore calibration request if not enough calibration data (minimum 5)
                if (corner_list.size() < 5) {
                    cout << "not enought calibration images (need at least 5), currently have: " << corner_list.size() << endl;
                }
                else {
                    //creating camera matrix
                    double camera_matrix_2D[3][3] = {{1, 0, (double)frame.cols/2},
                                                            {0, 1, (double)frame.rows/2}, 
                                                            {0, 0, 1}};
                    Mat camera_matrix = Mat(3, 3, CV_64FC1, &camera_matrix_2D);

                    double reprojection_err;
                    Mat distortion_coef = Mat::zeros(5, 1, CV_64F);
                    vector<Mat> rotation_v;
                    vector<Mat> tranlation_v;

                    //calibrating camera
                    calibrate(csv_file, reprojection_err, point_list, corner_list, frame, camera_matrix, distortion_coef, rotation_v, tranlation_v);
                    calibrated = true;
                }
            }

            //calculating the current position of the camera
            if (key == 'p' && calibrated) {
                //using solvePNP to get rotation and translation matrices
                solvePnP(point_set, corner_set, camera_matrix_from_csv, distortion_coef_from_csv, rotation_PNP, translation_PNP);

                pos_found = true;

                cout << endl << "rotation matrix (from PNP): " << endl;
                for (int i = 0; i < rotation_PNP.rows; i++) {
                    for (int j = 0; j < rotation_PNP.cols; j++) {
                        cout << " " << rotation_PNP.at<double>(i, j) << endl;
                    }
                }
                cout << "translation matrix (from PNP): " << endl;
                for (int i = 0; i < translation_PNP.rows; i++) {
                    for (int j = 0; j < translation_PNP.cols; j++) {
                        cout << " " << translation_PNP.at<double>(i, j) << endl;
                    }
                }

            } else if (key == 'p' && !calibrated) {
                cout << "need to calibrate camera, press 'c'" << endl;
            }

            //projecting edge points
            if (key == 'a' && pos_found) {
                display_edge_points = true;
            } else if (key == 'a' && !pos_found) {
                cout << "need to calculate the current position of the camera, press 'p'" << endl;
            }

            //projecting first virtual object (plus sign)
            if (key == 'o' && display_edge_points) {
                display_obj_plus = true;
            } else if (key == 'o' && !display_edge_points) {
                cout << "need to display edge points, press 'a'" << endl;
            }

            //projecting second virtual object (3D word 'hi')
            if (key == 'h' && display_edge_points) {
                display_obj_hi = true;
            } else if (key == 'h' && !display_edge_points) {
                cout << "need to display edge points, press 'a'" << endl;
            }

            //projecting second virtual object (3D pyramid)
            if (key == 't' && display_edge_points) {
                display_obj_pyramid = true;
            } else if (key == 't' && !display_edge_points) {
                cout << "need to display edge points, press 'a'" << endl;
            }


            
        }

        delete capdev;
        return(0);
}