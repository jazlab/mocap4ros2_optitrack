# stamp and frame_id match /markers and /rigid_bodies for this callback.
std_msgs/Header header
# Local received-callback sequence, also in /markers and /rigid_bodies.
uint32 received_count
# Motive/NatNet iFrame. Can jump across transport losses or reset at source.
int32 native_frame_number
