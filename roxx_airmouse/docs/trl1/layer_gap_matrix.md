# TRL 1 -> TRL 2+ Layer Gap & Mitigation Matrix (Papers #1–#32)

| Layer | TRL 1 Papers | Identified Gap for ROXX 1m Corridor / Pi 5 Setup | Mitigation Module in `roxx_airmouse/` |
| :--- | :--- | :--- | :--- |
| L1 State Est. | #1, #4, #5, #6, #7, #8, #25, #27 | VIO drift on featureless corridor walls; cam-IMU & cam-LiDAR clock/extrinsic offsets | `roxx_gtsam_align` (iSAM2 + ArUco `(0,0,0)` prior), `health_gated_ekf.cpp`, `optflow_tof_node.cpp`, `temporal_offset_monitor.cpp` |
| L2 Mapping | #3, #9, #26, #28 | 2D LiDAR cannot detect 8 ft ceiling net or low overhead beams | `roxx_cartographer` (`5 cm` submaps) + `roxx_rtabmap/vertical_clearance_node.cpp` |
| L3 Survivor XY | #16, #17 | 2D bbox alone lacks world `(X,Y)` relative to `(0,0,0)` and duplicates across frames | `oakd_camera_params.py`, `depth_projection.py`, `human_xy_localizer.cpp`, `bytetrack_cpu.py`, `survivor_dedup.py`, `grid_box_mapper.py` |
| L4 Exploration | #2, #10–#13, #22–#24 | Slow frontier oscillation in 1m corridors; `#23` 839 ms planning latency caveat | `reactive_selector.cpp`, `fuel_tsp_tour.cpp`, `rrt_nbv_sampler.cpp` (`TBD – MEASURE`) |
| L5 Precision Land | #18–#21, #30–#32 | Single ArUco loses lock at close range (<0.4m) or high altitude (>2m) | `nested_aruco_pnp.cpp`, `aruco_origin_anchor.cpp`, `landing_sm_node.py` |
| L6 Nav2 & Safety | #14, #15, #29 | Standard inflation blocks 1.0m corridors; companion hang risks crash | `corridor_astar_plugin.cpp`, `nav2_params_1m.yaml`, `roxx_watchdog_rs` (`failsafe_fsm.rs`, `cbf_margin_guard.rs`) |
