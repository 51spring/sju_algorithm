#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTEX_COUNT 100 // 최대 정점 개수 (1 <= n <= 100)
#define MAX_EDGE_COUNT 1000  // 최대 간선 개수 (1 <= m <= 1,000)
#define INF 30000            // 최대가중치 x 최대간선 수를 넘는 충분히 큰 값

// Bellman-Ford는 모든 간선을 차례로 완화하기만 하면 되므로
// 인접 정보 없이 간선리스트 구조로 충분 (주의 사항 2)

// 방향간선 레코드
typedef struct Edge {
    int origin;      // 시점 정점
    int destination; // 종점 정점
    int weight;      // 무게 (음수 허용)
} Edge;

// 간선리스트 구조의 방향그래프 레코드
typedef struct Graph {
    int distance[MAX_VERTEX_COUNT +
                 1]; // d(v): 출발정점에서 v까지 현재까지의 최단거리
    Edge edges[MAX_EDGE_COUNT];
} Graph;

// 전역 데이터
Graph G;
int n, m, s; // n = 정점 수, m = 간선 수, s = 출발정점

// u -> w 방향간선 i를 간선 배열에 삽입
void insertDirectedEdge(int u, int w, int weight, int i) {
    G.edges[i].origin = u;
    G.edges[i].destination = w;
    G.edges[i].weight = weight;
}

// 표준입력으로부터 방향그래프 구축
void buildGraph(void) {
    int u, w, weight;
    int i;

    scanf("%d %d %d", &n, &m, &s);
    for (i = 0; i < m; i++) {
        scanf("%d %d %d", &u, &w, &weight);
        insertDirectedEdge(u, w, weight, i);
    }
}

// Bellman-Ford 알고리즘: O(nm)
// 출발정점 s에서 모든 정점까지의 최단거리를 distance에 저장
void bellmanFordShortestPaths(void) {
    int i, e, u, z;

    for (i = 1; i <= n; i++)
        G.distance[i] = INF;
    G.distance[s] = 0;

    // 최단경로는 간선을 최대 n - 1개 사용하므로 n - 1 라운드면 충분
    for (i = 1; i <= n - 1; i++) {
        for (e = 0; e < m; e++) {
            u = G.edges[e].origin;
            z = G.edges[e].destination;

            // 아직 도달하지 못한 u(INF)에서는 완화하지 않음
            // (INF + 음수 무게가 INF보다 작아져 도달한 것처럼 보이는 오류 방지)
            if (G.distance[u] == INF)
                continue;

            if (G.distance[u] + G.edges[e].weight < G.distance[z])
                G.distance[z] = G.distance[u] + G.edges[e].weight;
        }
    }
}

int main(void) {
    int i;

    buildGraph();
    bellmanFordShortestPaths();

    // 출발정점과 도달 불가 정점은 제외하고 번호 오름차순 인쇄
    for (i = 1; i <= n; i++) {
        if (i != s && G.distance[i] != INF)
            printf("%d %d\n", i, G.distance[i]);
    }

    return 0;
}
