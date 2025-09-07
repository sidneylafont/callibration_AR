/*
Sidney La Fontaine
Utility functions
*/

#include <opencv2/opencv.hpp>
#include<algorithm>
#include <iostream>
#include <stdio.h>
#include <map>
#include <cstdio>
#include <cstring>
#include <vector>
#include "util.h"

using namespace cv;
using namespace std;

// detects corners from 'frame' Mat (with the size 'board_size'), saves the corners data to 'board_corners', and displays the corners on 'corner_frame'
int detect_extract_corners(Mat frame, Mat &corner_frame, Size board_size, vector<Point2f> &board_corners) {
    
    //emptying vector of corners
    board_corners.clear();

    //converting fame to grayscale
    Mat gray;
    cvtColor(frame, gray, COLOR_BGR2GRAY);

    // finding corners
    bool pattern_found = findChessboardCorners(gray, board_size, board_corners);
    if (pattern_found) {
        cornerSubPix(gray, board_corners, Size(11, 11), Size(-1, -1),
            TermCriteria(TermCriteria::EPS + TermCriteria::COUNT, 50, 0.1));
    }

    drawChessboardCorners(corner_frame, board_size, Mat(board_corners), pattern_found);

    //returns 0 if completed without error
    return (0);
}


// saves corern data to inputted vectors
int save_corners(vector<Vec3f> &point_set, vector<vector<Vec3f>> &point_list, vector<Point2f> corner_set, vector<vector<Point2f>> &corner_list) {
    
    //current size of point and corner lists
    int plist_size = point_list.size();
    int clist_size = corner_list.size();

    cout << "calibration image: " << clist_size << endl;

    //creating points for this frame (6x9)
    point_set.clear();
    for (int i = 0; i > -6; i--) {
        for (int j = 0; j < 9; j++) {
            point_set.push_back(Vec3f(j, i, 0));
        }
    }

    //adding the created point set and current corners to point na d corner lists
    point_list.push_back(point_set);
    corner_list.push_back(corner_set);

    //printing out the coordinates of the checkerboard (point_set)
    cout << endl << "checkerboard coordinates:" << endl;
    for (int i = 0; i < point_list[plist_size].size(); i++) {
        //printing a coordinate
        cout << point_list[plist_size][i] << " ";

        // newline if done with current row
        if ((i + 1) % 9 == 0) {
            cout << endl;
        }
    }

    //printing checkerboard corners
    cout << "checkerboard corner coordinates:" << endl;
    for (int i = 0; i < corner_list[clist_size].size(); i++) {
        //printing a corner
        cout << corner_list[clist_size][i] << " ";

        // newline if done with current row
        if ((i + 1) % 9 == 0) {
            cout << endl;
        }
    }
    cout << "saved calibration data" << endl;

    //returns 0 if completed without error
    return (0);
}


/*
reads a string from a CSV file. the 0-terminated string is returned in the char array os.

The function returns false if it is successfully read. It returns true if it reaches the end of the line or the file.
 */
int getstring( FILE *fp, char os[] ) {
    int p = 0;
    int eol = 0;
  
    for(;;) {
        char ch = fgetc( fp );
        if( ch == ',' ) {
            break;
        }
        else if( ch == '\n' || ch == EOF ) {
            eol = 1;
            break;
        }
        // printf("%c", ch ); // uncomment for debugging
        os[p] = ch;
        p++;
    }
    // printf("\n"); // uncomment for debugging
    os[p] = '\0';

    return(eol); // return true if eol
}

int getint(FILE *fp, int *v) {
    char s[256];
    int p = 0;
    int eol = 0;

    for(;;) {
        char ch = fgetc( fp );
        if( ch == ',') {
            break;
        }
        else if(ch == '\n' || ch == EOF) {
            eol = 1;
            break;
        }
    
        s[p] = ch;
        p++;
    }
    s[p] = '\0'; // terminator
    *v = atoi(s);

    return(eol); // return true if eol
}

/*
Utility function for reading one float value from a CSV file

The value is stored in the v parameter

The function returns true if it reaches the end of a line or the file
 */
int getfloat(FILE *fp, float *v) {
    char s[256];
    int p = 0;
    int eol = 0;

    for(;;) {
        char ch = fgetc( fp );
        if( ch == ',') {
            break;
        }
        else if(ch == '\n' || ch == EOF) {
            eol = 1;
            break;
        }
    
        s[p] = ch;
        p++;
    }
    s[p] = '\0'; // terminator
    *v = atof(s);

    return(eol); // return true if eol
}

