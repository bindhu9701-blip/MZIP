#include <iostream>
#include <string>
#include <stdexcept>
#include "bitio.hpp"
#include "huffman.hpp"

int main(){
  try{
  std:: string s;
  if(!(std::cin>>s)){
    std::cout<<"EMPTY STRING\n";
    return 1;
  }  
  HuffmanEncoder encoder;
  encoder.build_tree(s);
  std::string encoded_str=encoder.encode(s);

  BitWriter writer;
  writer.write_string(encoded_str);
  std:: vector<uint8_t> compressed=writer.get_packed_bits();

  BitReader reader(compressed,encoded_str.size());
  std:: string unpacked_str=reader.read_bits(encoded_str.size());

   HuffmanDecoder decoder(encoder.get_lengths());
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
  catch(const std:: exception & e){
    std::cerr<<"ERROR: "<<e.what()<<"\n";
    return 1;
  }
}
