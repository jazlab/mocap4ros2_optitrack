#include <gtest/gtest.h>
#include "mocap4r2_optitrack_driver/frame_identity.hpp"
#include "mocap4r2_optitrack_driver/frame_gap_counter.hpp"

TEST(FrameGapCounter, ReorderDoesNotCountAndConfirmedGapDoes)
{
  mocap4r2_optitrack_driver::FrameGapCounter counter;
  for (const auto id : {100, 102, 101, 102, 104}) {counter.observe(id);}
  for (int id = 105; id <= 119; ++id) {counter.observe(id);}
  EXPECT_EQ(counter.missing, 0u);
  counter.observe(120);
  EXPECT_EQ(counter.missing, 1u);
  counter.observe(103);  // After the reporting window.
  EXPECT_EQ(counter.missing, 1u);
}

TEST(FrameGapCounter, LongJumpAndRebootDoNotGuessLostFrames)
{
  mocap4r2_optitrack_driver::FrameGapCounter counter;
  counter.observe(100);
  counter.observe(4100);
  EXPECT_EQ(counter.discontinuities, 1u);
  counter.observe(20);    // An isolated old datagram is not a reboot.
  counter.observe(4101);
  EXPECT_EQ(counter.discontinuities, 1u);
  for (const auto id : {3, 4, 5, 6}) {counter.observe(id);}
  EXPECT_EQ(counter.discontinuities, 2u);
  EXPECT_EQ(counter.missing, 0u);
}

TEST(FrameIdentity, GapInNativeCounterNotHiddenByArrivalSequence)
{
  sFrameOfMocapData input{};
  std_msgs::msg::Header header;
  header.frame_id = "optitrack";
  uint32_t received = 0;
  for (int native : {100, 101, 103})
  {
    input.iFrame = native;
    header.stamp.nanosec += 8000000;
    auto msg = mocap4r2_optitrack_driver::frame_identity(input, ++received, header);
    EXPECT_EQ(msg.native_frame_number, native);
    EXPECT_EQ(msg.received_count, received);
    EXPECT_EQ(msg.header, header);
  }
}
