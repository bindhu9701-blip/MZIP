#include <iostream>
#include <string>
#include <stdexcept>
#include "bitio.hpp"
#include "huffman.hpp"
#include <fstream>
#include<vector>
#include<iterator>
#include<cstdint>
#include<string> 
#include <unordered_map>
std:: vector<uint8_t> read_file(const std:: string & filename){
  std:: ifstream file (filename,std:: ios::binary);
  if(!file)
    throw std:: runtime_error("cannot open file: "+filename);
  std:: vector<uint8_t> data(
      (std::istreambuf_iterator<char> (file)),
      std::istreambuf_iterator<char> ()
      );
  return data;
}
void compress(const std::string& input_file, const std::string& output_file) {
    std::vector<uint8_t> data = read_file(input_file);
    HuffmanEncoder encoder;
    encoder.build_tree(data);
    std::string encoded_str = encoder.encode(data);
    BitWriter writer;
    writer.write_string(encoded_str);
    std::vector<uint8_t> compressed = writer.get_packed_bits();
    std::ofstream out(output_file, std::ios::binary);
    if (!out) {
        throw std::runtime_error("cannot open output file: " + output_file);
    }
    uint32_t magic=0x4d5a4950;
    out.write(reinterpret_cast<const char*> (&magic),4);
    uint64_t original_size=data.size();
    out.write(reinterpret_cast<const char*>( &original_size),sizeof(original_size));
    uint64_t string_len=encoded_str.size();
    out.write(reinterpret_cast<const char*> (&string_len),sizeof(string_len));
    std::unordered_map<uint8_t,int> lengths=encoder.get_lengths();
    for(int i=0;i<256;i++){
      uint8_t len=static_cast<uint8_t>(lengths[i]);
      out.write(reinterpret_cast<const char*> (&len),1);
    }
    out.write(reinterpret_cast<const char*>(compressed.data()), compressed.size());

    std::cout << "compressed " << data.size() << " bytes to " << compressed.size() << " bytes\n";
}
void decompress(std:: string &input_file,std:: string &output_file){
    std::ifstream in(input_file,std::ios::binary);
    uint32_t magic;
    in.read(reinterpret_cast<char*>(&magic),4);
    if(magic!=0x4d5a4950)
      throw std::runtime_error("not a valid mzip file");
    uint64_t original_size;
    in.read(reinterpret_cast<char*>(&original_size),sizeof(original_size));
    uint64_t bit_count;
    in.read(reinterpret_cast<char*>(&bit_count),sizeof(bit_count));
    std::unordered_map<uint8_t,int> lengths;
    for(int i=0;i<256;i++){
      uint8_t len;
      in.read(reinterpret_cast<char*> (&len),1);
      if(len>0)
        lengths[static_cast<uint8_t>(i)]=len;
    }
    HuffmanDecoder decoder(lengths);
    std::vector<uint8_t> compressed_data((std::istreambuf_iterator<char>(in)),std::istreambuf_iterator<char>());
    BitReader reader(compressed_data,bit_count);
    std::string unpacked_str=reader.read_bits(bit_count);
    std::vector<uint8_t> decoded=decoder.decode(unpacked_str);
    if(decoded.size()!=original_size)
      throw std:: runtime_error("decoded size doesn't match to original_size");
    std::ofstream out(output_file,std::ios::binary);
    if(!out)
      throw std:: runtime_error("cannot open output_file");
    out.write(reinterpret_cast<const char*>(decoded.data()),decoded.size());
    std::cout<<"decompressed "<<compressed_data.size()<<" bytes to "<<decoded.size()<<" bytes\n";
    return;
}
int main(int argc,char* argv[]){
  try{
    if(argc!=4){
      std::cerr<<"incorrect arguments\n";
      return 1;
    }
    std::string mode =argv[1];
    std::string input_file=argv[2];
    std::string output_file=argv[3];
    if(mode=="c"){
    compress(input_file,output_file);
    }
    else if(mode=="d"){
      decompress(input_file,output_file);
    }
    else{
      std::cerr<<"error: mode must be 'c' or 'd'\n";
      return 1;
     }
  // std::vector<uint8_t> data=read_file(s);
  // huffmanencoder encoder;
  // encoder.build_tree(data);
  // std::string encoded_str=encoder.encode(data);
  //
  // bitwriter writer;
  // writer.write_string(encoded_str);
  // std:: vector<uint8_t> compressed=writer.get_packed_bits();
  //
  // bitreader reader(compressed,encoded_str.size());
  // std:: string unpacked_str=reader.read_bits(encoded_str.size());
  //
  //  huffmandecoder decoder(encoder.get_lengths());
  // std::vector<uint8_t>decoded=decoder.decode(unpacked_str);
  //
  // if(unpacked_str==encoded_str&&decoded==data){
  //   std:: cout<<"ok\n";
  // }
  // else {
  //   std::cout<<"failed\n";
  // }
  // std::cout<<compressed.size()<<"\n";
  //
  return 0;
  }
  catch(const std:: exception & e){
    std::cerr<<"error: "<<e.what()<<"\n";
    return 1;
  }
}
