#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>
#include "answer09.h"


struct graph_info* read_input(FILE *fp)
{
	int V, N;
	if(fscanf(fp,"%d %d",&V,&N) != 2)
	{
		//error reading first line
		return NULL;
	}                           

	struct graph_info *info = malloc(sizeof(struct graph_info));

	info->V = V;
	info->N = N;

	info->adj = calloc(V, sizeof(struct edge *));
   	if (!info->adj) 
	{
        	free(info);
        	return NULL;
   	}

    
    int start_node, target_node;
    while (fscanf(fp, "%d %d", &start_node, &target_node) == 2)
	{

        	struct edge *e = malloc(sizeof(struct edge));
        	if (!e) 
		    {
            	free(info);
            	return NULL;
        	}

        	e->target = target_node;
        	e->next = NULL;

        
        	e->weights = malloc(N * sizeof(int));
        	if (!e->weights) 
		    {
                free(e);
                free(info);
            	return NULL;
        	}

        	for (int i = 0; i < N; i++) 
		    {
            	if (fscanf(fp, "%d", &(e->weights[i])) != 1) 
			    {
                	free(e);
                    free(info);
                	return NULL;
            	}
        	}

       
        	e->next = info->adj[start_node];
        	info->adj[start_node] = e;
    	}


    	// Allocate distance and predecesor arrays
    	info->dist = malloc(V * sizeof(int *));
    	info->pred = malloc(V * sizeof(int *));
    	if (!info->dist || !info->pred) {
        	return NULL;
    	}

    	for (int v = 0; v < V; v++) 
	    {
        	info->dist[v] = malloc(N * sizeof(int));
        	info->pred[v] = malloc(N * sizeof(int));

        	if (!info->dist[v] || !info->pred[v]) 
		    {
            	return NULL;
        	}
    	}

    	info->heap = NULL;
    	info->heap_index = NULL;
    	info->heap_size = 0;

    	return info;	
}

void heap_swap(struct graph_info *info, int i, int j)
{
    struct tnode tmp = info->heap[i];
    info->heap[i] = info->heap[j];
    info->heap[j] = tmp;

    info->heap_index[info->heap[i].label] = i;
    info->heap_index[info->heap[j].label] = j;
}

void heap_down(struct graph_info *info, int i)
{
    int n = info->heap_size;
    while (1) {
        int l = 2*i + 1;
        int r = 2*i + 2;
        int smallest = i;

        if (l < n) 
        {
            if (info->heap[l].distance < info->heap[smallest].distance) 
            {
                smallest = l;
            }
            else if (info->heap[l].distance == info->heap[smallest].distance && info->heap[l].label < info->heap[smallest].label) 
            {
                smallest = l;
            }
        }
        if (r < n) 
        {
            if (info->heap[r].distance < info->heap[smallest].distance) 
            {
                smallest = r;
            }
            else if (info->heap[r].distance == info->heap[smallest].distance && info->heap[r].label < info->heap[smallest].label)
            {
                smallest = r;
            } 
        }

        if (smallest != i) 
        {
            heap_swap(info, i, smallest);
            i = smallest;
        } 
        else 
        {
            break;
        }
    }
}

void heap_up(struct graph_info *info, int i)
{
    while (i > 0) 
    {
        int parent = (i - 1) / 2;

        if (info->heap[i].distance < info->heap[parent].distance || (info->heap[i].distance == info->heap[parent].distance && info->heap[i].label < info->heap[parent].label)) 
        {
            heap_swap(info, i, parent);
            i = parent;
        } 
        else 
        {
            break;
        }
    }
}

struct tnode heap_pop(struct graph_info *info)
{
    struct tnode min_elem = info->heap[0];

    int last_idx = info->heap_size - 1;

    info->heap[0] = info->heap[last_idx];
    info->heap_index[ info->heap[0].label ] = 0;

    info->heap_index[ min_elem.label ] = -1;

    info->heap_size--;

    if (info->heap_size > 0) 
    {
        heap_down(info, 0);
    }

    return min_elem;
}

void heap_decrease(struct graph_info *info, int idx, int newdist)
{
    if (idx < 0 || idx >= info->heap_size) 
    {
        return;
    }

    info->heap[idx].distance = newdist;
    heap_up(info, idx);
}

