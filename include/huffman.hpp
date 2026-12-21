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
void delete_Nodes(Node *ptr);
std::unordered_map<char,std::string> assign_canonical_codes(const std:: unordered_map<char,int> &lengths);
class HuffmanEncoder{
  public:
    HuffmanEncoder()=default;
    HuffmanEncoder(const HuffmanEncoder&)=delete;
    HuffmanEncoder& operator=(const HuffmanEncoder&) = delete;
    void build_tree(const std:: string& text);
    std:: string encode(const std:: string & text) ;
    void generate_codes();
    std::unordered_map<char,int> get_lengths();  
    ~HuffmanEncoder();
   private:
    Node* root=nullptr;
    std:: unordered_map<char ,std:: string > table;
    void compute_lengths(Node * ptr,int len);
    std:: unordered_map<char,int> code_len_table;
  };
class HuffmanDecoder{
  public:
    HuffmanDecoder(const HuffmanDecoder&)=delete;
    HuffmanDecoder& operator=(const HuffmanDecoder& )=delete;
    HuffmanDecoder(const std:: unordered_map<char,int>& lengths) ;
    std:: string decode(const std:: string & bits) const;
     ~ HuffmanDecoder();
     private:
    Node* root;
};


