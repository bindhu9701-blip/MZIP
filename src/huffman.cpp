#include "../include/huffman.hpp"
#include <queue>
#include <vector>
#include<algorithm>
#include<stdexcept>
void delete_Nodes(Node * ptr){
  if(ptr==nullptr)
    return;
  delete_Nodes(ptr->left);
  delete_Nodes(ptr->right);
  delete(ptr);
}
void HuffmanEncoder::build_tree(const std::vector<uint8_t> & data){
  std:: unordered_map<uint8_t,int> freq;
  for(int i=0;i<data.size();i++)
    freq[data[i]]++;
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
    code_len_table[root->ch]=1;
  else {
    compute_lengths(root,0); 
    }
  generate_codes();
}

void HuffmanEncoder:: compute_lengths(Node* ptr,int code_len){
  if(ptr->left==nullptr&&ptr->right==nullptr)
    code_len_table[ptr->ch]=code_len;
  if(ptr->left) compute_lengths(ptr->left,code_len+1);
  if(ptr->right) compute_lengths(ptr->right,code_len+1);
  return;
}

std::unordered_map<uint8_t,std::string> assign_canonical_codes(const std:: unordered_map<uint8_t,int>&code_len_table){
  std::vector<std::pair<int,uint8_t>> lens;
  for(auto [k,v] : code_len_table)
    lens.push_back({v,k}); 
  std::sort(lens.begin(),lens.end());
  std::unordered_map<uint8_t,std::string> table;
  if(lens.empty())
    return table;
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
    return table;
}
void  HuffmanEncoder::generate_codes(){
    table=assign_canonical_codes(code_len_table);
  }
std:: string HuffmanEncoder:: encode(const std:: vector<uint8_t> data) {
  std:: string res;
  for(int i=0;i<data.size();i++)
    res+=table[data[i]];
  return res;
}
HuffmanEncoder:: ~ HuffmanEncoder(){
  delete_Nodes(root);
  root=nullptr;
}
std:: unordered_map<uint8_t,int> HuffmanEncoder:: get_lengths(){
  return code_len_table;
}
std:: vector<uint8_t> HuffmanDecoder:: decode(const std:: string & bits) const{
  std:: vector<uint8_t> res;
    Node * ptr=root;
  for(int i=0;i<bits.size();i++){
    if(bits[i]=='0')
      ptr=ptr->left;
    else
      ptr=ptr->right;
    if(ptr==nullptr){
      throw std:: invalid_argument("Cannot decode:Invalid string code");
      return res;
    }
    if(ptr->left==nullptr&&ptr->right==nullptr){
      res.push_back(ptr->ch);
      ptr=root;
    }
  }
  if(ptr!=root){
    throw std:: invalid_argument("Cannot decode: Incomplete code\n");
  }
  return res;
}
HuffmanDecoder:: HuffmanDecoder(const std:: unordered_map<uint8_t,int> & lengths) {
  if(lengths.empty()){
    throw std:: invalid_argument("Cannot decode: lengths map is empty\n");
  }
  std:: unordered_map<uint8_t,std:: string> codes=assign_canonical_codes(lengths);
  root=new Node(0,0);
  for(auto [k,v]: codes){
    std:: string s=v;
    Node* curr=root;
    for(int j=0;j<s.size();j++){
      if(s[j]=='0'){
          if(curr->left==nullptr)
          curr->left=new Node(0,0);
        curr=curr->left;
      }
      else{
        if(curr->right==nullptr)
          curr->right=new Node (0, 0);
        curr=curr->right;
      }
    }
    curr->ch=k;
  }
}
HuffmanDecoder::~HuffmanDecoder(){
  delete_Nodes(root);
root=nullptr;
}
