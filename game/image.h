#ifndef IMAGE_H
#define IMAGE_H

#include "constants.h"

class Image
{
public:
	Image(int wi, int he);
	~Image();

	void clear();
	const u16 * data() const;
	int w() const;
	int h() const;
	void drawImage(int x, int y, Image & image, bool flipx = false, bool flipy = false);
	void drawImage(int x, int y, const u16 * optr, int ow, int oh, bool flipx = false, bool flipy = false);
	void rectfill(int x1, int y1, int x2, int y2, u16 colour);

	void print(int x, int y, const char* text, u16 colour);
	void print_char(int x, int y, char c, u16 colour);

private:
	u16 * ptr;
	int width;
	int height;
};

#endif
