#include "Image.h"

#include <fstream>

void writeColor(std::ostream& stream, const Color& color)
{
    // Convert from scalar in [0,1] to integer in [0,255]
    const int red   = static_cast<int>(255.0 * color.components[0]);
    const int green = static_cast<int>(255.0 * color.components[1]);
    const int blue  = static_cast<int>(255.0 * color.components[2]);

    stream << red << ' ' << green << ' ' << blue << '\n';
}

void writeImagePPM(const Image& image, const std::string& filename)
{
    std::ofstream file_stream{ filename }; // std::ofstream will automatically close the file when going out of scope
    file_stream << "P3\n" << image.width_ << " " << image.height_ << "\n255\n";

    for (int j = 0; j < image.height_; j++) {
        for (int i = 0; i < image.width_; i++) {
            writeColor(file_stream, image(i,j));
        }
    }
}