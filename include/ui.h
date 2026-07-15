#ifndef UI_H
#define UI_H

#include "graph.h"

void printMenu();
void createScenicGraph(Graph *g);
void displayAdjMatrix(Graph *g);
void generateTourGuideRoute(Graph *g);
void detectCycle(Graph *g);
void dijkstraQuery(Graph *g);
void querySpotInfo(Graph *g);
void allPairsShortestPath(Graph *g);
void initSampleData(Graph *g);

#endif /* UI_H */
