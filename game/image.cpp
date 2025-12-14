#include "image.h"
#include <cstdlib>
#include <cstring>
#include <cstdio>

Image::Image(int wi, int he)
	: width(wi), height(he)
{
	ptr = (u16*)malloc(wi * he * sizeof(u16));
	clear();
}

Image::~Image()
{
	free(ptr);
}

void Image::clear()
{
	memset(ptr, 0x00, width * height * sizeof(u16));
}

const u16 * Image::data() const
{
	return ptr;
}

int Image::w() const
{
	return width;
}

int Image::h() const
{
	return height;
}

void Image::drawImage(int x, int y, const u16 * optr, int ow, int oh, bool flipx, bool flipy)
{
	for (int vy = 0; vy < oh; vy++)
	{
		for (int vx = 0; vx < ow; vx++)
		{
			int ppx = vx + x;
			int ppy = vy + y;
			if (ppx >= 0 && ppx < width && ppy >= 0 && ppy < height)
			{
				int rx = flipx ? (ow - 1 - vx) : vx;
				int ry = flipy ? (oh - 1 - vy) : vy;
				auto colour = optr[ry * ow + rx];
				if (colour)
				{
					ptr[ppy * width + ppx] = colour;
				}
			}
		}
	}
}

void Image::drawImage(int x, int y, Image & image, bool flipx, bool flipy)
{
	const u16 * optr = image.data();
	int ow = image.w();
	int oh = image.h();

	drawImage(x, y, optr, ow, oh, flipx, flipy);
}

void Image::rectfill(int x1, int y1, int x2, int y2, u16 colour)
{
	for (int y = y1; y < y2; ++y)
	{
		for (int x = x1; x < x2; ++x)
		{
			if (x >= 0 && x < width && y >= 0 && y < height)
			{
				ptr[x + y * width] = colour;
			}
		}
	}
}

#include "asset/font3x5.h"
#define FONT_WIDTH 3
#define FONT_HEIGHT 5

void Image::print(int x, int y, const char* text, u16 colour)
{
    while (*text)
    {
        print_char(x, y, *text++, colour);
        x += FONT_WIDTH + 1;
    }
}

void Image::print_char(int x, int y, char c, u16 colour)
{
	auto font_ptr = &font3x5[c * FONT_WIDTH];
    for (uint16_t dx = 0; dx < FONT_WIDTH; dx++)
    {
	    auto byte = *font_ptr++;
	    for (uint16_t dy = 0; byte && dy <= FONT_HEIGHT; dy++)
        {
        	if (byte & 1)
        	{
        		ptr[(x + dx) + (y + dy) * width] = colour;
        	}

            byte >>= 1;
        }
    }
}
