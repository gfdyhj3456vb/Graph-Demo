#include "../include/graph.h"

/* ---------- 栈操作 ---------- */
void initStack(Stack *s) {
    s->top = -1;
}

int push(Stack *s, int v) {
    if (s->top >= MAX_VERTICES - 1)
        return 0;
    s->data[++(s->top)] = v;
    return 1;
}

int pop(Stack *s) {
    if (s->top < 0)
        return -1;
    return s->data[(s->top)--];
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isInStack(Stack *s, int v) {
    for (int i = 0; i <= s->top; i++)
        if (s->data[i] == v)
            return 1;
    return 0;
}

/* ---------- 图基本操作 ---------- */
void initGraph(Graph *g) {
    g->vertexCount = 0;
    g->edgeCount = 0;
}

int addVertex(Graph *g, const char *name) {
    if (g->vertexCount >= MAX_VERTICES) {
        printf("错误：景点数量已达上限！\n");
        return 0;
    }
    strcpy(g->vertices[g->vertexCount].name, name);
    g->vertices[g->vertexCount].firstEdge = NULL;
    g->vertexCount++;
    return 1;
}

int getVertexIndex(Graph *g, const char *name) {
    for (int i = 0; i < g->vertexCount; i++)
        if (strcmp(g->vertices[i].name, name) == 0)
            return i;
    return -1;
}

void addEdge(Graph *g, int u, int v, int weight) {
    EdgeNode *n1 = (EdgeNode *)malloc(sizeof(EdgeNode));
    n1->adjVex = v;
    n1->weight = weight;
    n1->next = g->vertices[u].firstEdge;
    g->vertices[u].firstEdge = n1;

    EdgeNode *n2 = (EdgeNode *)malloc(sizeof(EdgeNode));
    n2->adjVex = u;
    n2->weight = weight;
    n2->next = g->vertices[v].firstEdge;
    g->vertices[v].firstEdge = n2;

    g->edgeCount++;
}

void freeGraph(Graph *g) {
    for (int i = 0; i < g->vertexCount; i++) {
        EdgeNode *p = g->vertices[i].firstEdge;
        while (p) {
            EdgeNode *t = p;
            p = p->next;
            free(t);
        }
    }
    g->vertexCount = 0;
    g->edgeCount = 0;
}
