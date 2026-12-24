#ifndef GRAPH_H
#define GRAPH_H

#define MAX 8
#define INF 100000000
#define WIDTH 1120
#define HEIGHT 660

enum { BFS, DFS, DIJKSTRA };

// 1回の操作が終わったときの状態
typedef struct {
	int k, h;                   // 今の頂点と追加・更新した頂点
	int order[MAX], count;      // 訪問順序（ダイクストラ法では確定順序）
	int list[MAX], size;        // キュー、スタック、最後の最短経路
	int D[MAX], prev[MAX];
	char message[128];
} Step;

extern int graph[MAX][MAX], N, mode, s, g;
extern Step history[];
extern int total, pos, playing, speed;
extern const int picker_x[2];
extern float slide[2];
extern const char *names[];

void search(void);
void print_step(int i);
void draw(void);
int vertex_at(int x, int y);

#endif
