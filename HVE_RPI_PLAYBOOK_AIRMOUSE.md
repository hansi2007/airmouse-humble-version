# ROXX AirMouse — HVE Core + RPI Loop & `hve-builder` Playbook

> **Target Local Workspace:** `/home/techy_shashi/airmouse_ws_new/` (containing `dir.md`)  
> **OS / ROS / Kernel:** Ubuntu 22.04.5 LTS (Jammy) · **ROS 2 Humble** · `Linux 6.18.58.1-microsoft-standard-WSL2`  
> **Note:** Because this assistant runs in a remote sandbox and cannot write directly to `/home/techy_shashi/airmouse_ws_new/` on your WSL2 filesystem, copy **`bootstrap_hve_airmouse.sh`** and the prompts below into your WSL2 workspace to drive **`microsoft/hve-core`** locally.

---

## Step 1 — Install HVE Core in `/home/techy_shashi/airmouse_ws_new`

Open `/home/techy_shashi/airmouse_ws_new` in **VS Code (Remote - WSL)** or **Copilot CLI**:

1. **Option A (VS Code Extension — recommended):**
   - Install **`ise-hve-essentials.hve-core`** from the VS Code Marketplace (in WSL extension host).
   - This gives you **`RPI Agent`**, `/rpi`, `/rpi-research`, `/rpi-plan`, `/rpi-implement`, `/rpi-review`, `/rpi-refine`, and **`hve-builder`** immediately.
2. **Option B (Copilot CLI Plugin):**
   ```bash
   copilot plugin marketplace add microsoft/hve-core
   copilot plugin install hve-core@hve-core
   ```
3. **Option C (Repo-owned copy via `hve-core-installer`):**
   - If you want `.github/` files committed directly inside `/home/techy_shashi/airmouse_ws_new/`, invoke the `hve-core-installer` skill in Copilot Chat to install the RPI + coding components (recorded in `.hve-tracking.json`).

---

## Step 2 — Bootstrap Directories & Workspace Rules on WSL2

Copy `bootstrap_hve_airmouse.sh` into `/home/techy_shashi/airmouse_ws_new/` and run:

```bash
cd /home/techy_shashi/airmouse_ws_new
chmod +x bootstrap_hve_airmouse.sh
./bootstrap_hve_airmouse.sh /home/techy_shashi/airmouse_ws_new
```

This initializes:
- `.copilot-tracking/{research,plans,changes,reviews/plans,reviews/logs}/`
- `.github/copilot-instructions.md` (locked to **Ubuntu 22.04.5 + ROS 2 Humble + WSL2 + ArduCopter + OpenCV 4.5.4 + BT v3.8**)
- `.github/instructions/ros2-humble-cpp.instructions.md` and `ros2-humble-python.instructions.md`
- All target folders under `roxx_airmouse/` matching `dir.md`

---

## Step 3 — Use `hve-builder` to Create Custom AirMouse HVE Artifacts

Before running the RPI loop across all packages, use **`hve-builder`** in VS Code Copilot Chat to author and validate domain-specific skills & agents for your ROS 2 Humble / WSL2 stack:

### Prompt 1 — Build a `airmouse-humble-build` Skill with `hve-builder`
```text
Use hve-builder in author mode to create a workspace skill at
.github/skills/airmouse-humble-build/SKILL.md.

Requirements:
- Target OS: Ubuntu 22.04.5 LTS (Jammy), ROS 2 Humble, WSL2 (6.18.58.1-microsoft-standard-WSL2).
- Teach agents how to validate packages in roxx_airmouse/ros2_ws using:
  source /opt/ros/humble/setup.bash, ROS_LOCALHOST_ONLY=1,
  colcon build --packages-select <pkg>, colcon test --packages-select <pkg>,
  and C++/Python/Rust checks (ament_lint, pytest, cargo check).
- Enforce ArduCopter (not PX4), OpenCV 4.5.4 ArUco API, BehaviorTree.CPP v3.8,
  and Gazebo Fortress (ros-humble-ros-gz).
- Run hve-builder validation and review pass on the created SKILL.md.
```

### Prompt 2 — Build a `ros2-humble-rust-watchdog` Instruction File with `hve-builder`
```text
Use hve-builder to create .github/instructions/ros2-rust-watchdog.instructions.md
applying to **/roxx_watchdog_rs/**/*.rs and **/Cargo.toml.
Include safety invariants for the 11-state mission FSM, 5 failsafe triggers
(Low Battery, C2 Loss, Geofence/CBF, E-Stop, Recall), and non-blocking blackbox logging,
then run the hve-builder review check.
```

---

## Step 4 — Execute the Full HVE RPI Loop (`Research → Plan → Implement → Review → Refine`)

Run the RPI lifecycle **phase by phase** (never dump the entire monorepo into one giant implement prompt — HVE RPI works best when each subsystem goes through verified `Pxx` phases with `.copilot-tracking/` artifacts!).