/*
  Given a filename, and image filename, and the image features, by
  default the function will append a line of data to the CSV format
  file.  If reset_file is true, then it will open the file in 'write'
  mode and clear the existing contents.

  The image filename is written to the first position in the row of
  data. The values in image_data are all written to the file as
  floats.

  The function returns a non-zero value in case of an error.
 */
int append_image_data_csv( char *filename, Mat image_data, int reset_file = 0 ) {
    char buffer[256];
    char mode[8];
    FILE *fp;

    strcpy(mode, "a");

    if( reset_file ) {
        strcpy( mode, "w" );
    }
  
    fp = fopen( filename, mode );
    if(!fp) {
        printf("Unable to open output file %s\n", filename );
        exit(-1);
    }

    for (int i = 0; i < image_data.rows; i++) {
        for (int j = 0; j < image_data.cols; j++) {
            if (i == 0 && j == 0) {
                char buffer[256];
                sprintf(buffer, "%.4f", image_data.at<double>(i, j));
                fwrite(buffer, sizeof(char), strlen(buffer), fp);
            }
            else {
                char buffer[256];
                sprintf(buffer, ",%.4f", image_data.at<double>(i, j));
                fwrite(buffer, sizeof(char), strlen(buffer), fp);
            }
        }
    }
    
    std::fwrite("\n", sizeof(char), 1, fp); // EOL

    fclose(fp);

    return(0);
}

/*
  Given a file with the format of a string as the first column and
  floating point numbers as the remaining columns, this function
  returns the filenames as a std::vector of character arrays, and the
  remaining data as a 2D std::vector<float>.

  filenames will contain all of the image file names.
  data will contain the features calculated from each image.

  If echo_file is true, it prints out the contents of the file as read
  into memory.

  The function returns a non-zero value if something goes wrong.
 */
int read_image_data_csv( char *filename, vector<vector<float>> &data, int echo_file = 0 ) {
    FILE *fp;
    float fval;
    int i = 0;

    fp = fopen(filename, "r");
    if( !fp ) {
        printf("Unable to open feature file\n");
        return(-1);
    }

    for (;;) {
        vector<float> dvec;

        for (;;) {
            // get next feature
            float eol = getfloat(fp, &fval);
            dvec.push_back(fval);

            if (eol) {
                i++;
                break;
            }
        }

        data.push_back(dvec);

        // stop after the 2nd iteration, already received all the necessary data
        if (i == 2) break;
    }
    fclose(fp);

    if(echo_file) {
        for(int i=0;i<data.size();i++) {
            for(int j=0;j<data[i].size();j++) {
	            printf("%.4f  ", data[i][j] );
            }

        printf("\n");
        }

    printf("\n");
    }

  return(0);
}


//function to calibrate the camera
int calibrate(char* csv_file, double &reprojection_err, vector<vector<Vec3f>> point_list, vector<vector<Point2f>> corner_list, Mat frame, Mat &camera_matrix, Mat &distortion_coef, vector<Mat> &rotation_v, vector<Mat> &tranlation_v) {

    cout << "camera matrix before calibration:" << endl;
    for (int i = 0; i < camera_matrix.rows; i++) {
        for (int j = 0; j < camera_matrix.cols; j++) {
            cout << camera_matrix.at<double>(i, j) << " ";
        }
        cout << endl;
    }

    cout << "Distortion coefficient before calibration: " << distortion_coef << endl;

    reprojection_err = calibrateCamera(point_list, corner_list, frame.size(), camera_matrix, distortion_coef, rotation_v, tranlation_v, CALIB_FIX_ASPECT_RATIO);

    cout << "reprojection error: " << reprojection_err << endl;
    cout << "camera matrix after calibration:" << endl;
    for (int i = 0; i < camera_matrix.rows; i++) {
        for (int j = 0; j < camera_matrix.cols; j++) {
            cout << camera_matrix.at<double>(i, j) << " ";
        }
        cout << endl;
    }

    cout << "Distortion coefficient after calibration: " << distortion_coef << endl;

    //saving calibration data (reseting csv file)
    append_image_data_csv(csv_file, camera_matrix, 1);
    append_image_data_csv(csv_file, distortion_coef, 0);
}

