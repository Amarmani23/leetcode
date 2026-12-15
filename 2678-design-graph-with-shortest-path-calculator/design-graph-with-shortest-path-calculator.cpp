class Graph {
private:
    vector<vector<pair<int,int>>>adj;
public:
    Graph(int n, vector<vector<int>>& edges) {
        adj.resize(n);
        for(const auto& edge:edges){
            addEdge(edge);
        }
    }
    
    void addEdge(vector<int> edge) {
        int u=edge[0];
        int v=edge[1];
        int weight=edge[2];
        adj[u].push_back({v,weight});
    }
    
    int shortestPath(int node1, int node2) {
        int n=adj.size();
        vector<int>dist(n,INT_MAX);
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;

        dist[node1]=0;
        pq.push({0,node1});
        while(!pq.empty()){
            auto[d,u]=pq.top();
            pq.pop();

            if(u==node2) return d;
            if(d>dist[u]) continue;

            for (const auto& [v, weight] : adj[u]) {
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    pq.push({dist[v], v});
                }
            }
        }
        return -1;

    }
};

/**
 * Your Graph object will be instantiated and called as such:
 * Graph* obj = new Graph(n, edges);
 * obj->addEdge(edge);
 * int param_2 = obj->shortestPath(node1,node2);
 */