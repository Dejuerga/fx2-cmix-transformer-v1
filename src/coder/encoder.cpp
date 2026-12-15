#include "encoder.h"
#include <cstdlib>

Encoder::Encoder(std::ofstream* os, Predictor* p) : os_(os), x1_(0),
    x2_(0xffffffff), p_(p) {
  const char* path = std::getenv("CMIX_FINAL_TRACE");
  if (path && path[0]) {
    trace_file_ = std::fopen(path, "wb");
    if (!trace_file_) std::abort();
    trace_buffer_.reserve(3u << 20);
  }
}

Encoder::~Encoder() {
  FlushTrace();
  if (trace_file_) std::fclose(trace_file_);
}

void Encoder::WriteByte(unsigned int byte) {
  out_.push_back(byte);
}

unsigned int Encoder::Discretize(float p) {
  return 1 + 65534 * p;
}

void Encoder::WriteTrace(unsigned int probability, int bit) {
  if (!trace_file_) return;
  trace_buffer_.push_back(probability & 255);
  trace_buffer_.push_back((probability >> 8) & 255);
  trace_buffer_.push_back(bit & 1);
  if (trace_buffer_.size() >= (3u << 20)) FlushTrace();
}

void Encoder::FlushTrace() {
  if (!trace_file_ || trace_buffer_.empty()) return;
  if (std::fwrite(trace_buffer_.data(), 1, trace_buffer_.size(), trace_file_)
      != trace_buffer_.size()) std::abort();
  trace_buffer_.clear();
}

void Encoder::Encode(int bit) {
  const unsigned int p = Discretize(p_->Predict());
  WriteTrace(p, bit);
  const unsigned int xmid = x1_ + ((x2_ - x1_) >> 16) * p +
      (((x2_ - x1_) & 0xffff) * p >> 16);
  if (bit) {
    x2_ = xmid;
  } else {
    x1_ = xmid + 1;
  }
  p_->Perceive(bit);

  while (((x1_^x2_) & 0xff000000) == 0) {
    WriteByte(x2_ >> 24);
    x1_ <<= 8;
    x2_ = (x2_ << 8) + 255;
  }
}

void Encoder::Flush() {
  while (((x1_^x2_) & 0xff000000) == 0) {
    WriteByte(x2_ >> 24);
    x1_ <<= 8;
    x2_ = (x2_ << 8) + 255;
  }
  WriteByte(x2_ >> 24);

  auto* data = reinterpret_cast<const char*>(out_.data());
  os_->write(data, out_.size());
  FlushTrace();
}

