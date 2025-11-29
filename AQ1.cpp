#include<iostream>
#include<vector>
#include<stack>
#include<queue>
#include<climits>
#include<algorithm>
using namespace std;
class graph{
public:
    int V;
    vector< vector < pair <int ,int> > > adj;//adjacency list
    graph(int v){
        this->V=v;
        adj.resize(V);//this will create v empty adjacency lists
    }

    void addEdge(int u, int v, int w=1,bool undirected=true){
        adj[u].push_back({v,w});
        if (undirected){
            adj[v].push_back({u,w});
        }
    }

    void BFS(int start){
        vector<bool> visited(V,false);
        queue<int> q;
        visited[start]=true;
        q.push(start);
        cout<<"BFS:";
        while(!q.empty()){
            int u=q.front();
            q.pop();
            cout<<u<<" ";
            for (auto &nbr:adj[u]){
                int v=nbr.first;
                if(!visited[v]){
                    visited[v]=true;
                    q.push(v);
                }
            }
        }
        cout<<endl;
    }

    void DFS(int start){
        vector<bool> visited(V,false);
        stack<int> st;
        st.push(start);
        cout<<"DFS:";
        while(!st.empty()){
            int u=st.top();
            st.pop();

            if (!visited[u]){
                visited[u]=true;
                cout<<u<<" ";
            }

            for (auto &nbr:adj[u]){
                int v=nbr.first;
                if(!visited[v]){
                    st.push(v);
                }
            }
        }
        cout<<endl;
    }

    struct edge{int u, v, w;};
    struct DSU{
        vector<int> parent,rank;
        DSU(int n){
            parent.resize(n);
            rank.resize(n,0);
            for (int i=0;i<n;i++){
                parent[i]=i;
            }
        }

        int find(int x){
            if (parent[x]==x) return x;
            return parent[x]=find(parent[x]);
        }

        void unite(int x,int y){
            x=find(x);
            y=find(y);

            if(x!=y){
                if (rank[x]<rank[y]) swap(x,y);
                parent[y]=x;
                if (rank[x]==rank[y]) rank[x]++;
            }
        }
    };

    void KruskalMST(){
        vector<edge> edges;
        for (int u=0;u<V;u++){
            for (auto &p:adj[u]){
                if (u<p.first){
                    edges.push_back({u,p.first,p.second});
                }
            }
        }

        sort(edges.begin(),edges.end(),[](edge a,edge b){return a.w<b.w;});
        DSU dsu(V);
        int total=0;
        cout<<"Kruskal MST edges:\n";

        for(auto &e:edges){
            if (dsu.find(e.u)!=dsu.find(e.v)){
                cout<<e.u<<" - "<<e.v<<" ("<<e.w<<") \n";
                total+=e.w;
                dsu.unite(e.u,e.v);
            }
        }

        cout<<"total MST weight:"<<total<<endl;
    }

    void PrimMST(int start=0){
        vector<int> key(V,INT_MAX);
        vector<bool> inMST(V,false);
        vector<int> parent(V,-1);

        key[start]=0;
        for (int i=0;i<V-1;i++){
            int u=-1;

            for (int j=0;j<V;j++){
                if (!inMST[j] && (u==-1 || key[j]<key[u])){
                    u=j;
                }
            }
            inMST[u]=true;

            for (auto &nbr:adj[u]){
                int v=nbr.first;
                int w=nbr.second;

                if (!inMST[v] && w<key[v]){
                    key[v]=w;
                    parent[v]=u;
                }
            }
        }

        cout<<"Prim MST edges:\n";
        int total=0;
        for (int v=1;v<V;v++){
            cout<<parent[v]<<" - "<<v<<" ("<<key[v]<<") \n";
            total+=key[v];
        }
        cout<<"Total MST weight="<<total<<endl;
    }

    void dijkstra(int src){
        vector<int> dist(V,INT_MAX);
        dist[src]=0;

        vector<bool> visited(V,false);

        for (int i=0;i<V;i++){
            int u=-1;

            for (int j=0;j<V;j++){
                if (!visited[j] && (u==-1 || dist[j]<dist[u])){
                    u=j;
                }
            }
            visited[u]=true;

            for (auto &nbr:adj[u]){
                int v=nbr.first;
                int w=nbr.second;

                if (dist[u] +w<dist[v]){
                    dist[v]=dist[u]+w;
                }
            }
        }
        cout<<"Dijkstra distances from "<<src<<":\n";
        for (int i=0;i<V;i++){
            cout<<"Node "<<i<<" = "<<dist[i]<<endl;
        }
    }
};

int main(){
    graph g(6);
    g.addEdge(0,1,4);
    g.addEdge(0,2,3);
    g.addEdge(1,2,1);
    g.addEdge(1,3,2);
    g.addEdge(2,3,4);
    g.addEdge(3,4,2);
    g.addEdge(4,5,6);

    cout << "\nBFS\n";
    g.BFS(0);

    cout << "\nDFS\n";
    g.DFS(0);

    cout << "\nKruskal MST\n";
    g.KruskalMST();

    cout << "\nPrim MST\n";
    g.PrimMST(0);

    cout << "\nDijkstra\n";
    g.dijkstra(0);

    return 0;
}