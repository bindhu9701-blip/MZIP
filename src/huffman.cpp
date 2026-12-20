#include "../include/huffman.hpp"
#include <queue>
#include <vector>
#include<algorithm>
void HuffmanEncoder::build_tree(const std:: string& text){
  std:: unordered_map<char,int> freq;
  for(int i=0;i<text.size();i++)
    freq[text[i]]++;
  if(freq.empty()) return;
  struct compare{
    bool operator()(const Node* a,const Node* b) const{
      return a->freq>b->freq;
    }
  };
  std:: priority_queue<Node* ,std::vector<Node*> ,compare>pq;
  for(auto [k,v]: freq){
    pq.push(new Node(k,v));
  }
  while(pq.size()>1){
    Node * n1=pq.top();
    pq.pop();
    Node * n2=pq.top();
    pq.pop();
    Node * tmp=new Node(std::max(n1->ch,n2->ch),n1->freq+n2->freq);
    tmp->left=n1;
    tmp->right=n2;
    pq.push(tmp);
  }
  root=pq.top();
  pq.pop();
  if(root->left==nullptr&&root->right==nullptr)
    table[root->ch]='1';
  else {
    generate_codes();
  }
}
void HuffmanEncoder:: compute_lengths(Node* ptr,int code_len){
  if(ptr->left==nullptr&&ptr->right==nullptr)
    code_len_table[ptr->ch]=code_len;
  if(ptr->left) compute_lengths(ptr->left,code_len+1);
  if(ptr->right) compute_lengths(ptr->right,code_len+1);
  return;
}
void HuffmanEncoder:: generate_codes(){
  compute_lengths(root,0);
  std::vector<std::pair<int,unsigned char>> lens;
  for(auto [k,v] : code_len_table){
    lens.push_back({v,k});
  }
  std::sort(lens.begin(),lens.end());
  if(lens.empty())
    return;
  std::string s;
  for(int i=0;i<lens[0].first;i++){
  s.push_back('0');
  }
  table[lens[0].second]=s;
    for(int i=1;i<lens.size();i++){ 
       for(int j=s.size()-1;j>=0;j--){
        if(s[j]=='1')
          s[j]='0';
        else {
          s[j]='1';
        break;
        }
      }
    for(int j=lens[i].first-lens[i-1].first;j>0;j--){
      s.push_back('0');
    }
    table[lens[i].second]=s;
  }
}
std:: string HuffmanEncoder:: encode(const std:: string & txt) {
  std:: string res;
  for(int i=0;i<txt.size();i++)
    res+=table[txt[i]];
  return res;
}
HuffmanDecoder:: HuffmanDecoder(Node * tree_root): root(tree_root){}
std:: string HuffmanDecoder:: decode(const std:: string & bits) const{
  std:: string res;
  if(root->left==nullptr&&root->right==nullptr){
    for(int i=0;i<bits.size();i++){
      res.push_back(root->ch);
    }
    return res;
  }
  Node * ptr=root;
  for(int i=0;i<bits.size();i++){
    if(bits[i]=='0')
      ptr=ptr->left;
    else
      ptr=ptr->right;
    if(ptr==nullptr){
      res="";
      return res;
    }
    if(ptr->left==nullptr&&ptr->right==nullptr){
      res.push_back(ptr->ch);
      ptr=root;
    }
  }
  return res;
}
