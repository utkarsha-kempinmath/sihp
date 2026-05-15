#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define MAX 100

class Graph{
    public:
        int vertices;
        int graph[MAX][MAX];

        Graph(int v){
            vertices = v;

            for(int i=0; i<MAX; i++){
                for(int j=0; j<MAX; j++){
                    graph[i][j] = 0;
                };
            };
        };

        void createGraph(){
            int edges;
            int u;
            int v;
            int weight;

            cout<<"enter number of edges: ";
            cin>>edges;

            for(int i=0; i<edges; i++){

                cout<<"enter source vertex: ";
                cin>>u;

                cout<<"enter destination vertex: ";
                cin>>v;

                cout<<"enter weight: ";
                cin>>weight;

                graph[u][v] = weight;
                graph[v][u] = weight;
            };
        };

        void prims(){

            int parent[MAX];
            int key[MAX];
            bool mstSet[MAX];

            for(int i=0; i<vertices; i++){
                key[i] = INT_MAX;
                mstSet[i] = false;
            };

            key[0] = 0;
            parent[0] = -1;

            for(int count=0; count<vertices-1; count++){

                int mini = INT_MAX;
                int u;

                for(int v=0; v<vertices; v++){

                    if(mstSet[v] == false &&
                       key[v] < mini){

                        mini = key[v];
                        u = v;
                    };
                };

                mstSet[u] = true;

                for(int v=0; v<vertices; v++){

                    if(graph[u][v] &&
                       mstSet[v] == false &&
                       graph[u][v] < key[v]){

                        parent[v] = u;
                        key[v] = graph[u][v];
                    };
                };
            };

            int totalCost = 0;

            cout<<"Prim's MST"<<endl;

            for(int i=1; i<vertices; i++){

                cout<<parent[i]
                    <<" - "
                    <<i
                    <<" : "
                    <<graph[i][parent[i]]
                    <<endl;

                totalCost += graph[i][parent[i]];
            };

            cout<<"minimum cost: "
                <<totalCost
                <<endl;
        };

        int findParent(int parent[],
                       int i){

            if(parent[i] == i){
                return i;
            };

            return findParent(parent,
                              parent[i]);
        };

        void unionSet(int parent[],
                       int x,
                       int y){

            int xset =
            findParent(parent, x);

            int yset =
            findParent(parent, y);

            parent[xset] = yset;
        };

        void kruskal(){

            vector<pair<int,
            pair<int,int>>> edges;

            for(int i=0;
                i<vertices;
                i++){

                for(int j=i+1;
                    j<vertices;
                    j++){

                    if(graph[i][j] != 0){

                        edges.push_back(
                        {graph[i][j],
                        {i,j}});
                    };
                };
            };

            sort(edges.begin(),
                 edges.end());

            int parent[MAX];

            for(int i=0;
                i<vertices;
                i++){

                parent[i] = i;
            };

            int edgeCount = 0;
            int totalCost = 0;

            cout<<"Kruskal MST"
                <<endl;

            for(auto edge : edges){

                int weight =
                edge.first;

                int u =
                edge.second.first;

                int v =
                edge.second.second;

                int setU =
                findParent(parent,u);

                int setV =
                findParent(parent,v);

                if(setU != setV){

                    cout<<u
                        <<" - "
                        <<v
                        <<" : "
                        <<weight
                        <<endl;

                    totalCost +=
                    weight;

                    unionSet(parent,
                             setU,
                             setV);

                    edgeCount++;

                    if(edgeCount ==
                       vertices-1){

                        break;
                    };
                };
            };

            cout<<"minimum cost: "
                <<totalCost
                <<endl;
        };
};

int main(){

    int vertices;
    int choice;

    cout<<"enter number of vertices: ";
    cin>>vertices;

    Graph g(vertices);

    g.createGraph();

    do{

        cout<<"\n1. Prim's";
        cout<<"\n2. Kruskal";
        cout<<"\n3. Exit";

        cout<<"\nenter choice: ";
        cin>>choice;

        switch(choice){

            case 1:
                g.prims();
                break;

            case 2:
                g.kruskal();
                break;

            case 3:
                cout<<"exiting...";
                break;

            default:
                cout<<"invalid choice";
        };

    }while(choice != 3);

    return 0;
}