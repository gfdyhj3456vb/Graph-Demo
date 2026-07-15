#include "../include/algo.h"

/* ---------- DFS 遍历 ---------- */
void dfsUtil(Graph *g, int v, int visited[], Stack *path) {
    visited[v] = 1;
    push(path, v);
    EdgeNode *p = g->vertices[v].firstEdge;
    while (p) {
        if (!visited[p->adjVex])
            dfsUtil(g, p->adjVex, visited, path);
        p = p->next;
    }
}

/* ---------- 回路检测（递归，捕获回路路径） ---------- */
int detectCycleUtil(Graph *g, int v, int visited[], int parent, Stack *cp) {
    visited[v] = 1;
    push(cp, v);
    EdgeNode *p = g->vertices[v].firstEdge;
    while (p) {
        if (!visited[p->adjVex]) {
            if (detectCycleUtil(g, p->adjVex, visited, v, cp))
                return 1;
        } else if (p->adjVex != parent && isInStack(cp, p->adjVex)) {
            int pos = -1;
            for (int i = 0; i <= cp->top; i++)
                if (cp->data[i] == p->adjVex) { pos = i; break; }
            if (pos >= 0) {
                int len = cp->top - pos + 1, tmp[MAX_VERTICES];
                for (int i = 0; i < len; i++) tmp[i] = cp->data[pos + i];
                initStack(cp);
                for (int i = 0; i < len; i++) push(cp, tmp[i]);
                push(cp, p->adjVex);
            }
            return 1;
        }
        p = p->next;
    }
    pop(cp);
    return 0;
}

/* ---------- Dijkstra 最短路径 ---------- */
void dijkstraAlgo(Graph *g, int start, int dist[], int prev[]) {
    int visited[MAX_VERTICES] = {0};

    for (int i = 0; i < g->vertexCount; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[start] = 0;

    for (int count = 0; count < g->vertexCount - 1; count++) {
        int minDist = INF, u = -1;
        for (int i = 0; i < g->vertexCount; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }
        if (u == -1) break;
        visited[u] = 1;

        EdgeNode *p = g->vertices[u].firstEdge;
        while (p) {
            int v = p->adjVex;
            if (!visited[v] && dist[u] + p->weight < dist[v]) {
                dist[v] = dist[u] + p->weight;
                prev[v] = u;
            }
            p = p->next;
        }
    }
}

/* ---------- Floyd 全源最短路径 ---------- */
void floydAlgo(Graph *g, int dist[MAX_VERTICES][MAX_VERTICES]) {
    int n = g->vertexCount;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            dist[i][j] = INF;
        dist[i][i] = 0;
    }

    for (int i = 0; i < n; i++) {
        EdgeNode *p = g->vertices[i].firstEdge;
        while (p) {
            dist[i][p->adjVex] = p->weight;
            p = p->next;
        }
    }

    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] < INF && dist[k][j] < INF
                    && dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
}