### Cycle 1: Foundation (`roxx_interfaces` + `roxx_bringup` + `tools/wsl2`)

1. **Research (`/rpi-research`):**
   ```text
   /rpi-research
   Read /home/techy_shashi/airmouse_ws_new/dir.md and inspect roxx_airmouse/.
   Investigate what packages are installed in /opt/ros/humble and what exists
   on disk right now for roxx_interfaces, roxx_bringup, and tools/wsl2.
   Record exact ROS 2 Humble message/action dependencies (std_msgs, geometry_msgs,
   sensor_msgs, action_msgs, rmw_cyclonedds_cpp) and WSL2 DDS settings.
   Save research to .copilot-tracking/research/.
   ```
2. **Plan (`/rpi-plan`):**
   ```text
   /rpi-plan
   Using the Cycle 1 research artifact and dir.md, create a dated Pxx/Pxx-Txx plan
   to implement:
   - P01: roxx_interfaces (.msg, .srv, .action from dir.md)
   - P02: roxx_bringup (Humble configs, cyclonedds_wsl2.xml, launch files)
   - P03: tools/wsl2 (wsl2_env.sh, install_humble_deps.sh, usbipd_attach.ps1)
   Run the independent plan critique before implementation.
   ```
3. **Implement (`/rpi-implement`):**
   ```text
   /rpi-implement
   Execute P01, P02, and P03 from the approved plan.
   Build with `colcon build --packages-select roxx_interfaces roxx_bringup`
   under /opt/ros/humble and verify `ros2 interface show` on every custom
   msg/srv/action. Record truthful outputs in .copilot-tracking/changes/.
   ```
4. **Review & Refine (`/rpi-review` + `/rpi-refine`):**
   ```text
   /rpi-review
   Verify all files against dir.md, the approved P01–P03 plan, and build logs.
   Then run /rpi-refine to remove dead boilerplate or duplicate config.
   ```

---

### Cycle 2–6: Recommended Phased RPI Order Across the Rest of `dir.md`

Repeat **`/rpi-research` → `/rpi-plan` → `/rpi-implement` → `/rpi-review` (+ `/rpi-refine`)** for each cohesive group:

| Cycle | `dir.md` Scope | Key Verification Gate on Ubuntu 22.04 + Humble + WSL2 |
| :--- | :--- | :--- |
| **Cycle 2** | `roxx_drivers/` (`roxx_arducopter_bridge`, `roxx_oakd_driver`, `roxx_rplidar_driver`, `roxx_optflow_tof`, `roxx_downward_cam`) | `colcon build` + `colcon test` with WSL2 SITL/UVC mocks enabled (`optflow_sitl_bridge.cpp`, `uvc_or_sim_cam_node.py`) |
| **Cycle 3** | `layer1_state_estimation/` (`roxx_vio`, `roxx_lidar_odom`, `roxx_state_fusion`, `roxx_gtsam_align`) + `hardware/calibration/` | Links against Jammy `libgtsam-dev` & `robot_localization`; unit-test GTSAM ArUco `(0,0,0)` prior factor |
| **Cycle 4** | `layer2_mapping/` (`roxx_cartographer`, `roxx_rtabmap`) + `layer3_survivor_detection/` (`human_xy_localizer.cpp`, `depth_projection.py`, `grid_box_mapper.py`) | Unit-test `K^-1 [u,v,1]^T * d -> T_world_cam -> (X,Y)` accuracy & spatial dedup |
| **Cycle 5** | `layer5_precision_landing/` (`nested_aruco_pnp.cpp`, `aruco_origin_anchor.cpp`, `landing_sm_node.py`) + `layer4_exploration/` | Verify OpenCV **4.5.4** ArUco PnP compile & `PrecisionLand.action` state machine |
| **Cycle 6** | `layer6_nav_planning/` (`corridor_astar_plugin.cpp`, `BT v3.8` XMLs, `roxx_mission_manager`, `roxx_watchdog_rs`) + `simulation/` (Gazebo Fortress + ArduCopter SITL) | `cargo test` in `roxx_watchdog_rs`, Nav2 plugin load, and end-to-end Gazebo Fortress SITL run |

---

## Step 5 — Quick Rules for Keeping HVE Clean

1. **Reset chat (`/clear`) between RPI phases or cycles** — `.copilot-tracking/` files carry the state across fresh contexts cleanly.
2. **Never skip `/rpi-review` on a new layer** — it catches mismatched topic names, Humble vs Jazzy API drift (`BT v3` vs `v4`, OpenCV `4.5.4` vs `4.7+`), and missing `dir.md` files before they compound.
3. **Update `dir.md` only intentionally** — if `/rpi-plan` discovers a new file is required for Humble/WSL2, record the variance in `.copilot-tracking/changes/` and update `dir.md` explicitly.
