#pragma once

#include <algorithm>
#include <bitset>
#include <cstdint>

namespace mocap4r2_optitrack_driver
{

// Count only native IDs older than the small reorder window. Duplicates and
// reordered packets in that window do not inflate a monotonic loss tally.
// Treat large clock/ID discontinuities as unknown, not as thousands of losses.
class FrameGapCounter
{
public:
  static constexpr int window = 16;

  void observe(int32_t native_frame)
  {
    const int64_t frame = native_frame;
    if (!initialized_) {
      anchor(frame);
      return;
    }
    const auto advance = frame - high_;
    if (advance < -2 * window) {
      old_run_ = old_run_ && frame == old_frame_ + 1 ? old_run_ + 1 : 1;
      old_frame_ = frame;
      if (old_run_ == 3) {
        ++discontinuities;
        anchor(frame);
      }
      return;
    }
    old_run_ = 0;
    if (advance <= 0) {
      if (frame >= low_) {
        seen_.set(static_cast<size_t>(-advance));
      }
      return;
    }
    if (advance > 1200) {
      ++discontinuities;
      anchor(frame);
      return;
    }
    const auto new_low = std::max(low_, frame - window);
    auto expired = new_low - low_;
    for (auto id = low_; id < new_low && id <= high_; ++id) {
      expired -= seen_.test(static_cast<size_t>(high_ - id));
    }
    missing += static_cast<uint64_t>(expired);
    seen_ <<= static_cast<size_t>(advance);
    seen_.set(0);
    low_ = new_low;
    high_ = frame;
  }

  uint64_t missing{0};
  uint64_t discontinuities{0};

private:
  void anchor(int64_t frame)
  {
    low_ = frame;
    high_ = frame;
    initialized_ = true;
    seen_.reset();
    seen_.set(0);
    old_run_ = 0;
  }

  bool initialized_{false};
  int64_t high_{0};
  int64_t old_frame_{0};
  int64_t low_{0};
  int old_run_{0};
  std::bitset<window + 1> seen_;
};

}  // namespace mocap4r2_optitrack_driver
