#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
REPO_ROOT="$(cd -- "${SCRIPT_DIR}/../.." && pwd -P)"
ROS_WS="${REPO_ROOT}/ros2_ws"
ROS_SRC="${ROS_WS}/src"
CYCLONEDDS_CONFIG="${ROS_SRC}/roxx_bringup/config/cyclonedds_wsl2.xml"
WATCHDOG_MANIFEST="${ROS_SRC}/layer6_nav_planning/roxx_mission_manager/roxx_watchdog_rs/Cargo.toml"
MODE=install
RUN_BUILD=1
CHECK_FAILED=0

usage() {
  cat <<'EOF'
Usage: install_humble_deps.sh [--check-only] [--skip-build]

Default: install the Ubuntu/ROS dependencies, validate configs, build the ROS
workspace and Rust watchdog, and run tests only when test registrations exist.

Options:
  --check-only   Do not install packages or build; run read-only preflight checks.
  --skip-build   Install dependencies and validate configs, but do not build.
  -h, --help     Show this help.
EOF
}

fail_check() {
  printf '[FAIL] %s\n' "$*" >&2
  CHECK_FAILED=1
}

warn() {
  printf '[WARN] %s\n' "$*" >&2
}

run_privileged() {
  if (( EUID == 0 )); then
    "$@"
  else
    sudo "$@"
  fi
}

for arg in "$@"; do
  case "$arg" in
    --check-only)
      MODE=check
      RUN_BUILD=0
      ;;
    --skip-build)
      RUN_BUILD=0
      ;;
    -h|--help)
      usage
      exit 0
      ;;
    *)
      printf 'Unknown option: %s\n' "$arg" >&2
      usage >&2
      exit 2
      ;;
  esac
done

check_host() {
  if [[ ! -r /etc/os-release ]]; then
    fail_check 'Cannot read /etc/os-release.'
    return
  fi

  # shellcheck disable=SC1091
  source /etc/os-release
  [[ "${ID:-}" == ubuntu && "${VERSION_ID:-}" == 22.04 ]] ||
    fail_check "Expected Ubuntu 22.04; found ${PRETTY_NAME:-unknown}."
  [[ "$(uname -m)" == x86_64 ]] ||
    fail_check "This installer targets WSL2 x86_64, not $(uname -m)."
  [[ "$(uname -r)" == *microsoft* ]] ||
    fail_check 'This installer targets WSL2; the running kernel is not identified as WSL.'
}

install_packages() {
  local -a packages=(
    build-essential cmake pkg-config git
    python3-colcon-common-extensions python3-rosdep python3-argcomplete
    python3-pip python3-pytest python3-yaml libxml2-utils
    libopencv-dev libopencv-contrib-dev libeigen3-dev cargo rustc
    ros-humble-ros-base
    ros-humble-rmw-cyclonedds-cpp
    ros-humble-navigation2 ros-humble-nav2-bringup ros-humble-nav2-smac-planner
    ros-humble-cartographer-ros ros-humble-rtabmap-ros
    ros-humble-robot-localization
    ros-humble-mavros ros-humble-mavros-extras
    ros-humble-depthai-ros ros-humble-ros-gz ros-humble-gtsam
    ros-humble-ament-lint-auto ros-humble-ament-lint-common
  )

  if (( EUID != 0 )); then
    command -v sudo >/dev/null 2>&1 || {
      printf 'sudo is required to install packages.\n' >&2
      return 1
    }
    sudo -v
  fi

  run_privileged apt-get update
  run_privileged apt-get install -y --no-install-recommends "${packages[@]}"

  if [[ ! -f /etc/ros/rosdep/sources.list.d/20-default.list ]]; then
    run_privileged rosdep init
  fi
  rosdep update
}

