/*
 * kexecboot splash screen: black background, text only, drawn with the
 * same Terminus font as the GUI. Shared by kexecboot (src/gui.c) and the
 * host preview tool (splash/preview.c) so both render the same thing.
 *
 * Layout: inverse bar on top ("Booting kexecboot..." left), system info
 * block below it (model, codename, kernel), inverse bar at the bottom
 * with the kexecboot version right aligned.
 *
 * Colours are 0xRRGGBB00 (kexecboot kx_rgba).
 */
#ifndef _SPLASH_H_
#define _SPLASH_H_

#include <stdio.h>
#include <string.h>

struct splash_ops {
	void (*rect)(int x, int y, int w, int h, unsigned int rgba);
	void (*text)(int x, int y, unsigned int rgba, const char *s);
	void (*size)(int *w, int *h, const char *s);
};

#define SPL_BLACK	0x00000000

#define SPLASH_THEMES	3

struct splash_theme {
	const char *name;
	unsigned int fg;	/* body text, bar background */
	unsigned int dim;	/* secondary text */
};

static const struct splash_theme splash_themes[SPLASH_THEMES] = {
	{ "phosphor", 0x40FF4000, 0x20A02000 },
	{ "amber",    0xFFB00000, 0xA0700000 },
	{ "bw",       0xFFFFFF00, 0x90909000 },
};

/*
 * theme: 1 phosphor (green), 2 amber, 3 black and white (1-based)
 * model:    e.g. "Sharp Zaurus SL-C3100/C3200"
 * codename: e.g. "Borzoi / Terrier"
 */
static void splash_draw(const struct splash_ops *o, int sw, int sh, int theme,
		const char *model, const char *codename,
		const char *kxver, const char *kver)
{
	const struct splash_theme *t;
	char buf[128];
	int cw, ch, w, h, y;

	if (theme < 1 || theme > SPLASH_THEMES)
		theme = 1;
	t = &splash_themes[theme - 1];

	o->rect(0, 0, sw, sh, SPL_BLACK);
	o->size(&cw, &ch, "M");

	/* Top bar */
	o->rect(0, 0, sw, ch + 4, t->fg);
	o->text(cw, 2, SPL_BLACK, "Booting kexecboot...");

	/* Info block */
	y = ch + 4 + ch;
	o->text(cw, y, t->fg, model);
	y += ch;
	snprintf(buf, sizeof(buf), "Codename: %s", codename);
	o->text(cw, y, t->dim, buf);
	y += 2 * ch;
	snprintf(buf, sizeof(buf), "Linux %s", kver);
	o->text(cw, y, t->fg, buf);
	y += ch;
	o->text(cw, y, t->dim, "ARM PXA270, kexec boot loader");

	/* Bottom bar: kexecboot version right aligned */
	o->rect(0, sh - ch - 4, sw, ch + 4, t->fg);
	snprintf(buf, sizeof(buf), "kexecboot v.%s", kxver);
	o->size(&w, &h, buf);
	o->text(sw - w - cw, sh - ch - 2, SPL_BLACK, buf);
}

#endif
