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
  if(root->left==nullptr||root->right==nullptr)
    table[root->ch]='1';
  else {
    generate_codes(root,"");
  }
}
void HuffmanEncoder:: generate_codes(Node* ptr,const std::string& s){
  if(ptr->left==nullptr&&ptr->right==nullptr)
    table[ptr->ch]=s;
  if(ptr->left) generate_codes(ptr->left,s+'0');
  if(ptr->right) generate_codes(ptr->right,s+'1');
  return;
}

std:: string HuffmanEncoder:: encode(const std:: string & txt) {
  std:: string res;
  for(int i=0;i<txt.size();i++)
    res+=table[txt[i]];
  return res;
}
Node* HuffmanEncoder:: get_root() const{
  return root;
}
void HuffmanEncoder:: delete_Nodes(Node* ptr){
  if(!ptr) return;
  delete_Nodes(ptr->left);
  delete_Nodes(ptr->right);
  delete ptr;
}
HuffmanEncoder:: ~HuffmanEncoder(){
  delete_Nodes(root);
  root=nullptr;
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
