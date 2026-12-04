# TF Tree Specification — ArUco `(0, 0, 0)` World Anchor

```
world (ArUco Exit/Launch Pad Center = 0, 0, 0)
 └── map (anchored to world via aruco_origin_anchor + GTSAM PriorFactor)
      └── odom (continuous VIO + OptFlow/ToF + GTSAM pose)
           └── base_link (Quadrotor CG, FLU: +X fwd, +Y left, +Z up)
                ├── oakd_link (+0.10, 0.00, +0.02)
                │    └── oakd_rgb_optical_frame (RDF)
                ├── laser_frame (0.00, 0.00, +0.09)
                ├── optflow_link (0.00, 0.00, -0.04)
                └── downward_cam_optical_frame (-0.04, 0.00, -0.05, pitch +90 deg)
```
