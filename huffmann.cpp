#include<bits/stdc++.h>
using namespace std;
struct node{
  char ch;
  int freq;
  node *left;
  node * right;
  node(char c,int x): ch(c),freq(x),left(nullptr),right(nullptr){}
};
// defining comparator
struct comparator{
  bool operator()(const node* a,const node* b)const{
    return a->freq>b->freq; // min heap comparator 
  }
};
// left=>0,right=>1
unordered_map<char,string> table;
void generate_codes(node * ptr , string s){
  if(ptr->left==nullptr&&ptr->right==nullptr){
    table[ptr->ch]=s;
    return;
  }
  generate_codes(ptr->left,s+"0");
  generate_codes(ptr->right,s+"1");
}
string encode(string s){
  string res;
  for(int i=0;i<s.size();i++){
    res+=table[s[i]];
  }
  return res;
}
/****make it iterative*****/
void decode(string& code,string& res,node *root){
        node * ptr=root;
       int n=code.size();
      int i=0;
      while(i<n){
        if(code[i]=='0')
          ptr=ptr->left;
        else
          ptr=ptr->right;
        if(ptr==nullptr){
          res="";
          return;
        }
        if(ptr->left==nullptr&&ptr-> right==nullptr){
          res.push_back(ptr->ch);
          ptr=root;
        }
        i++;
      }
        return;
  }
int main(){
  string s;
  cin>>s;
  unordered_map<char,int> freq;
  for(int i=0;i<s.size();i++){
    freq[s[i]]++;
  }
  priority_queue<node*,vector<node*>,comparator > pq;

  for(auto [key,val]: freq){
     node * tmp=new node(key,val);
    pq.push(tmp);
  }
  node * root=nullptr;
   while(pq.size()>1){
    node * n1=pq.top();
    pq.pop();
    node * n2=pq.top();
    pq.pop();
    char c;
    if(n1->ch>n2->ch)
      c=n1->ch;
    else {
      c=n2->ch;
    }
    node * tmp=new node(c,n1->freq+n2->freq);
    tmp->left=n1;
    tmp->right=n2;
    pq.push(tmp);
    //delete(n1);
    //delete(n2);
    }
    if(pq.empty()){
      cout<<"EMPTY STRING\n";
      return 1;
    }
    root=pq.top();
    node * ptr=root;
    string st;
    if(ptr->left!=nullptr||ptr->right!=nullptr)
    generate_codes(ptr,st);
    else
      table[ptr->ch]="1";
      string encoded;
    // cin>>encoded;
    string decoded;
    encoded=res;
    if(root->left==nullptr&&root->right==nullptr){
      for(int i=0;i<encoded.size();i++){
        decoded.push_back(root->ch);
      }
      if(decoded==s)
        cout<<"OK\n";
      else
        cout<<"FAIL\n";
    }
    else{
     decode(encoded,decoded,root);
      if(s==decoded)
        cout<<"OK\n";
      else
        cout<<"FAIL\n";
    }
    return 0 ;
    } 
