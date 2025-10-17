#define cimg_use_jpeg
#define cimg_OS 1

#include <iostream> 
#include <cmath>
#include "cimg/CImg.h"
#include "hsv.h"

using namespace std;
using namespace cimg_library;

int gauss_matrix[] = { 
    0, 1, 2, 1, 0,
    1, 6, 10, 6, 1,
    2, 10, 16, 10, 2,
    1, 6, 10, 6, 1,
    0, 1, 2, 1, 0
};

int laplasian_gauss_matrix[] = {
    -1, -2, -3, -2, -1,
    -2, 0, 4, 0, -2,
    -3, 4, 16, 4 ,-3,
    -2, 0, 4, 0, -2,
    -1, -2, -3, -2, -1
};

int main() {

    CImg<unsigned char> image1;
    image1.load("../test_images/2.jpeg");
    
    int w = image1.width();
    int h = image1.height();

    hsv* hsv_arr = new hsv[w * h];

    for (size_t y = 0; y < h; y++)
    {
        for (size_t x = 0; x < w; x++)
        {
            unsigned char color[] = { 
                    image1(x, y, 0, 0),
                    image1(x, y, 0, 1),
                    image1(x, y, 0, 2)
                };
            hsv_arr[(y * w) + x] = rgb2hsv(rgb_from_color(color));
        }
    }

    for (size_t y = 0; y < h; y++)
    {
        for (size_t x = 0; x < w / 2; x++)
        {
            int parts = 0;
            double sum = 0;

            for (int j = -2; j < 3; j++)
            {
                for (int i = -2; i < 3; i++)
                {
                    int xc = x + i;
                    int yc = y + j;
                    int mx = i + 2;
                    int my = j + 2;

                    if(xc >= 0 && yc >= 0 && xc < w / 2 && yc < h)
                    {
                        int v = gauss_matrix[my * 5 + mx];
                        sum += hsv_arr[(yc * w + xc)].v * (double)v;
                        parts += v; 
                    }
                }    
            }
            sum /= (double)parts;

            hsv_arr[(y * w) + x].v = sum;
        }
    }

    for (size_t y = 0; y < h; y++)
    {
        for (size_t x = w / 2; x < w; x++)
        {
            int parts = 0;
            double sum = 0;

            for (int j = -2; j < 3; j++)
            {
                for (int i = -2; i < 3; i++)
                {
                    int xc = x + i;
                    int yc = y + j;
                    int mx = i + 2;
                    int my = j + 2;

                    if(xc >= w / 2 && yc >= 0 && xc < w && yc < h)
                    {
                        int v = gauss_matrix[my * 5 + mx];
                        sum += hsv_arr[(yc * w + xc)].h * (double)v;
                        parts += v; 
                    }
                }    
            }
            sum /= (double)parts;

            hsv_arr[(y * w) + x].h = fmod(sum, 360.0);
        }
    }

    for (size_t y = 0; y < h; y++)
    {
        for (size_t x = 0; x < w; x++)
        {
            unsigned char color[3];
            color_from_rgb(color, hsv2rgb(hsv_arr[(y * w) + x]));
            image1.draw_point(x, y, color);
        }
    }

    image1.save_pnm_p3("output_lowpassfilter.ppm");
    image1.display("Low Pass Filter");
    delete[](hsv_arr);

    CImg<unsigned char> image2;
    image2.load("../test_images/2.jpeg");
    
    w = image2.width();
    h = image2.height();

    hsv_arr = new hsv[w * h];

    for (size_t y = 0; y < h; y++)
    {
        for (size_t x = 0; x < w; x++)
        {
            unsigned char color[] = { 
                    image2(x, y, 0, 0),
                    image2(x, y, 0, 1),
                    image2(x, y, 0, 2)
                };
            hsv_arr[(y * w) + x] = rgb2hsv(rgb_from_color(color));
        }
    }

    for (size_t y = 0; y < h; y++)
    {
        for (size_t x = 0; x < w / 2; x++)
        {
            int parts = 0;
            double sum = 0;

            for (int j = -2; j < 3; j++)
            {
                for (int i = -2; i < 3; i++)
                {
                    int xc = x + i;
                    int yc = y + j;
                    int mx = i + 2;
                    int my = j + 2;

                    if(xc >= 0 && yc >= 0 && xc < w / 2 && yc < h)
                    {
                        int v = laplasian_gauss_matrix[my * 5 + mx];
                        sum += hsv_arr[(yc * w + xc)].v * (double)v;
                        parts += abs(v); 
                    }
                }    
            }
            sum /= (double)parts;

            hsv_arr[(y * w) + x].v = sum;
        }
    }

    for (size_t y = 0; y < h; y++)
    {
        for (size_t x = w / 2; x < w; x++)
        {
            int parts = 0;
            double sum = 0;

            for (int j = -2; j < 3; j++)
            {
                for (int i = -2; i < 3; i++)
                {
                    int xc = x + i;
                    int yc = y + j;
                    int mx = i + 2;
                    int my = j + 2;

                    if(xc >= w / 2 && yc >= 0 && xc < w && yc < h)
                    {
                        int v = laplasian_gauss_matrix[my * 5 + mx];
                        sum += hsv_arr[(yc * w + xc)].s * (double)v;
                        parts += abs(v); 
                    }
                }    
            }
            sum /= (double)parts;

            hsv_arr[(y * w) + x].s = sum;
        }
    }

    for (size_t y = 0; y < h; y++)
    {
        for (size_t x = 0; x < w; x++)
        {
            unsigned char color[3];
            color_from_rgb(color, hsv2rgb(hsv_arr[(y * w) + x]));
            image2.draw_point(x, y, color);
        }
    }

    image2.save_pnm_p3("output_highpassfilter.ppm");
    image2.display("High Pass Filter");
    delete[](hsv_arr);
    return 0;    
}