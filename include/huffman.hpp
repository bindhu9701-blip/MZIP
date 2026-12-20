#pragma once 
#include <string>
#include <unordered_map>

struct Node{
  char ch;
  int freq;
  Node * right;
  Node* left;
  Node (char c,int f): ch(c),freq(f),left(nullptr),right(nullptr){}
};

class HuffmanEncoder{
  public:
    HuffmanEncoder()=default;
    HuffmanEncoder(const HuffmanEncoder&)=delete;
    void build_tree(const std:: string& text);
    std:: string encode(const std:: string & text) ;
    void generate_codes(); 
   private:
    Node* root=nullptr;
    std:: unordered_map<char ,std:: string > table;
    void compute_lengths(Node * ptr,int len);
    std:: unordered_map<char,int> code_len_table;
  };
class HuffmanDecoder{
  public:
    HuffmanDecoder(Node * tree_root);
    std:: string decode(const std:: string & bits) const;
     private:
    Node* root;
};