source_ros_environment() {
  if [[ ! -r /opt/ros/humble/setup.bash ]]; then
    fail_check 'ROS 2 Humble is missing; rerun without --check-only to install it.'
    return
  fi

  # shellcheck disable=SC1091
  set +u
  source /opt/ros/humble/setup.bash
  set -u
  export ROS_LOCALHOST_ONLY=1
  export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
  export CYCLONEDDS_URI="file://${CYCLONEDDS_CONFIG}"
  export QT_X11_NO_MITSHM=1
  export IGN_GAZEBO_RESOURCE_PATH="${REPO_ROOT}/simulation/models${IGN_GAZEBO_RESOURCE_PATH:+:${IGN_GAZEBO_RESOURCE_PATH}}"

  [[ "${ROS_DISTRO:-}" == humble ]] ||
    fail_check "Expected ROS_DISTRO=humble; found ${ROS_DISTRO:-unset}."
  [[ "${ROS_VERSION:-}" == 2 ]] ||
    fail_check "Expected ROS 2; found ROS_VERSION=${ROS_VERSION:-unset}."
  [[ -r "${CYCLONEDDS_CONFIG}" ]] ||
    fail_check "CycloneDDS configuration is missing: ${CYCLONEDDS_CONFIG}."
}

check_commands_and_versions() {
  local command_name
  for command_name in colcon rosdep ros2 ign xmllint pkg-config gcc g++ cmake python3 cargo; do
    command -v "${command_name}" >/dev/null 2>&1 ||
      fail_check "Required command is missing: ${command_name}."
  done

  if command -v python3 >/dev/null 2>&1; then
    python3 - <<'PY' || fail_check 'Python 3.10 is required.'
import sys
if sys.version_info[:2] != (3, 10):
    print(f"Found Python {sys.version.split()[0]}; expected 3.10.", file=sys.stderr)
    raise SystemExit(1)
print(f"Python {sys.version.split()[0]}")
PY
  fi

  if command -v gcc >/dev/null 2>&1; then
    local gcc_version
    gcc_version="$(gcc -dumpfullversion -dumpversion)"
    [[ "${gcc_version}" == 11.* ]] ||
      fail_check "Expected GCC 11.x; found ${gcc_version}."
  fi

  if command -v cmake >/dev/null 2>&1; then
    local cmake_version
    cmake_version="$(cmake --version | awk 'NR == 1 {print $3}')"
    [[ "${cmake_version}" == 3.22.* ]] ||
      fail_check "Expected CMake 3.22.x; found ${cmake_version}."
  fi

  if command -v pkg-config >/dev/null 2>&1; then
    local opencv_version gazebo_version
    opencv_version="$(pkg-config --modversion opencv4 2>/dev/null || true)"
    [[ "${opencv_version}" == 4.5.4* ]] ||
      fail_check "Expected OpenCV 4.5.4 for the ArUco code; found ${opencv_version:-not installed}."

    if [[ -n "${opencv_version}" ]] && command -v g++ >/dev/null 2>&1; then
      local -a opencv_cflags
      read -r -a opencv_cflags <<<"$(pkg-config --cflags opencv4)"
      if ! g++ -std=c++17 "${opencv_cflags[@]}" -fsyntax-only -x c++ - <<'CPP'
#include <opencv2/aruco.hpp>
#include <vector>
int main() {
  cv::Ptr<cv::aruco::Dictionary> dictionary =
      cv::aruco::getPredefinedDictionary(cv::aruco::DICT_4X4_50);
  std::vector<std::vector<cv::Point2f>> corners;
  std::vector<int> ids;
  cv::Mat image;
  cv::aruco::detectMarkers(image, dictionary, corners, ids);
}
CPP
      then
        fail_check 'OpenCV 4.5.4 ArUco C++ API compile probe failed.'
      fi
    fi

    gazebo_version="$(pkg-config --modversion ignition-gazebo6 2>/dev/null || true)"
    [[ "${gazebo_version}" == 6.* ]] ||
      fail_check "Gazebo Fortress (ignition-gazebo6) is missing; found ${gazebo_version:-not installed}."
  fi
}

