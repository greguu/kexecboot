/* Host preview of the kexecboot splash: preview <theme> <model> <codename> <kxver> <kver> <out.ppm> [w h] */
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include "res/fonts/ter-u16n-ascii.h"
#include "splash.h"

static unsigned char *img;
static int W = 640, H = 480;
static const Font *font = &ter_u16n_ascii_font;

static int font_glyph(char wc, u_int32_t **bitmap)
{
	int mask = font->index_mask, i;

	for (i = font->offset[wc & mask]; font->index[i]; i += 2)
		if ((font->index[i] & ~mask) == (wc & ~mask)) {
			if (bitmap)
				*bitmap = &font->content[font->index[i + 1]];
			return font->index[i] & mask;
		}
	return 0;
}

static void plot(int x, int y, unsigned c)
{
	if (x < 0 || y < 0 || x >= W || y >= H)
		return;
	img[(y * W + x) * 3] = c >> 24;
	img[(y * W + x) * 3 + 1] = c >> 16;
	img[(y * W + x) * 3 + 2] = c >> 8;
}

static void rect(int x, int y, int w, int h, unsigned c)
{
	int i, j;

	for (j = 0; j < h; j++)
		for (i = 0; i < w; i++)
			plot(x + i, y + j, c);
}

static void text(int x, int y, unsigned c, const char *s)
{
	int dx = x, cx, cy, w;
	u_int32_t *g, gl;

	for (; *s; s++) {
		g = NULL;
		w = font_glyph(*s, &g);
		if (!g)
			continue;
		for (cy = 0; cy < font->height; cy++) {
			gl = *g++;
			for (cx = 0; cx < w; cx++, gl <<= 1)
				if (gl & 0x80000000)
					plot(dx + cx, y + cy, c);
		}
		dx += w;
	}
}

static void size(int *w, int *h, const char *s)
{
	int n = 0;

	for (; *s; s++)
		n += font_glyph(*s, NULL);
	*w = n;
	*h = font->height;
}

int main(int argc, char **argv)
{
	struct splash_ops o = { rect, text, size };
	FILE *f;

	if (argc < 7)
		return 1;
	if (argc >= 9) {
		W = atoi(argv[7]);
		H = atoi(argv[8]);
	}
	img = calloc(W * H, 3);
	splash_draw(&o, W, H, atoi(argv[1]), argv[2], argv[3], argv[4], argv[5]);
	f = fopen(argv[6], "wb");
	fprintf(f, "P6\n%d %d\n255\n", W, H);
	fwrite(img, 3, W * H, f);
	fclose(f);
	return 0;
}
