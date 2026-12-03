#include "bitmap.h"
#include <stdio.h>
#include <stdlib.h>

GLubyte* TextureLoadBitmap(const char* filename, int* width, int* height) {
    FILE* file;
    BITMAPFILEHEADER fileHeader;
    BITMAPINFOHEADER infoHeader;
    GLubyte* data;

    if (fopen_s(&file, filename, "rb") != 0) {
        printf("Error: Could not open file %s\n", filename);
        return NULL;
    }

    fread(&fileHeader, sizeof(BITMAPFILEHEADER), 1, file);
    fread(&infoHeader, sizeof(BITMAPINFOHEADER), 1, file);

    *width = infoHeader.biWidth;
    *height = infoHeader.biHeight;

    int dataSize = (*width) * (*height) * 3;
    data = (GLubyte*)malloc(dataSize);

    fseek(file, fileHeader.bfOffBits, SEEK_SET);
    fread(data, 1, dataSize, file);
    fclose(file);

    // Convert BGR to RGB
    for (int i = 0; i < dataSize; i += 3) {
        GLubyte temp = data[i];
        data[i] = data[i + 2];
        data[i + 2] = temp;
    }

    return data;
}
