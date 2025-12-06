#include <bits/stdc++.h>
using namespace std;
struct BNode{
    int *keys,n,t; BNode **C; bool leaf;
};
BNode* create(int t,bool leaf){
    BNode* x=new BNode;
    x->t=t;x->leaf=leaf;x->n=0;
    x->keys=new int[2*t-1]; x->C=new BNode*[2*t];
    return x;
}
void traverse(BNode* r){
    if(!r) return;
    int i; for(i=0;i<r->n;i++){ if(!r->leaf) traverse(r->C[i]); cout<<r->keys[i]<<" "; }
    if(!r->leaf) traverse(r->C[i]);
}
BNode* search(BNode* r,int k){
    int i=0; while(i<r->n && k>r->keys[i]) i++;
    if(i<r->n && r->keys[i]==k) return r;
    return r->leaf?NULL:search(r->C[i],k);
}
void split(BNode* x,int i,BNode* y){
    int t=y->t; 
    BNode* z=create(t,y->leaf); 
    z->n=t-1;
    copy(y->keys+t, y->keys+2*t-1, z->keys);
    if(!y->leaf) copy(y->C+t, y->C+2*t, z->C);
    y->n=t-1;
    for(int j=x->n;j>i;j--) x->C[j+1]=x->C[j];
    x->C[i+1]=z;
    for(int j=x->n-1;j>=i;j--) x->keys[j+1]=x->keys[j];
    x->keys[i]=y->keys[t-1];
    x->n++;
}
void insertNonFull(BNode* x,int k){
    int i=x->n-1;
    if(x->leaf){
        while(i>=0 && x->keys[i]>k){ x->keys[i+1]=x->keys[i]; i--; }
        x->keys[i+1]=k; x->n++;
    }else{
        while(i>=0 && x->keys[i]>k) i--; i++;
        if(x->C[i]->n==2*x->t-1){ split(x,i,x->C[i]); if(k>x->keys[i]) i++; }
        insertNonFull(x->C[i],k);
    }
}
void insert(BNode* &r,int k,int t){
    if(!r){ r=create(t,true); r->keys[0]=k; r->n=1; return; }
    if(r->n==2*t-1){
        BNode* s=create(t,false); s->C[0]=r; split(s,0,r);
        insertNonFull(s->C[k>s->keys[0]?1:0],k); r=s;
    }else insertNonFull(r,k);
}
int main(){
    int t,n; 
    cout<<"Enter the minimum degree and number of keys: ";
    cin>>t>>n;
    BNode* root=NULL;
    cout<<"Enter the keys:\n";
    for(int i=0;i<n;i++){ int x; cin>>x; insert(root,x,t); }
    cout<<"B-Tree traversal: ";
    traverse(root); cout<<endl;
    cout<<"Enter a key to search in the B-Tree: ";
    int k; cin>>k;
    cout<<(search(root,k)?"Found\n":"Not found\n");
}
