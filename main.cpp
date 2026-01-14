/*#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include "encode.h"
#include "types.h"


int main()
{
    EncodeInfo encInfo;
    uint img_size;

    // Fill with sample filenames
    encInfo.src_image_fname = "C:\\Users\\surya\\OneDrive\\Documents\\UoA\\Personal Projects\\Steganography\\src\\beautiful.bmp";
    encInfo.secret_fname = "secret.txt";
    encInfo.stego_image_fname = "stego_img.bmp";

    // Test open_files
    if (open_files(&encInfo) == e_failure)
    {
    	printf("ERROR: %s function failed\n", "open_files" );
    	return 1;
    }
    else
    {
    	printf("SUCCESS: %s function completed\n", "open_files" );
    }

    // Test get_image_size_for_bmp
    img_size = get_image_size_for_bmp(encInfo.fptr_src_image);
    printf("INFO: Image size = %u\n", img_size);

    return 0;
}
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint> 
#include <string>

#pragma pack(push, 1)  // Ensure that structure members are not padded

// Define BMP Header Structure
struct BMPHeader {
    char header[2];          // 'BM' for Bitmap
    uint32_t fileSize;       // Size of the entire file
    uint32_t reserved;       // Reserved (usually 0)
    uint32_t dataOffset;     // Offset to the pixel data
};

struct DIBHeader {
    uint32_t headerSize;     // DIB Header size (40 bytes)
    int32_t width;           // Image width
    int32_t height;          // Image height
    uint16_t colorPlanes;    // Color planes (usually 1)
    uint16_t bitsPerPixel;   // Bits per pixel (24 for RGB)
    uint32_t compression;    // Compression type (0 for none)
    uint32_t imageSize;      // Image size (may be 0 for uncompressed)
    int32_t xRes;            // Horizontal resolution (pixels per meter)
    int32_t yRes;            // Vertical resolution (pixels per meter)
    uint32_t colors;         // Number of colors
    uint32_t importantColors; // Important colors
};

// Define a pixel structure for RGB
struct RGBPixel {
    uint8_t blue;
    uint8_t green;
    uint8_t red;
};

#pragma pack(pop)  // Restore previous packing alignment

void loadBMP(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    BMPHeader bmpHeader;
    DIBHeader dibHeader;

    // Read BMP Header
    file.read(reinterpret_cast<char*>(&bmpHeader), sizeof(bmpHeader));
    if (bmpHeader.header[0] != 'B' || bmpHeader.header[1] != 'M') {
        std::cerr << "Not a valid BMP file" << std::endl;
        return;
    }

    // Read DIB Header
    file.read(reinterpret_cast<char*>(&dibHeader), sizeof(dibHeader));

    // Check if the image is 24-bit
    if (dibHeader.bitsPerPixel != 24) {
        std::cerr << "Only 24-bit BMP files are supported." << std::endl;
        return;
    }

    // Move file pointer to pixel data location
    file.seekg(bmpHeader.dataOffset, std::ios::beg);

    // Prepare to read pixel data
    std::vector<RGBPixel> pixels(dibHeader.width * dibHeader.height);

    for (int y = dibHeader.height - 1; y >= 0; --y) {
        for (int x = 0; x < dibHeader.width; ++x) {
            file.read(reinterpret_cast<char*>(&pixels[y * dibHeader.width + x]), sizeof(RGBPixel));
        }
    }

    // Now we have the pixel data in the `pixels` array.
    // Let's print out some pixel values (RGB)
    for (int y = 0; y < 10 && y < dibHeader.height; ++y) {  // Limit to first 10 rows
        for (int x = 0; x < 10 && x < dibHeader.width; ++x) {  // Limit to first 10 columns
            RGBPixel& pixel = pixels[y * dibHeader.width + x];
            std::cout << "Pixel at (" << x << "," << y << ") - R: " << (int)pixel.red
                << " G: " << (int)pixel.green << " B: " << (int)pixel.blue << std::endl;
        }
    }

    file.close();
}

int main() {
    std::string filename = "beautiful.bmp";  // Replace with your BMP file path
    loadBMP(filename);
    return 0;
}