check_ros_packages() {
  if ! command -v ros2 >/dev/null 2>&1; then
    fail_check 'ros2 is required to verify installed ROS packages.'
    return
  fi

  local package_name
  for package_name in \
    rmw_cyclonedds_cpp ros_gz_sim ros_gz_bridge nav2_bringup \
    nav2_smac_planner mavros_msgs
  do
    if ! env -u RMW_IMPLEMENTATION ros2 pkg prefix "${package_name}" >/dev/null 2>&1; then
      fail_check "Required ROS package is not available: ${package_name}."
    fi
  done

  local package
  for package in ros-humble-depthai-ros ros-humble-gtsam; do
    if ! dpkg-query -W -f='${Status}' "${package}" 2>/dev/null | grep -q 'install ok installed'; then
      fail_check "Required system package is not installed: ${package}."
    fi
  done
}

validate_configs() {
  local xml_file sdf_file

  if ! command -v xmllint >/dev/null 2>&1; then
    fail_check 'xmllint is required to validate XML, Xacro, and package manifests.'
  else
    while IFS= read -r -d '' xml_file; do
      if ! xmllint --noout "${xml_file}"; then
        fail_check "Invalid XML: ${xml_file#${REPO_ROOT}/}."
      fi
    done < <(find "${REPO_ROOT}" -type f \( -name '*.xml' -o -name '*.xacro' \) -print0)
  fi

  if ! command -v ign >/dev/null 2>&1; then
    fail_check 'Gazebo Fortress ign command is not available.'
  else
    while IFS= read -r -d '' sdf_file; do
      if ! ign sdf --check "${sdf_file}"; then
        fail_check "Invalid Gazebo SDF: ${sdf_file#${REPO_ROOT}/}."
      fi
    done < <(find "${REPO_ROOT}/simulation" -type f -name '*.sdf' -print0)
  fi

  if ! python3 - "${REPO_ROOT}" <<'PY'
from pathlib import Path
import sys
import xml.etree.ElementTree as ET
import yaml

root = Path(sys.argv[1])
errors = []
yaml_files = sorted((*root.rglob("*.yaml"), *root.rglob("*.yml")))
for path in yaml_files:
    try:
        yaml.safe_load(path.read_text(encoding="utf-8"))
    except Exception as exc:
        errors.append(f"{path.relative_to(root)}: invalid YAML: {exc}")

for path in sorted((root / "simulation").rglob("*.sdf")):
    try:
        sdf_root = ET.parse(path).getroot()
        if sdf_root.tag != "sdf" or sdf_root.attrib.get("version") != "1.8":
            errors.append(f"{path.relative_to(root)}: expected SDF version 1.8")
    except ET.ParseError as exc:
        errors.append(f"{path.relative_to(root)}: invalid SDF XML: {exc}")

tree_dir = root / "ros2_ws/src/layer6_nav_planning/behavior_trees"
for path in sorted(tree_dir.glob("*.xml")):
    try:
        tree_root = ET.parse(path).getroot()
        if tree_root.tag != "root" or tree_root.attrib.get("BTCPP_format") != "3":
            errors.append(f"{path.relative_to(root)}: root must declare BTCPP_format=\"3\"")
    except ET.ParseError as exc:
        errors.append(f"{path.relative_to(root)}: invalid BehaviorTree XML: {exc}")

if errors:
    for error in errors:
        print(f"[FAIL] {error}", file=sys.stderr)
    raise SystemExit(1)

print(f"Validated {len(yaml_files)} YAML files, SDF 1.8 worlds/models, and BehaviorTree.CPP v3 XML.")

for path in sorted((root / "hardware/calibration").rglob("*.yaml")):
    text = path.read_text(encoding="utf-8")
    if "TBD" in text.upper():
        print(f"[WARN] Calibration is marked unmeasured: {path.relative_to(root)}")
PY
  then
    fail_check 'Configuration syntax or required format validation failed.'
  fi

  if [[ -r "${CYCLONEDDS_CONFIG}" ]]; then
    grep -q '<NetworkInterface name="lo"' "${CYCLONEDDS_CONFIG}" ||
      fail_check 'CycloneDDS must bind to the WSL2 loopback interface.'
  fi
}

