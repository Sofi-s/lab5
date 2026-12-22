#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include "CycleTimer.h"

extern void mandelbrotThread(
    int numThreads,
    float x0, float y0, float x1, float y1,
    int width, int height,
    int maxIterations, int output[]);

int main(int argc, char** argv) {
    int view = 1;
    int numThreads = 1;

    // Ручной разбор аргументов (замена getopt_long)
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "--view" && i + 1 < argc) {
            view = atoi(argv[++i]);
        }
        else if (std::string(argv[i]) == "--threads" && i + 1 < argc) {
            numThreads = atoi(argv[++i]);
        }
    }

    // Параметры для вида 1 и вида 2
    float x0 = -2.0f, y0 = -1.0f, x1 = 1.0f, y1 = 1.0f;
    if (view == 2) {
        x0 = -1.0f; y0 = -0.5f; x1 = 0.0f; y1 = 0.5f;
    }

    const int width = 1600;
    const int height = 1200;
    const int maxIterations = 256;

    int* output = new int[width * height];

    printf("Rendering view %d with %d thread(s)...\n", view, numThreads);

    // Запуск параллельной версии
    double startTime = CycleTimer::currentSeconds();
    mandelbrotThread(numThreads, x0, y0, x1, y1, width, height, maxIterations, output);
    double endTime = CycleTimer::currentSeconds();

    printf("Time: %.3f seconds\n", endTime - startTime);

    // Сохранение картинки
    char filename[64];
    snprintf(filename, sizeof(filename), "mandelbrot-%d-threads-%d.ppm", view, numThreads);

    FILE* file = fopen(filename, "wb");
    if (file) {
        fprintf(file, "P6\n%d %d\n255\n", width, height);
        for (int i = 0; i < width * height; i++) {
            unsigned char color[3];
            color[0] = output[i] % 255;
            color[1] = output[i] % 255;
            color[2] = output[i] % 255;
            fwrite(color, 1, 3, file);
        }
        fclose(file);
    }

    delete[] output;
    return 0;
}