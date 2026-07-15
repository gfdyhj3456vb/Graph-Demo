#ifndef ALGO_H
#define ALGO_H

#include "graph.h"

/* DFS 遍历（从顶点 v 开始，路径顺序存入 path） */
void dfsUtil(Graph *g, int v, int visited[], Stack *path);

/* DFS 回路检测（递归，检测到回路时将回路顶点存入 cp） */
int detectCycleUtil(Graph *g, int v, int visited[], int parent, Stack *cp);

/* Dijkstra 最短路径（计算 start 到所有顶点的最短距离） */
void dijkstraAlgo(Graph *g, int start, int dist[], int prev[]);

/* Floyd 全源最短路径 */
void floydAlgo(Graph *g, int dist[MAX_VERTICES][MAX_VERTICES]);

#endif /* ALGO_H */
