#ifndef __ANSWER09_H__
#define __ANSWER09_H__

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>


struct edge {
	int target;
	int *weights;
	struct edge *next;
};

struct tnode {
	int label;
	int distance;
	int predecessor;
};

struct graph_info {
	int V;
	int N;
	struct edge **adj;

	int **dist;
	int **pred;

	struct tnode *heap;
	int *heap_index;
	int heap_size;
};

struct graph_info* read_input(FILE* fp);

void heap_swap(struct graph_info *info, int i, int j);

void heap_down(struct graph_info *info, int i);

void heap_up(struct graph_info *info, int i);

struct tnode heap_pop(struct graph_info *info);

void heap_decrease(struct graph_info *info, int idx, int newdist);

void run_dijkstra(struct graph_info *info, int start);

void find_path(struct graph_info *info, int start, int end);

void free_graph(struct graph_info *info);


#endif
