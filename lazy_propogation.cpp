#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;

int arr[N];
long long seg[4*N];
long long lazy[4*N];

//step1-building segment tree
void build(int index,int low,int high){

    if(low==high){
        seg[index]=arr[low];
        return;
    }
int mid=(low+high)/2;
 build(2*index+1,low,mid);
build(2*index+2,mid+1,high);
seg[index]=seg[2*index+1]+seg[2*index+2];
}

//step 2- sum of the range
long long rangesum(int index,int low,int high,int l,int r){
if(lazy[index]!=0){
    seg[index]+=(high-low+1)*lazy[index];
if(low!=high){
    lazy[2*index+1]+=lazy[index];
    lazy[2*index+2]+=lazy[index]; 
}
 lazy[index]=0;
}

if(r<low||l>high||low>high) return 0;
if(low>=l&&high<=r) return seg[index];
int mid=(low+high)>>1;
return rangesum(2*index+1,low,mid,l,r)+rangesum(2*index+2,mid+1,high,l,r);
}

//step3- update range values 
void update(int index,int low,int high,int l,int r,int val){
if(lazy[index]!=0){
    seg[index]+=(high-low+1)*lazy[index];

if(low!=high){
    lazy[2*index+1]+=lazy[index];
    lazy[2*index+2]+=lazy[index];
}
 lazy[index]=0;
}
//outside 
if(r<low||l>high||low>high) return;

//complete overlap
if(low>=l&&high<=r){
    seg[index]+=(high-low+1)*val;
    if(low!=high){
    lazy[2*index+1]+=val;
    lazy[2*index+2]+=val;
}
   return;
}
//partial 
int mid=(high+low)>>1;
update(2*index+1,low,mid,l,r,val);
update(2*index+2,mid+1,high,l,r,val);
seg[index]=seg[2*index+1]+seg[2*index+2];

}

int main(){
    int n;
    cin>>n;
cout<<"enter array :";
for(int i=0;i<n;i++){
    cin>>arr[i];
}
memset(lazy, 0, sizeof(lazy));
build(0,0,n-1);

int q;
cin>>q;
cout<<"entyer range:";
while(q--){
    int l,r;
cin>>l>>r;
cout << "Range sum: "  << rangesum(0,0,n-1,l,r) << endl;
int val;
cout<<"enter valie to update:";
cin>>val;
update(0,0,n-1,l,r,val);
cout << "Range sum: "  << rangesum(0,0,n-1,l,r) << endl;
}
    return 0;
}
