#include "bitio.hpp"
#include <stdexcept>

void BitWriter:: write_bit(bool bit){
  if(bit)
    curr_byte +=(1<<bit_count);
  bit_count++;
  if(bit_count==8){
    buffer.push_back(curr_byte);
    curr_byte=0;
    bit_count=0;
  }
}
void BitWriter:: write_string(const std:: string& bits){
  for(int i=0;i<bits.size();i++){
    write_bit(bits[i]=='1');
  }
}

std:: vector<uint8_t> BitWriter:: get_packed_bits() const{
  if(bit_count>0){
    std::vector<uint8_t> buffer2=buffer;
    buffer2.push_back(curr_byte);
    return buffer2;
  }
  return buffer;
}
//////intiallizer///////
BitReader:: BitReader(const std:: vector<uint8_t> &data,int total_bits)
  :data(data),total_bits(total_bits){}

  bool BitReader:: read_bit(){
    int idx=curr_bit_idx/8;
    int pos=curr_bit_idx%8;
    curr_bit_idx++;

    return (data[idx]>>pos)&1;
  }
  std:: string BitReader:: read_bits(int count){
    std:: string res;
    for(int i=0;i<count;i++){
      if(read_bit())
      res+='1';
      else 
        res+='0';
    }
    return res;
  }
