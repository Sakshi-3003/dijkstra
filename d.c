#include<stdio.h>
#define MAX 100
#define INF 9999

int graph[MAX][MAX];
int dist[MAX];
int visited[MAX];
int parent[MAX]; 

// Helper function to print path recursively
void printPath(int j)
{
    // Base case: If parent is -1, we have reached the source node
    if (parent[j] == -1)
        return;
    
    printPath(parent[j]); // Recursive call to go back to the start
    printf("-> %d ", j);   // Print the node as we come back down the stack
}

void dijkstra(int start, int n)
{
    for(int i=0; i<n; i++)
    {
        visited[i] = 0;
        dist[i] = INF;
        parent[i] = -1; // Initialize parent as -1 (no parent yet)
    }
    
    dist[start] = 0;
    
    for(int count=0; count<n-1; count++)
    {
        int u = -1;
        
        // Find min distance node
        for(int i=0; i<n; i++)
        {
            if(!visited[i] && (u == -1 || dist[i] < dist[u]))
            {
                u = i;
            }
        }
        
        // If u is -1 or distance is INF, remaining nodes are unreachable
        if(u == -1 || dist[u] == INF)
            break;

        visited[u] = 1;
        
        for(int v=0; v<n; v++)
        {
            if(graph[u][v] && !visited[v])
            {
                if(dist[u] + graph[u][v] < dist[v])
                {
                    dist[v] = dist[u] + graph[u][v];
                    parent[v] = u; // 2. Update parent to track the path
                }
            }
        }
    }
    
    // 3. Print Distance and Path
    printf("\nnode \t\t Cost \t\t Path");
    for(int i=0; i<n; i++)
    {
        if(i != start && dist[i] != INF) 
        {
            printf("\n%d -> %d \t %d \t\t %d ", start, i, dist[i], start);
            printPath(i);
        }
        else if (i == start)
        {
             printf("\n%d -> %d \t %d \t\t %d (Source)", start, i, dist[i], start);
        }
    }
    printf("\n");
}

int main()
{
    int n, e, u, v, w, start;
    printf("enter the number of nodes:\n");
    scanf("%d", &n);
    printf("enter number of edges\n");
    scanf("%d", &e);
    
    // Initialize graph
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++)
        {
            graph[i][j] = 0;
        }
    }
    
    printf("enter the number of edges and weight (u v w):\n");
    for(int i=0; i<e; i++)
    {
        scanf("%d %d %d", &u, &v, &w);
        graph[u][v] = w;
        graph[v][u] = w; // Remove if directed
    }
    
    printf("enter starting node\n");
    scanf("%d", &start);
    
    dijkstra(start, n);
    
    return 0;
}
//5
// 6
// 0 1 2
// 0 2 4
// 1 2 1
// 1 3 7
// 2 4 3
// 3 4 1
// 0