# Raspberry Pi 5 Compute & Offload Budget (`TBD – MEASURE`)
- **Myriad X VPU (OAK-D Lite):** Runs YOLOv6n `.blob` (6 SHAVEs) + stereo disparity hardware block.
- **Pi 5 Core 0:** `roxx_drivers` (OAK-D USB3, RPLIDAR UART, MAVROS UART), `roxx_watchdog_rs`.
- **Pi 5 Core 1:** `roxx_vio` + `roxx_gtsam_align` (iSAM2).
- **Pi 5 Core 2:** `roxx_cartographer` + `roxx_rtabmap` (`vertical_clearance_node`).
- **Pi 5 Core 3:** `Nav2` + `roxx_frontier_planner` + `roxx_mission_manager` + `roxx_gcs_bridge`.
- Note: Actual CPU%, RAM, and thermal throttling curves under 30-min load are `TBD – MEASURE`.
