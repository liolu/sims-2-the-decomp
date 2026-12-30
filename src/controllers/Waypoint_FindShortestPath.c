/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef struct W {
    s32 v;
} W;

typedef struct Node {
    s8 prev;
    s8 next;
    u8 state;
    u8 pad;
    W dist;
} Node;

typedef struct Info {
    u8 pad[0x10];
    struct Info *nb[6];
    s32 cost[6];
    u8 pad2[0x4a - 0x40];
    u8 idx;
} Info;

typedef struct Graph {
    Info *info[32];
    u8 count;
} Graph;

s8 *Mem_NewArray(s32, s32, s32);

/* Computes with Dijkstra the shortest path between points src (start) and dst (goal) of graph g (32 points, 6
 * neighbours). Returns the list, ended by -1. */
s8 *Waypoint_FindShortestPath(Graph *g, s32 goal, s32 start) {
    u8 F[0x2c];
    s8 path[0x24];
    Node nodes[32];
    s32 i;
    s8 openHead;
    s8 best, prev, bestPrev, k;
    s32 j;
    s32 t;
    s32 stepCost;
    s32 oldDist;
    Info *pointInfo;
    Info *neighborInfo;
    Node *neighbor;
    s32 newDist;
    s32 pathLength;
    s8 *result;
    s32 q;
    s32 n2;
    s8 p;

    for (i = 0; i < g->count; i++) {
        nodes[i].prev   = -1;
        nodes[i].next   = -1;
        nodes[i].state  = 0;
        nodes[i].dist.v = 0x7ffffffe;
    }
    nodes[start].state  = 1;
    openHead            = start;
    *(s32 *) (F + 0x8)  = 0;
    *(s32 *) (F + 0x10) = *(s32 *) (F + 0x8);
    nodes[start].dist.v = *(s32 *) (F + 0x10);
    while (openHead != -1) {
        *(s32 *) (F + 0xc)  = 1;
        *(s32 *) (F + 0x14) = *(s32 *) (F + 0xc);
        *(s32 *) (F + 0)    = 0x7ffffffe + *(s32 *) (F + 0x14);
        k                   = openHead;
        best                = -1;
        prev                = -1;
        bestPrev            = -1;
        for (; k != -1; k = nodes[k].next) {
            t                   = *(s32 *) (F + 0);
            *(s32 *) (F + 0x18) = t;
            if (nodes[k].dist.v < t) {
                *(W *) (F + 0x1c) = nodes[k].dist;
                *(s32 *) (F + 0)  = ((W *) (F + 0x1c))->v;
                bestPrev          = prev;
                best              = k;
            }
            prev = k;
        }
        if (best == goal) {
            break;
        }
        if (bestPrev == -1) {
            openHead = nodes[openHead].next;
        } else {
            nodes[bestPrev].next = nodes[best].next;
        }
        nodes[best].state = 2;
        nodes[best].next  = -1;
        for (j = 0; j < 6; j++) {
            pointInfo    = g->info[best];
            neighborInfo = pointInfo->nb[j];
            if (neighborInfo != 0) {
                neighbor            = &nodes[neighborInfo->idx];
                stepCost            = pointInfo->cost[j];
                *(s32 *) (F + 0x20) = stepCost;
                newDist             = nodes[best].dist.v;
                newDist += stepCost;
                *(s32 *) (F + 4) = newDist;
                if (neighbor->state != 2) {
                    oldDist             = neighbor->dist.v;
                    *(s32 *) (F + 0x24) = oldDist;
                    if (newDist < oldDist) {
                        *(s32 *) (F + 0x28) = newDist;
                        neighbor->dist.v    = newDist;
                        neighbor->prev      = best;
                        if (neighbor->state != 1) {
                            neighbor->state = 1;
                            neighbor->next  = openHead;
                            openHead        = neighborInfo->idx;
                        }
                    }
                }
            }
        }
    }
    if (nodes[goal].dist.v == 0x7ffffffe) {
        return 0;
    }
    pathLength = 0;
    for (p = goal; p != -1; p = nodes[p].prev) {
        path[pathLength] = p;
        pathLength++;
    }
    result = Mem_NewArray(pathLength - 1, 3, 4);
    n2     = pathLength - 2;
    for (q = 0; q < n2; q++) {
        result[q] = path[n2 - q];
    }
    result[pathLength - 2] = -1;
    return result;
}