void run_dijkstra(struct graph_info *info, int start)
{
    int V = info->V;
    int N = info->N;
    int total = V * N;

    for (int v = 0; v < V; v++) 
    {
        for (int k = 0; k < N; k++) 
        {
            info->dist[v][k] = INT_MAX;
            info->pred[v][k] = -1;
        }
    }
    info->dist[start][0] = 0;

    info->heap = malloc(total * sizeof(struct tnode));
    info->heap_index = malloc(total * sizeof(int));

    int idx = 0;
    for (int v = 0; v < V; v++) 
    {
        for (int k = 0; k < N; k++) 
        {
            int node_id = v * N + k;
            info->heap[idx].label = node_id;
            info->heap[idx].distance = info->dist[v][k];
            info->heap[idx].predecessor = -1;
            info->heap_index[node_id] = idx;
            idx++;
        }
    }

    info->heap_size = total;

    for (int i = (info->heap_size - 1) / 2; i >= 0; i--) 
    {
        heap_down(info, i);
        if (i == 0) 
        {
            break;
        }
    }

    while (info->heap_size > 0) {

        struct tnode cur = heap_pop(info); 
        int node_id = cur.label;
        int u_v = node_id / N;
        int u_k = node_id % N;

       
        if (cur.distance == INT_MAX) 
        {
            break;
        }

        for (struct edge *e = info->adj[u_v]; e != NULL; e = e->next) 
        {
            int v = e->target;
            int next_k = (u_k + 1) % N;
            int w = e->weights[u_k]; 

         
            long long cand = (long long)cur.distance + (long long)w;
            if (cand > INT_MAX) cand = INT_MAX;

            int prev_best = info->dist[v][next_k];
            if ((int)cand < prev_best) 
            {
                info->dist[v][next_k] = (int)cand;
                info->pred[v][next_k] = u_v;

                int v_node = v * N + next_k;
                int heap_pos = info->heap_index[v_node];

                if (heap_pos >= 0 && heap_pos < info->heap_size) 
                {
                    heap_decrease(info, heap_pos, (int)cand);
                }
            }
        }
    }

}

void find_path(struct graph_info *info, int start, int end)
{
    int N = info->N;

    int best_k = -1;
    int best_dist = INT_MAX;
    for (int k = 0; k < N; k++) 
    {
        if (info->dist[end][k] < best_dist) 
        {
            best_dist = info->dist[end][k];
            best_k = k;
        }
    }

    if (best_k == -1 || best_dist == INT_MAX) 
    {
        printf("No valid path\n");
        return;
    }

    int maxpath = info->V * 2 + 10;
    int *stack = malloc(maxpath * sizeof(int));
    int len = 0;

    int cur_v = end;
    int cur_k = best_k;

    while (1) 
    {
        if (len >= maxpath) 
        {
            maxpath *= 2;
            stack = realloc(stack, maxpath * sizeof(int));
        }
        stack[len++] = cur_v;
        if (cur_v == start && cur_k == 0) 
        {
            break;
        }

        int prev_v = info->pred[cur_v][cur_k];
        if (prev_v == -1) 
        {
            free(stack);
            printf("No valid path\n");
            return;
        }
        cur_k = (cur_k - 1 + N) % N;
        cur_v = prev_v;
    }

    for (int i = len - 1; i >= 0; i--) 
    {
        printf("%d", stack[i]);
        if (i > 0) 
        {
            printf(" ");
        }
    }

    printf("\n");
    free(stack);
}

//free info and all its parts
void free_graph(struct graph_info *info)
{
    if (!info) 
    {
        return;
    }

    for (int v = 0; v < info->V; v++) 
    {
        struct edge *e = info->adj[v];
        while (e) 
        {
            struct edge *next = e->next;
            free(e->weights);
            free(e);
            e = next;
        }
    }
    free(info->adj);

    for (int v = 0; v < info->V; v++) 
    {
        free(info->dist[v]);
        free(info->pred[v]);
    }
    free(info->dist);
    free(info->pred);

    free(info->heap);
    free(info->heap_index);

    free(info);
}



