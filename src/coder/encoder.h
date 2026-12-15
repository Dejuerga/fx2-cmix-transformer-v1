#ifndef ENCODER_H
#define ENCODER_H

#include <fstream>
#include <vector>
#include <cstdio>

#include "../predictor.h"

class Encoder {
 public:
  Encoder(std::ofstream* os, Predictor* p);
  ~Encoder();
  void Encode(int bit);
  void Flush();
  size_t OutputSize() { return out_.size();}
 private:
  void WriteByte(unsigned int byte);
  unsigned int Discretize(float p);
  void WriteTrace(unsigned int probability, int bit);
  void FlushTrace();

  std::vector<char> out_;
  std::ofstream* os_;
  unsigned int x1_, x2_;
  Predictor* p_;
  FILE* trace_file_ = nullptr;
  std::vector<unsigned char> trace_buffer_;
};
#endif
