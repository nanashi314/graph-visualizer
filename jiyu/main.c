//	main.c
//	自由演習　グラフ探索の可視化

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <GL/freeglut.h>
#include "graph.h"

void init_font(void);
int pos, playing, speed = 1;
int interval[] = {2000, 1000, 500, 250};
int start_time, play_time, dragging;
float scale = 1;
int left, top;
const int picker_x[] = {828, 1012};	// 始点、終点
float slide[2];

void move_to(int i) {
	if(i < 0 || i >= total) return;
	pos = i;
	start_time = play_time = glutGet(GLUT_ELAPSED_TIME);
	if(pos == total-1) playing = 0;
	print_step(pos);
	glutPostRedisplay();
}

void reset(void) {
	playing = 0;
	slide[0] = slide[1] = 0;
	search();
	printf("\n--- %s ---\n", names[mode]);
	move_to(0);
}

void play(void) {
	if(pos == total-1) move_to(0);
	playing = !playing;
	play_time = glutGet(GLUT_ELAPSED_TIME);
}

void change_mode(int m) {
	mode = m;
	if(mode == DIJKSTRA && s >= 6) s = 0;
	reset();
}

void timer(int value) {
	(void)value;
	int now = glutGet(GLUT_ELAPSED_TIME);
	for(int i = 0; i < 2; i++) {
		slide[i] *= 0.78f;
		if(-0.01f < slide[i] && slide[i] < 0.01f) slide[i] = 0;
	}
	if(playing && now-play_time >= interval[speed]) move_to(pos+1);
	if(now-start_time <= 500) glutPostRedisplay();
	glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
	(void)x; (void)y;
	if(key == 27 || key == 'q') glutLeaveMainLoop();
	if(key >= '1' && key <= '3') change_mode(key-'1');
	if(key == ' ') play();
	if(key == 'r') reset();
	if(key == 13) { playing = 0; move_to(pos+1); }
	if((key == '+' || key == '=') && speed < 3) speed++;
	if(key == '-' && speed > 0) speed--;
	glutPostRedisplay();
}

void special(int key, int x, int y) {
	(void)x; (void)y;
	playing = 0;
	if(key == GLUT_KEY_LEFT) move_to(pos-1);
	if(key == GLUT_KEY_RIGHT) move_to(pos+1);
	if(key == GLUT_KEY_HOME) move_to(0);
	if(key == GLUT_KEY_END) move_to(total-1);
	glutPostRedisplay();
}

void seek(int x) {
	int i = (x-300)*(total-1)/455.0 + 0.5;
	if(i < 0) i = 0;
	if(i >= total) i = total-1;
	if(i != pos) move_to(i);
}

void motion(int x, int y) {
	(void)y;
	if(dragging) seek((x-left)/scale);
}

void mouse(int button, int state, int x, int y) {
	if(state == GLUT_UP) { dragging = 0; return; }
	x = (x-left)/scale;
	y = (y-top)/scale;
	if(x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;

	int v = vertex_at(x, y);
	if(v >= 0) {
		if(button == GLUT_LEFT_BUTTON) s = v;
		else if(button == GLUT_RIGHT_BUTTON && mode == DIJKSTRA) g = v;
		else return;
		reset();
		return;
	}
	if(button != GLUT_LEFT_BUTTON) return;
	if(y >= 22 && y <= 80) {
		if(x >= 44 && x < 350) change_mode(x < 134 ? BFS : x < 229 ? DFS : DIJKSTRA);
		// 左右の数字をクリックすると、その数字が中央に来る
		for(int i = 0; i < (mode == DIJKSTRA ? 2 : 1); i++) {
			int dx = x - picker_x[i];
			if(abs(y-50) > 22 || abs(dx) < 20 || abs(dx) > 60) continue;
			int d = dx < 0 ? -1 : 1;
			if(i == 0) s = (s + d + N) % N;
			else g = (g + d + N) % N;
			reset();
			slide[i] = d;
		}
	}
	if(y >= 576 && y <= 620 && x >= 288 && x <= 767) {
		dragging = 1;
		playing = 0;
		seek(x);
	}
	if(y >= 568 && y <= 628) {
		if(x >= 44 && x < 99) reset();
		if(x >= 99 && x < 150) { playing = 0; move_to(pos-1); }
		if(x >= 150 && x < 211) play();
		if(x >= 211 && x < 268) { playing = 0; move_to(pos+1); }
		if(x >= 858 && x < 1082) speed = (x-858)/56;
	}
	glutPostRedisplay();
}

void reshape(int w, int h) {
	if(w < 1 || h < 1) return;
	scale = (float)w / WIDTH;
	if(h < HEIGHT*scale) scale = (float)h / HEIGHT;
	left = (w-WIDTH*scale)/2;
	top = (h-HEIGHT*scale)/2;
	glViewport(left, top, WIDTH*scale, HEIGHT*scale);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, WIDTH, HEIGHT, 0, -1, 1);
	glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv) {
	// ウィンドウを開かずに実行する場合：./graph --cui bfs 0
	if(argc > 1) {
		if(argc < 3 || strcmp(argv[1], "--cui") != 0) return 1;
		if(strcmp(argv[2], "bfs") == 0) mode = BFS;
		else if(strcmp(argv[2], "dfs") == 0) mode = DFS;
		else if(strcmp(argv[2], "dijkstra") == 0) mode = DIJKSTRA;
		else return 1;
		if(argc > 3) s = atoi(argv[3]);
		if(argc > 4) g = atoi(argv[4]);
		if(s < 0 || s >= (mode == DIJKSTRA ? 6 : 8) || g < 0 || g >= 6) return 1;
		search();
		for(int i = 0; i < total; i++) print_step(i);
		return 0;
	}

	glutInit(&argc, argv);
	glutSetOption(GLUT_MULTISAMPLE, 4);
	glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_MULTISAMPLE);
	glutInitWindowPosition(60, 60);
	glutInitWindowSize(WIDTH, HEIGHT);
	glutCreateWindow("Graph Search  |  BFS  DFS  Dijkstra");
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	init_font();
	glutDisplayFunc(draw);
	glutReshapeFunc(reshape);
	glutKeyboardFunc(keyboard);
	glutSpecialFunc(special);
	glutMouseFunc(mouse);
	glutMotionFunc(motion);
	reset();
	glutTimerFunc(16, timer, 0);
	glutMainLoop();
	return 0;
}
