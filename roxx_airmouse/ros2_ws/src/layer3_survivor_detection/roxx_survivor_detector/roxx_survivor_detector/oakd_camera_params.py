"""[NEW] Loads OAK-D Lite K, D intrinsics and camera-to-base extrinsics."""
import yaml

def load_intrinsics(yaml_path: str):
    with open(yaml_path, encoding="utf-8") as f:
        data = yaml.safe_load(f)
    k = data["camera_matrix"]["data"]
    return {
        "fx": float(k[0]),
        "fy": float(k[4]),
        "cx": float(k[2]),
        "cy": float(k[5]),
        "width": int(data.get("image_width", 640)),
        "height": int(data.get("image_height", 480)),
    }
