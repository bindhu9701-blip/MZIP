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
    HuffmanEncoder(const HuffmanEncoder&)=delete;
    void build_tree(const std:: string& text);
    std:: string encode(const std:: string & text) ;
    void delete_Nodes(Node* ptr);
    Node * get_root() const;
    ~HuffmanEncoder();
  private:
    Node* root=nullptr;
    std:: unordered_map<char ,std:: string > table;
    void generate_codes(Node * ptr,const std:: string &s);
  };
class HuffmanDecoder{
  public:
    HuffmanDecoder(Node * tree_root);
    std:: string decode(const std:: string & bits) const;
     private:
    Node* root;
};


