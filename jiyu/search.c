//	search.c
//	演習1～3の探索を行い、途中の状態を記録する

#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "graph.h"

int graph[MAX][MAX], N, mode, s, g = 5;
Step history[64], now;
int total;
const char *names[] = {"BFS", "DFS", "Dijkstra"};

void save(int k, int h) {
	now.k = k;
	now.h = h;
	history[total++] = now;
}

// コピーから取り出すので、探索で使っているキューは変わらない
void save_queue(Queue Q, int k, int h) {
	now.size = 0;
	while(!queue_is_empty(&Q)) now.list[now.size++] = dequeue(&Q);
	save(k, h);
}

void save_stack(Stack S, int k, int h) {
	now.size = 0;
	while(!stack_is_empty(&S)) {
		if(now.size == MAX) exit(1);
		now.list[now.size++] = stack_pop(&S);
	}
	save(k, h);
}

void bfs(int graph[][MAX], int N, int s) {
	int InQ[MAX], C[MAX];
	Queue Q;

	for(int i = 0; i < N; i++) {InQ[i] = 0; C[i] = 0;}
	queue_init(&Q);
	enqueue(&Q, s);
	sprintf(now.message, "始点 %d をキューに追加", s);
	save_queue(Q, -1, s);

	while(!queue_is_empty(&Q)) {
		int k = dequeue(&Q);
		C[k] = 1;
		now.order[now.count++] = k;
		sprintf(now.message, "%d を取り出して訪問", k);
		save_queue(Q, k, -1);

		for(int h = 0; h < N; h++) if(graph[k][h]) {
			if(InQ[h] == 0 && C[h] == 0) {
				enqueue(&Q, h);
				InQ[h] = 1;
				now.prev[h] = k;
				sprintf(now.message, "%d から %d をキューに追加", k, h);
				save_queue(Q, k, h);
			}
		}
	}
}

void dfs(int graph[][MAX], int N, int s) {
	int C[MAX];
	Stack S;

	for(int i = 0; i < N; i++) { C[i] = 0; }
	stack_init(&S);
	stack_push(&S, s);
	sprintf(now.message, "始点 %d をスタックに積む", s);
	save_stack(S, -1, s);

	while(!stack_is_empty(&S)) {
		int k = stack_pop(&S);
		if(C[k] == 0) {
			C[k] = 1;
			now.order[now.count++] = k;
			sprintf(now.message, "%d を取り出して訪問", k);
			save_stack(S, k, -1);
			for(int h = N-1; h >= 0; h--) if(graph[k][h]) {
				if(C[h] == 0) {
					stack_push(&S, h);
					now.prev[h] = k;
					sprintf(now.message, "%d から %d をスタックに積む", k, h);
					save_stack(S, k, h);
				}
			}
		}
	}
}

void dijkstra(int graph[][MAX], int N, int s, int *D, int *prev) {
	int S[MAX];	// 確定済みかどうか
	for(int i = 0; i < N; i++) {
		S[i] = 0;
		D[i] = INF;
		prev[i] = -1;
	}
	D[s] = 0;
	sprintf(now.message, "始点 %d の距離を 0 に設定", s);
	save(-1, s);

	for(int i = 0; i < N; i++) {
		int k = -1;
		for(int j = 0; j < N; j++) {
			if(S[j]) continue;
			if(k == -1 || D[j] < D[k]) k = j;
		}
		if(k == -1 || D[k] == INF) break;
		S[k] = 1;
		now.order[now.count++] = k;
		sprintf(now.message, "頂点 %d の距離を %d に確定", k, D[k]);
		save(k, -1);

		for(int j = 0; j < N; j++) {
			if(graph[k][j] && !S[j]) {
				if(D[j] > D[k] + graph[k][j]) {
					D[j] = D[k] + graph[k][j];
					prev[j] = k;
					sprintf(now.message, "D[%d] = %d + %d = %d", j, D[k], graph[k][j], D[j]);
					save(k, j);
				}
			}
		}
	}

	if(D[g] == INF) {
		sprintf(now.message, "到達不能");
		save(-1, -1);
		return;
	}
	Stack path;
	stack_init(&path);
	for(int cur = g; cur != -1; cur = prev[cur]) stack_push(&path, cur);
	sprintf(now.message, "最短距離 = %d", D[g]);
	save_stack(path, -1, -1);
}

void search(void) {
	// 配布資料の図1と図2を使う
	N = mode == DIJKSTRA ? 6 : 8;
	const char *file_name = mode == DIJKSTRA ? "graph_weighted.txt" : "graph.txt";
	char path[64];
	sprintf(path, "../%s", file_name);
	FILE *fp = fopen(path, "r");
	if(fp == NULL) fp = fopen(file_name, "r");
	if(fp == NULL) { perror(file_name); exit(1); }
	for(int i = 0; i < N; i++) {
		for(int j = 0; j < N; j++) {
			if(fscanf(fp, "%d", &graph[i][j]) != 1) exit(1);
		}
	}
	fclose(fp);

	total = 0;
	now = (Step){0};
	for(int i = 0; i < N; i++) now.prev[i] = -1;
	if(mode == BFS) bfs(graph, N, s);
	if(mode == DFS) dfs(graph, N, s);
	if(mode == DIJKSTRA) dijkstra(graph, N, s, now.D, now.prev);
	else {
		sprintf(now.message, "%d 頂点の訪問が完了", now.count);
		save(-1, -1);
	}
}

// Step 1：画面に表示する内容をターミナルでも確認する
void print_step(int i) {
	Step *p = &history[i];
	printf("%2d  %s\n", i+1, p->message);
	if(mode == DIJKSTRA) {
		printf("    D = [");
		for(int j = 0; j < N; j++) {
			if(p->D[j] == INF) printf(" INF");
			else printf(" %d", p->D[j]);
		}
		printf(" ]  S =");
	} else {
		printf("    %s = [", mode == BFS ? "Queue" : "Stack");
		for(int j = 0; j < p->size; j++) printf(" %d", p->list[j]);
		printf(" ]  訪問順序 =");
	}
	for(int j = 0; j < p->count; j++) printf(" %d", p->order[j]);
	printf("\n");
	if(mode == DIJKSTRA && i == total-1 && p->size > 0) {
		printf("    最短経路 = %d", s);
		for(int j = 1; j < p->size; j++) printf(" → %d", p->list[j]);
		printf("\n");
	}
	fflush(stdout);
}
