#include <iostream>
#include <vector>
#include <algorithm>

#define max 100

using namespace std;

class Graph{
    public:
        int vertices;
        int graph[max][max];

        Graph(int v){
            vertices = v;
            for(int i=0; i<max; i++){
                for(int j=0; j<max; j++){
                    graph[i][j] = 0;
                }
            }
        }
        void createGraph(){
            int edges;
            int u;
            int v;
            int weight;
            cout<<"enter no of edges: "<<endl;
            cin>>edges;
            for(int i = 0; i<edges; i++){
                cout<<"vertex: "<<endl;
                cin>>u;
                cout<<"distance: "<<endl;
                cin>>v;
                cout<<"weight: "<<endl;
                cin>>weight;
                graph[u][v] = weight;
                graph[v][u] = weight;
            }
        }

        void prims(){
            int parent[max];
            int mst[max];
            int key[max];
            for(int i=0; i<vertices; i++){
                key[i] = INT_MAX;
                mst[i] = false;
            }
            key[0] = 0;
            parent[0] = -1;
            for(int i=0; i<(vertices-1); i++){
                int mini = INT_MAX;
                int u;
                for(int j=0; j<vertices; j++){
                    if(mst[j]==false && key[j]<mini){
                        u=j;
                        mini=key[j];
                    }
                }
                mst[u]=true;
                for(int j=0; j<vertices; j++){
                    if(graph[u][j] && graph[u][j]<key[j] && mst[j]==false){
                        parent[j]=u;
                        key[j] = graph[u][j];
                    }
                }
                int total_cost = 0;
                cout<<"prims mst: "<<endl;
                for(int i=0; i<vertices; i++){
                    cout<<parent[i]<<" - "<<i<<" : "<<graph[i][parent[i]]<<endl;
                    total_cost += graph[i][parent[i]];
                }
                cout<<"total cost: "<<total_cost<<endl;
            }
        }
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
                //g.kruskal();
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