# Callibration and Augmented Reality

Repository for augmented reality (AR) calibration tools — likely involving camera calibration, marker detection, pose estimation, and AR overlays.

# Introduction

Augmented reality and calibration toolkit for calibrating cameras and integrating augmented reality content. The project handles detection of calibration target (e.g. checkerboards) and uses those results to overlay virtual objects correctly in a scene.

In this project I created two programs, the first detects and extracts corners from a chessboard, saves calibration images, calibrates a camera, calculates the distance of the camera from the chessboard, projects corners onto the chessboard, and can project a few 3-D virtual objects onto the chessboard (pyramid, plus sign, and the word ‘HI’). The second program detects, extracts, and visualizes the harris corners of a chessboard. In general, this project calibrates a camera and creates an augmented reality.

For more information and results please refer to the report: callibration_AR_report.pdf

# Executable Instructions

* 'q' to quit the program
* 's' to save the corners in the current image for calibration
* 'c' to calibrate the camera (saves the camera and distortion matrix into data.csv), requires at least 5 saved calibration images
* 'p' to calculate the current position of the camera
* 'a' to project the outside corners
* 'o' to project a 3D plus sign virtual object onto the checkerboard
* 'h' to project the 3D word 'HI' as a virtual object onto the checkerboard
* 't' to project a pyramid virtual object onto the checkerboard

