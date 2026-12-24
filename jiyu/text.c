//	text.c
//	FreeTypeで日本語の文字を読み込み、OpenGLで表示する

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <stdarg.h>
#include <wchar.h>
#include <GL/freeglut.h>
#include <ft2build.h>
#include FT_FREETYPE_H

static FT_Library library;
static FT_Face face;

typedef struct {
	GLuint texture;
	int x, y, w, h, advance;
} Glyph;

static Glyph font[65536];

void init_font(void) {
	setlocale(LC_CTYPE, "C.UTF-8");
	FT_Init_FreeType(&library);
	const char *files[] = {
		"/mnt/c/Windows/Fonts/meiryob.ttc",
		"/usr/share/fonts/opentype/noto/NotoSansCJK-Medium.ttc",
		"/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",
		"/usr/share/fonts/opentype/ipafont-gothic/ipag.ttf", NULL
	};
	for(int i = 0; files[i]; i++) {
		if(!FT_New_Face(library, files[i], 0, &face)) break;
	}
	if(!face) {
		fprintf(stderr, "日本語フォントがありません。fonts-noto-cjk を入れてください。\n");
		exit(1);
	}
	FT_Set_Pixel_Sizes(face, 0, 48);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
}

// 同じ文字は2回目から保存した画像を使う
static Glyph *load_char(wchar_t c) {
	Glyph *p = &font[c];
	if(p->texture != 0) return p;
	FT_Load_Char(face, c, FT_LOAD_RENDER);
	FT_GlyphSlot a = face->glyph;
	p->x = a->bitmap_left;
	p->y = a->bitmap_top;
	p->w = a->bitmap.width;
	p->h = a->bitmap.rows;
	p->advance = a->advance.x / 64;
	glGenTextures(1, &p->texture);
	glBindTexture(GL_TEXTURE_2D, p->texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_ALPHA, p->w, p->h, 0, GL_ALPHA,
		GL_UNSIGNED_BYTE, a->bitmap.buffer);
	return p;
}

// center が 1 のときは中央揃え
void text(float x, float y, int size, int center, const char *fmt, ...) {
	char str[256];
	wchar_t w[256];
	va_list args;
	va_start(args, fmt);
	vsnprintf(str, sizeof(str), fmt, args);
	va_end(args);
	if(mbstowcs(w, str, 256) == (size_t)-1) return;
	float a = size / 48.0f;
	if(center) {
		for(int i = 0; w[i]; i++) x -= load_char(w[i])->advance * a / 2;
	}
	glEnable(GL_TEXTURE_2D);
	for(int i = 0; w[i]; i++) {
		Glyph *p = load_char(w[i]);
		float l = x + p->x*a, t = y + size*0.36f - p->y*a;
		float r = l + p->w*a, b = t + p->h*a;
		if(p->w > 0) {
			glBindTexture(GL_TEXTURE_2D, p->texture);
			glBegin(GL_QUADS);
			glTexCoord2f(0,0); glVertex2f(l,t);
			glTexCoord2f(1,0); glVertex2f(r,t);
			glTexCoord2f(1,1); glVertex2f(r,b);
			glTexCoord2f(0,1); glVertex2f(l,b);
			glEnd();
		}
		x += p->advance*a;
	}
	glDisable(GL_TEXTURE_2D);
}
