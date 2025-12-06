#include <bits/stdc++.h>
using namespace std;
class DS {
public:
    vector<int> p, r;
    DS(int n) : p(n), r(n,0) {
        for(int i=0;i<n;i++) p[i]=i;
    }
    int find(int x) { return p[x]==x ? x : p[x]=find(p[x]); }
    void unite(int a,int b){
        a=find(a); b=find(b);
        if(a!=b){
            if(r[a]<r[b]) p[a]=b;
            else if(r[a]>r[b]) p[b]=a;
            else p[b]=a, r[a]++;
        }
    }
};
struct Edge {
    int u,v,w;
    bool operator<(const Edge &o) const { return w < o.w; }
};
int main(){
    int V,E;
    cout<<"Enter number of vertices and edges: ";
    cin>>V>>E;
    vector<Edge> ed(E);
    cout<<"Enter edges (u v weight):\n";
    for(int i=0;i<E;i++) cin>>ed[i].u>>ed[i].v>>ed[i].w;
    sort(ed.begin(),ed.end());
    DS ds(V);
    vector<Edge> mst;
    int total=0;
    for(int i=0;i<E;i++){
        if(ds.find(ed[i].u)!=ds.find(ed[i].v)){
            mst.push_back(ed[i]);
            ds.unite(ed[i].u,ed[i].v);
        }
    }
    cout<<"Edges in MST:\n";
    for(int i=0;i<mst.size();i++){
        cout<<mst[i].u<<" - "<<mst[i].v<<" : "<<mst[i].w<<"\n";
        total += mst[i].w;
	}
    cout<<"Total weight of MST: "<<total<<"\n";
}

