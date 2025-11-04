#include <iostream>
#include <opencv2/opencv.hpp>
#include <chrono>

using namespace std;
using namespace cv;
using namespace chrono;

void rgbToGray(Mat& image) {
    int height = image.rows;
    int width = image.cols;
    auto start = high_resolution_clock::now();

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            Vec3b& pixel = image.at<Vec3b>(i, j);
            uchar r = pixel[2];
            uchar g = pixel[1];
            uchar b = pixel[0];
            uchar gray = static_cast<uchar>(0.299 * r + 0.587 * g + 0.114 * b);
            pixel = Vec3b(gray, gray, gray);
        }
    }

    auto end = high_resolution_clock::now();
    cout << "CPU Conversion Time: " << duration_cast<milliseconds>(end - start).count() << " ms" << endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <input_image>" << endl;
        return -1;
    }

    string inputFile = argv[1];
    string outputFile = "output_cpu.bmp";

    Mat image = imread(inputFile, IMREAD_COLOR);
    if (image.empty()) {
        cerr << "Error: Could not open or find the image!" << endl;
        return -1;
    }

    cout << "Processing image (CPU)..." << endl;
    rgbToGray(image);
    imwrite(outputFile, image);
    cout << "Grayscale image saved as " << outputFile << endl;

    return 0;
}