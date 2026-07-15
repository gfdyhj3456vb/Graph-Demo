#include "../include/ui.h"
#include "../include/algo.h"
#include "../include/graph.h"
/* ---------- 主菜单 ---------- */
void printMenu() {
    printf("\n");
    printf("============================================\n");
    printf("       景区景点管理系统\n");
    printf("============================================\n");
    printf("  1. 创建景区景点分布图\n");
    printf("  2. 展示景区景点分布图（邻接矩阵）\n");
    printf("  3. 输出导游线路图（DFS）\n");
    printf("  4. 判断导游路线中是否存在回路\n");
    printf("  5. 查询两个景点间的最短路径（Dijkstra）\n");
    printf("  6. 景点信息查询\n");
    printf("  7. 全景点最短路径一览（Floyd）\n");
    printf("  0. 退出系统\n");
    printf("============================================\n");
    printf("请输入选项：");
}

/* ---------- 功能1：创建景区景点分布图 ---------- */
void createScenicGraph(Graph *g) {
    int n, m;
    char name[NAME_LEN], n1[NAME_LEN], n2[NAME_LEN];
    int w;

    freeGraph(g);
    initGraph(g);

    printf("\n========== 创建景区景点分布图 ==========\n");
    printf("请输入景点数量：");
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++) {
        printf("请输入第 %d 个景点名称：", i + 1);
        fgets(name, NAME_LEN, stdin);
        name[strcspn(name, "\n")] = 0;
        addVertex(g, name);
    }

    printf("\n请输入路径数量：");
    scanf("%d", &m);
    getchar();

    printf("\n请输入每条路径 起点 终点 距离：\n");
    for (int i = 0; i < m; i++) {
        printf("第 %d 条：", i + 1);
        scanf("%s %s %d", n1, n2, &w);
        getchar();

        int u = getVertexIndex(g, n1);
        int v = getVertexIndex(g, n2);

        if (u == -1 || v == -1) {
            printf("错误：景点名称不存在！\n");
            i--;
            continue;
        }
        if (u == v) {
            printf("错误：起点和终点不能相同！\n");
            i--;
            continue;
        }
        addEdge(g, u, v, w);
    }

    printf("\n创建成功！共 %d 个景点，%d 条路径。\n",
           g->vertexCount, g->edgeCount);
}

/* ---------- 功能2：展示邻接矩阵 ---------- */
void displayAdjMatrix(Graph *g) {
    printf("\n========== 景区景点分布图（邻接矩阵） ==========\n\n");
    if (g->vertexCount == 0) {
        printf("当前没有景点数据，请先创建景区分布图。\n");
        return;
    }

    int mat[MAX_VERTICES][MAX_VERTICES];
    for (int i = 0; i < g->vertexCount; i++) {
        for (int j = 0; j < g->vertexCount; j++)
            mat[i][j] = INF;
        mat[i][i] = 0;
    }

    for (int i = 0; i < g->vertexCount; i++) {
        EdgeNode *p = g->vertices[i].firstEdge;
        while (p) {
            mat[i][p->adjVex] = p->weight;
            p = p->next;
        }
    }

    printf("%-12s", "");
    for (int i = 0; i < g->vertexCount; i++)
        printf("%-12s", g->vertices[i].name);
    printf("\n");

    for (int i = 0; i < g->vertexCount; i++) {
        printf("%-12s", g->vertices[i].name);
        for (int j = 0; j < g->vertexCount; j++) {
            if (mat[i][j] == INF)
                printf("%-12s", "∞");
            else
                printf("%-12d", mat[i][j]);
        }
        printf("\n");
    }
}

/* ---------- 功能3：DFS 导游线路图 ---------- */
void generateTourGuideRoute(Graph *g) {
    if (g->vertexCount == 0) {
        printf("\n错误：当前没有景点数据，请先创建景区分布图！\n");
        return;
    }
    char name[NAME_LEN];
    printf("\n========== 输出导游线路图（DFS遍历） ==========\n");
    printf("请输入起始景点名称：");
    scanf("%s", name);
    getchar();

    int s = getVertexIndex(g, name);
    if (s == -1) {
        printf("错误：景点「%s」不存在！\n", name);
        return;
    }

    int visited[MAX_VERTICES] = {0};
    Stack path;
    initStack(&path);

    dfsUtil(g, s, visited, &path);

    for (int i = 0; i < g->vertexCount; i++)
        if (!visited[i])
            dfsUtil(g, i, visited, &path);

    printf("\n导游线路（访问顺序）：\n  ");
    for (int i = 0; i <= path.top; i++) {
        if (i > 0) printf(" → ");
        printf("%s", g->vertices[path.data[i]].name);
    }
    printf("\n\n共访问 %d 个景点。\n", path.top + 1);
}

