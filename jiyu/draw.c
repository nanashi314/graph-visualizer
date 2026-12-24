//	draw.c
//	グラフと探索途中の配列を表示する

#include <math.h>
#include <GL/freeglut.h>
#include "graph.h"

void text(float x, float y, int size, int center, const char *fmt, ...);
extern int start_time, interval[];

#define BLACK 25
#define GRAY 104
#define LIGHT 197
#define WHITE 255

// 配布資料の図1と図2
int vx[][MAX] = {{346,186,506,97,275,417,595,186}, {92,254,254,442,442,604}};
int vy[][MAX] = {{143,259,259,375,375,375,375,491}, {316,174,458,174,458,316}};
static int *X, *Y, done[MAX], pending[MAX], route[MAX];
static Step *p;
static float t;

static void color(int c) {
	glColor3ub(c,c,c);
}

static void circle(float x, float y, float r, int c) {
	color(c);
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(x,y);
	for(int i = 0; i <= 64; i++) {
		float a = i * 6.2831853 / 64;
		glVertex2f(x+r*cosf(a), y+r*sinf(a));
	}
	glEnd();
}

static void line(float x, float y, float a, float b, float width, int c) {
	float d = hypotf(a-x,b-y);
	if(d == 0) return;
	float dx = (b-y)*width/(2*d), dy = (x-a)*width/(2*d);
	color(c);
	glBegin(GL_QUADS);
	glVertex2f(x+dx,y+dy); glVertex2f(x-dx,y-dy);
	glVertex2f(a-dx,b-dy); glVertex2f(a+dx,b+dy);
	glEnd();
}

int vertex_at(int x, int y) {
	int m = mode == DIJKSTRA;
	for(int i = 0; i < N; i++) {
		if(hypotf(x-vx[m][i], y-vy[m][i]) <= 32) return i;
	}
	return -1;
}

static void draw_edges(void) {
	for(int i = 0; i < N; i++) for(int j = i+1; j < N; j++) if(graph[i][j]) {
		int c = LIGHT;
		int width = 2;
		if(p->prev[j] == i || p->prev[i] == j) {
			c = done[i] && done[j] ? BLACK : GRAY;
			width = 3;
		}
		if(mode == DIJKSTRA && pos == total-1) {
			c = route[i] && route[j] && (p->prev[j] == i || p->prev[i] == j) ? BLACK : LIGHT;
			width = c == BLACK ? 5 : 2;
		}
		line(X[i],Y[i],X[j],Y[j],width,c);
		if(mode == DIJKSTRA) {
			int x = (X[i]+X[j])/2, y = (Y[i]+Y[j])/2;
			circle(x,y,18,WHITE);
			color(c == LIGHT ? GRAY : BLACK);
			text(x,y,17,1,"%d",graph[i][j]);
		}
	}
	int k = p->k, h = p->h;
	if(k >= 0 && h >= 0 && t < 1) {
		circle(X[k]+(X[h]-X[k])*t,Y[k]+(Y[h]-Y[k])*t,6,BLACK);
	}
}

static void draw_graph(void) {
	draw_edges();
	for(int i = 0; i < N; i++) {
		int x = X[i], y = Y[i];
		int c = done[i] ? BLACK : pending[i] ? 222 : WHITE;
		if(mode == DIJKSTRA && pos == total-1) c = route[i] ? BLACK : WHITE;
		if(i == p->k || (p->k == -1 && i == p->h)) {
			circle(x,y,38+(1-t)*5,BLACK);
			circle(x,y,35+(1-t)*5,WHITE);
		}
		circle(x,y,29,c == WHITE ? LIGHT : BLACK);
		circle(x,y,27,c);
		color(c == BLACK ? WHITE : BLACK);
		text(x,y,22,1,"%d",i);
	}
}

static void arrow(int x, int y, int d, int c) {
	line(x,y,x+24*d,y,2,c);
	line(x+17*d,y-6,x+24*d,y,2,c);
	line(x+17*d,y+6,x+24*d,y,2,c);
}

static void item(float x, int v, int first) {
	color(first ? BLACK : 235);
	glRectf(x,294,x+44,338);
	color(first ? WHITE : BLACK);
	text(x+22,316,19,1,"%d",v);
}

// キューは右から入れて左から出す。スタックは左側で出し入れする。
static void draw_items(void) {
	int in = p->h >= 0, out = p->h < 0 && p->k >= 0;
	float a = t*t*(3-2*t);
	float shift = 50*(1-a);

	if(out && t < 1) item(793-50*a,p->k,1);
	for(int i = 0; i < p->size; i++) {
		float x = 793+50*i;
		if(out) x += shift;
		if(in && mode == DFS) x -= shift;
		if(in && mode == BFS && i == p->size-1) x += (995-x)*(1-a);
		item(x,p->list[i],i == 0);
	}

	// 枠の外に出た部分を隠す
	color(WHITE);
	glRecti(730,290,786,342);
	glRecti(994,290,1042,342);
	line(786,288,994,288,2,LIGHT);
	line(786,344,994,344,2,LIGHT);
	if(mode == DFS) line(994,287,994,345,2,LIGHT);

	int y = mode == DFS ? 331 : 316;
	arrow(774,y,-1,out ? BLACK : 145);
	if(mode == BFS) arrow(1030,316,-1,in ? BLACK : 145);
	else arrow(750,301,1,in ? BLACK : 145);
}

