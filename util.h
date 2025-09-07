/*
Sidney La Fontaine
Utility function interface
*/

using namespace cv;
using namespace std;

// detects corners from 'frame' Mat (with the size 'board_size'), saves the corners data to 'board_corners', and displays the corners on 'corner_frame'
int detect_extract_corners(Mat frame, Mat &corner_frame, Size board_size, vector<Point2f> &board_corners);

// saves corern data to inputted vectors
int save_corners(vector<Vec3f> &point_set, vector<vector<Vec3f>> &point_list, vector<Point2f> corner_set, vector<vector<Point2f>> &corner_list);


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
int append_image_data_csv( char *filename, Mat image_data, int reset_file );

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
int read_image_data_csv( char *filename, vector<vector<float>> &data, int echo_file );

//function to calibrate the camera
int calibrate(char* csv_file, double &reprojection_err, vector<vector<Vec3f>> point_list, vector<vector<Point2f>> corner_list, Mat frame, Mat &camera_matrix, Mat &distortion_coef, vector<Mat> &rotation_v, vector<Mat> &tranlation_v);