/* ---------- 功能4：判断回路 ---------- */
void detectCycle(Graph *g) {
    if (g->vertexCount == 0) {
        printf("\n错误：当前没有景点数据，请先创建景区分布图！\n");
        return;
    }
    printf("\n========== 判断导游路线中是否存在回路 ==========\n");
    int visited[MAX_VERTICES] = {0}, has = 0;

    for (int i = 0; i < g->vertexCount; i++) {
        if (!visited[i]) {
            Stack cp;
            initStack(&cp);
            if (detectCycleUtil(g, i, visited, -1, &cp)) {
                has = 1;
                printf("\n回路路径：\n  ");
                for (int j = 0; j <= cp.top; j++) {
                    if (j > 0) printf(" → ");
                    printf("%s", g->vertices[cp.data[j]].name);
                }
                printf("\n");
            }
        }
    }
    if (!has)
        printf("\n当前景区分布图中不存在回路。\n");
}

/* ---------- 功能5：Dijkstra 最短路径查询 ---------- */
void dijkstraQuery(Graph *g) {
    if (g->vertexCount == 0) {
        printf("\n错误：当前没有景点数据，请先创建景区分布图！\n");
        return;
    }
    char s1[NAME_LEN], s2[NAME_LEN];
    printf("\n========== 查询两个景点间的最短路径 ==========\n");
    printf("请输入起始景点名称：");
    scanf("%s", s1);
    printf("请输入目标景点名称：");
    scanf("%s", s2);
    getchar();

    int st = getVertexIndex(g, s1);
    int ed = getVertexIndex(g, s2);

    if (st == -1) { printf("错误：景点「%s」不存在！\n", s1); return; }
    if (ed == -1) { printf("错误：景点「%s」不存在！\n", s2); return; }
    if (st == ed) { printf("起始景点和目标景点相同，距离为 0。\n"); return; }

    int dist[MAX_VERTICES], prev[MAX_VERTICES];
    dijkstraAlgo(g, st, dist, prev);

    if (dist[ed] == INF) {
        printf("\n「%s」到「%s」不存在连通路径。\n", s1, s2);
        return;
    }

    int path[MAX_VERTICES], len = 0, cur = ed;
    while (cur != -1) {
        path[len++] = cur;
        cur = prev[cur];
    }

    printf("\n最短路径（Dijkstra算法）：\n");
    printf("  路径：");
    for (int i = len - 1; i >= 0; i--) {
        if (i < len - 1) printf(" → ");
        printf("%s", g->vertices[path[i]].name);
    }
    printf("\n  最短距离：%d\n", dist[ed]);
}

/* ---------- 功能6：景点信息查询 ---------- */
void querySpotInfo(Graph *g) {
    if (g->vertexCount == 0) {
        printf("\n当前没有景点数据。\n");
        return;
    }
    printf("\n========== 景点信息查询 ==========\n");
    printf("\n所有景点列表：\n");
    for (int i = 0; i < g->vertexCount; i++)
        printf("  %d. %s\n", i + 1, g->vertices[i].name);

    char name[NAME_LEN];
    printf("\n请输入要查询详情的景点名称：");
    scanf("%s", name);
    getchar();

    int idx = getVertexIndex(g, name);
    if (idx == -1) {
        printf("景点「%s」不存在！\n", name);
        return;
    }

    printf("\n「%s」的详细信息：\n", g->vertices[idx].name);
    printf("  编号：%d\n", idx + 1);
    printf("  直接相连的景点：\n");
    EdgeNode *p = g->vertices[idx].firstEdge;
    if (!p)
        printf("    （无直接相连的景点）\n");
    else
        while (p) {
            printf("    %s (距离: %d)\n",
                   g->vertices[p->adjVex].name, p->weight);
            p = p->next;
        }
}

/* ---------- 功能7：全景点最短路径一览 ---------- */
void allPairsShortestPath(Graph *g) {
    if (g->vertexCount == 0) {
        printf("\n当前没有景点数据。\n");
        return;
    }
    printf("\n========== 全景点最短路径一览（Floyd算法） ==========\n\n");

    int dist[MAX_VERTICES][MAX_VERTICES];
    floydAlgo(g, dist);

    int n = g->vertexCount;
    printf("%-12s", "");
    for (int i = 0; i < n; i++)
        printf("%-12s", g->vertices[i].name);
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%-12s", g->vertices[i].name);
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == INF)
                printf("%-12s", "∞");
            else
                printf("%-12d", dist[i][j]);
        }
        printf("\n");
    }
}
