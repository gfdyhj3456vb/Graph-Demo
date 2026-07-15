#include "../include/ui.h"
#include "../include/algo.h"
#include "../include/graph.h"
#include <windows.h>
/* ---------- 载入示例数据 ---------- */

void initSampleData(Graph *g) {
    const char *spots[] = {"大门","碧玉潭","红叶林","赏花园",
                           "飞云石","九曲桥","白虎岩","观月阁"};
    for (int i = 0; i < 8; i++)
        addVertex(g, spots[i]);

    int edges[][3] = {
        {0,1,50}, {0,2,80}, {0,3,120},
        {1,4,60}, {2,5,70}, {3,5,90},
        {4,6,100}, {5,7,110}, {6,7,40}
    };
    for (int i = 0; i < 9; i++)
        addEdge(g, edges[i][0], edges[i][1], edges[i][2]);

    printf("\n已载入示例数据：8个景点、9条路径。\n");
}

/* ---------- 主函数 ---------- */
int main() {
    SetConsoleOutputCP(936); 

    Graph g;
    initGraph(&g);

    printf("============================================\n");
    printf("         景区景点管理系统\n");
    printf("============================================\n");

    printf("\n是否载入示例数据（大门、碧玉潭等8个景点）？(y/n)：");
    char c;
    scanf("%c", &c);
    getchar();
    if (c == 'y' || c == 'Y')
        initSampleData(&g);

    int opt;
    do {
        printMenu();
        scanf("%d", &opt);
        getchar();

        switch (opt) {
            case 1: createScenicGraph(&g); break;
            case 2: displayAdjMatrix(&g); break;
            case 3: generateTourGuideRoute(&g); break;
            case 4: detectCycle(&g); break;
            case 5: dijkstraQuery(&g); break;
            case 6: querySpotInfo(&g); break;
            case 7: allPairsShortestPath(&g); break;
            case 0: printf("\n感谢使用景区景点管理系统，再见！\n"); break;
            default: printf("无效选项，请重新输入！\n");
        }
    } while (opt != 0);

    freeGraph(&g);
    return 0;
}
