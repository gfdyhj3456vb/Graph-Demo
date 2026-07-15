#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_VERTICES 20
#define INF 32767
#define NAME_LEN 50

/* ---------- 边结点（邻接表） ---------- */
typedef struct EdgeNode {
    int adjVex;
    int weight;
    struct EdgeNode *next;
} EdgeNode;

/* ---------- 顶点结点 ---------- */
typedef struct VertexNode {
    char name[NAME_LEN];
    EdgeNode *firstEdge;
} VertexNode, AdjList[MAX_VERTICES];

/* ---------- 图 ---------- */
typedef struct {
    AdjList vertices;
    int vertexCount;
    int edgeCount;
} Graph;

/* ---------- 栈（用于算法辅助） ---------- */
typedef struct {
    int data[MAX_VERTICES];
    int top;
} Stack;

/* ---------- 栈操作 ---------- */
void initStack(Stack *s);
int push(Stack *s, int v);
int pop(Stack *s);
int isEmpty(Stack *s);
int isInStack(Stack *s, int v);

/* ---------- 图基本操作 ---------- */
void initGraph(Graph *g);
int addVertex(Graph *g, const char *name);
int getVertexIndex(Graph *g, const char *name);
void addEdge(Graph *g, int u, int v, int weight);
void freeGraph(Graph *g);

#endif /* GRAPH_H */