check_rosdep() {
  if [[ ! -d "${ROS_SRC}" ]]; then
    fail_check "ROS source tree not found: ${ROS_SRC}."
    return
  fi
  if ! command -v colcon >/dev/null 2>&1; then
    fail_check 'colcon is required to discover ROS packages.'
    return
  fi
  if ! command -v rosdep >/dev/null 2>&1; then
    fail_check 'rosdep is required to verify package dependencies.'
    return
  fi

  local package_count
  package_count="$(cd "${ROS_WS}" && colcon list --names-only | wc -l)"
  if (( package_count == 0 )); then
    fail_check 'colcon did not discover any ROS packages.'
  else
    printf '[OK] colcon discovered %s ROS packages.\n' "${package_count}"
  fi

  if [[ "${MODE}" == install ]]; then
    rosdep install --from-paths "${ROS_SRC}" --ignore-src --rosdistro humble -r -y
  elif ! rosdep check --from-paths "${ROS_SRC}" --ignore-src --rosdistro humble; then
    fail_check 'rosdep reports missing system dependencies.'
  fi
}

run_build_and_tests() {
  if (( RUN_BUILD == 0 )); then
    return
  fi

  (
    cd "${ROS_WS}"
    colcon build --symlink-install --event-handlers console_direct+ \
      --cmake-args -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=17
  )

  if grep -R -q -E 'ament_lint_auto|ament_add_(gtest|pytest_test)|add_test\(' \
    --include='CMakeLists.txt' --include='package.xml' --include='setup.py' "${ROS_SRC}"; then
    (
      cd "${ROS_WS}"
      colcon test --event-handlers console_direct+
      colcon test-result --all --verbose
    )
  else
    warn 'No ROS unit-test or ament-lint registrations were found; colcon test was not reported as passing.'
  fi

  if [[ -f "${WATCHDOG_MANIFEST}" ]]; then
    cargo check --manifest-path "${WATCHDOG_MANIFEST}"
  else
    warn "Rust watchdog manifest is absent: ${WATCHDOG_MANIFEST}."
  fi
}

printf '[ROXX] Workspace: %s\n' "${REPO_ROOT}"
check_host
if (( CHECK_FAILED != 0 )); then
  printf '[ROXX] Host does not match the supported WSL2 target; package installation stopped.\n' >&2
  exit 1
fi

if [[ "${MODE}" == install ]]; then
  install_packages
fi

source_ros_environment
check_commands_and_versions
check_ros_packages
check_rosdep
validate_configs

if (( CHECK_FAILED != 0 )); then
  printf '[ROXX] Preflight found blocking issues; see the messages above.\n' >&2
  exit 1
fi

if [[ "${MODE}" == install ]]; then
  run_build_and_tests
fi

if (( CHECK_FAILED != 0 )); then
  printf '[ROXX] Build or validation checks failed.\n' >&2
  exit 1
fi

if [[ "${MODE}" == install ]] && (( RUN_BUILD != 0 )); then
  warn 'Build and configuration checks do not prove hardware calibration or runtime flight safety.'
else
  warn 'This run did not compile the workspace or prove runtime flight safety.'
fi
warn 'Several C++ sensor, localization, and planning nodes are placeholders; a successful build does not mean they are operational.'
if ! command -v sim_vehicle.py >/dev/null 2>&1; then
  warn 'ArduPilot SITL (sim_vehicle.py) is not installed; full flight simulation was not run.'
fi
printf '[ROXX] Preflight complete.\n'
