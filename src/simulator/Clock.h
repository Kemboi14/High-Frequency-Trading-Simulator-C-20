#pragma once

#include "common/Types.h"

namespace hft {

class Clock {
public:
  Clock() : current_time_(0) {}

  void set_time(Timestamp t) { current_time_ = t; }
  Timestamp now() const { return current_time_; }

  void advance_by(uint64_t ns) { current_time_ += ns; }

private:
  Timestamp current_time_;
};

} // namespace hft
