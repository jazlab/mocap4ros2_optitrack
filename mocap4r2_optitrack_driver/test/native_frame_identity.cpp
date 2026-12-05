#include <gtest/gtest.h>
#include "mocap4r2_optitrack_driver/frame_identity.hpp"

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
