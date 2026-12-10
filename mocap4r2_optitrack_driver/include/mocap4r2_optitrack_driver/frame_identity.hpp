#pragma once
#include <NatNetTypes.h>
#include "mocap4r2_optitrack_msgs/msg/frame_identity.hpp"

namespace mocap4r2_optitrack_driver
{
inline mocap4r2_optitrack_msgs::msg::FrameIdentity frame_identity(
    const sFrameOfMocapData &data, uint32_t received, const std_msgs::msg::Header &header)
{
  mocap4r2_optitrack_msgs::msg::FrameIdentity identity;
  identity.header = header;
  identity.received_count = received;
  identity.native_frame_number = data.iFrame;
  return identity;
}
}  // namespace mocap4r2_optitrack_driver