static void draw_list(void) {
	color(BLACK);
	if(pos == total-1) text(716,192,24,0,"探索完了");
	else if(p->h >= 0) text(716,192,24,0,mode == BFS ? "enqueue(%d)" : "push(%d)",p->h);
	else text(716,192,24,0,mode == BFS ? "dequeue()  →  %d" : "pop()  →  %d",p->k);

	color(GRAY);
	text(716,264,16,0,mode == BFS ? "キュー" : "スタック");
	text(716,391,16,0,"訪問順序");
	draw_items();
	for(int i = 0; i < N; i++) {
		int x = 735+i*44;
		color(BLACK);
		if(i < p->count) text(x,440,20,1,"%d",p->order[i]);
		else circle(x,440,2,LIGHT);
	}
}

static void draw_table(void) {
	color(GRAY);
	text(802,145,16,1,"頂点");
	text(972,145,16,1,"距離");
	line(716,168,1058,168,1,LIGHT);
	for(int i = 0; i < N; i++) {
		int y = 191+i*46;
		if(i == p->k || route[i]) {
			color(235);
			glRecti(716,y-22,1058,y+22);
		}
		color(done[i] ? BLACK : GRAY);
		text(802,y,17,1,"%d",i);
		if(i == p->h) {
			color(BLACK); glRecti(946,y-16,998,y+16);
			color(WHITE);
		}
		if(p->D[i] == INF) text(972,y,17,1,"∞");
		else text(972,y,17,1,"%d",p->D[i]);
	}
	line(716,444,1058,444,1,LIGHT);
	color(GRAY);
	if(pos == total-1) {
		if(p->size == 0) {
			text(716,480,16,0,"到達不能");
			return;
		}
		text(716,480,16,0,"最短経路");
		text(716,516,16,0,"最短距離");
		color(BLACK);
		for(int i = 0; i < p->size; i++) {
			if(i) text(796+i*46,480,16,1,"→");
			text(819+i*46,480,18,1,"%d",p->list[i]);
		}
		text(813,516,18,0,"%d",p->D[g]);
	} else {
		text(716,480,16,0,"確定順序");
		color(BLACK);
		for(int i = 0; i < p->count; i++) text(819+i*46,480,18,1,"%d",p->order[i]);
	}
}

static void choose_vertex(int i, int v, const char *label) {
	int x = picker_x[i];
	color(GRAY); text(x-108,50,16,0,"%s",label);
	circle(x-38,50,22,239);
	circle(x+38,50,22,239);
	glRecti(x-38,28,x+38,72);

	// 中央に近い数字ほど大きく濃くする
	for(int j = -2; j <= 2; j++) {
		float dx = j + slide[i];
		float a = fabsf(dx);
		if(a >= 1.4f) continue;
		color(a <= 1 ? BLACK + 80*a : GRAY + 337*(a-1));
		text(x+39*dx,50,roundf(26-10*a),1,"%d",(v+j+N)%N);
	}
}

static void triangle(int x, int y, int d, int c) {
	color(c);
	glBegin(GL_TRIANGLES);
	glVertex2i(x-d,y-10); glVertex2i(x-d,y+10); glVertex2i(x+d,y);
	glEnd();
}

static void controls(void) {
	int tab[] = {87,182,285};
	for(int i = 0; i < 3; i++) {
		color(mode == i ? BLACK : GRAY);
		text(tab[i],49,19,1,"%s",names[i]);
		if(mode == i) {
			int w = i == DIJKSTRA ? 44 : 24;
			line(tab[i]-w,70,tab[i]+w,70,3,BLACK);
		}
	}
	choose_vertex(0,s,"始点");
	if(mode == DIJKSTRA) choose_vertex(1,g,"終点");

	// 最初に戻る、前へ、再生・停止、次へ
	color(BLACK); glRecti(59,588,62,608);
	triangle(72,598,-8,BLACK);
	triangle(125,598,-8,pos == 0 ? LIGHT : BLACK);
	circle(180,598,26,BLACK);
	if(playing) {
		color(WHITE);
		glRecti(173,589,178,607); glRecti(182,589,187,607);
	} else triangle(182,598,8,WHITE);
	triangle(235,598,8,pos == total-1 ? LIGHT : BLACK);

	int x = 300+455*pos/(total-1);
	line(300,598,755,598,3,220);
	line(300,598,x,598,3,BLACK);
	circle(x,598,7,BLACK);
	color(GRAY); text(806,598,15,1,"%d / %d",pos+1,total);
	const char *speeds[] = {"0.5×","1×","2×","4×"};
	for(int i = 0; i < 4; i++) {
		int a = 886+i*56;
		color(i == speed ? BLACK : GRAY);
		text(a,598,16,1,"%s",speeds[i]);
		if(i == speed) line(a-13,615,a+13,615,2,BLACK);
	}
}

void draw(void) {
	glClearColor(1,1,1,1);
	glClear(GL_COLOR_BUFFER_BIT);
	p = &history[pos];
	X = vx[mode == DIJKSTRA];
	Y = vy[mode == DIJKSTRA];
	t = (glutGet(GLUT_ELAPSED_TIME) - start_time) / 400.0f;
	if(interval[speed] < 400) t *= 400.0f / interval[speed];
	if(t > 1) t = 1;

	for(int i = 0; i < N; i++) {
		done[i] = route[i] = 0;
		pending[i] = mode == DIJKSTRA && p->D[i] != INF;
	}
	for(int i = 0; i < p->count; i++) done[p->order[i]] = 1;
	for(int i = 0; i < p->size; i++) {
		if(mode == DIJKSTRA) route[p->list[i]] = 1;
		else pending[p->list[i]] = 1;
	}

	draw_graph();
	if(mode == DIJKSTRA) draw_table();
	else draw_list();
	controls();
	glutSwapBuffers();
}
