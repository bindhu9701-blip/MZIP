#include <iostream>
#include <string>
#include "bitio.hpp"
#include "huffman.hpp"

int main(){
  std:: string s;
  std::cin>>s;
  
  HuffmanEncoder encoder;
  encoder.build_tree(s);
  std::string encoded_str=encoder.encode(s);

  BitWriter writer;
  writer.write_string(encoded_str);
  std:: vector<uint8_t> compressed=writer.get_packed_bits();

  BitReader reader(compressed,encoded_str.size());
  std:: string unpacked_str=reader.read_bits(encoded_str.size());

  HuffmanDecoder decoder(encoder.get_root());
  std:: string decoded=decoder.decode(unpacked_str);

  if(unpacked_str==encoded_str&&decoded==s){
    std:: cout<<"OK\n";
  }
  else {
    std::cout<<"FAILED\n";
  }
  std::cout<<compressed.size()<<"\n";

  return 0;
}
