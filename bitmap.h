#ifndef _BITMAP_H_
#define _BITMAP_H_

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <wingdi.h>
#include <GL/gl.h>

#ifdef __cplusplus
extern "C" {
#endif

	GLubyte* TextureLoadBitmap(const char* filename, int* width, int* height);

#ifdef __cplusplus
}
#endif

#endif /* _BITMAP_H_ */
