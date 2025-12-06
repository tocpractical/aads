#include <bits/stdc++.h>
using namespace std;
int partition(int a[],int l,int r){
    int p=a[r],i=l;
    for(int j=l;j<r;j++) if(a[j]<=p) swap(a[i],a[j]),i++;
    swap(a[i],a[r]);
    return i;
}
int randomizedPartition(int a[],int l,int r){
    swap(a[l+rand()%(r-l+1)],a[r]);
    return partition(a,l,r);
}
int randomizedSelect(int a[],int l,int r,int k){
    if(l==r) return a[l];
    int q=randomizedPartition(a,l,r);
    int pos=q-l+1;
    if(k==pos) return a[q];
    return (k<pos)? randomizedSelect(a,l,q-1,k)
                  : randomizedSelect(a,q+1,r,k-pos);
}
int main(){
    srand(time(0));
    int n,k;
    cout<<"Enter number of elements: ";
    cin>>n;
    int a[n];
    for(int i=0;i<n;i++) cin>>a[i];
    cout<<"Enter order statistic (1-"<<n<<"): ";
    cin>>k;
    if(k<1||k>n) cout<<"Invalid order statistic\n";
    else{
        int res=randomizedSelect(a,0,n-1,k);
        cout<<"The "<<k<<(k==1?"st":k==2?"nd":k==3?"rd":"th")
            <<" smallest element is "<<res<<"\n";
    }
}

