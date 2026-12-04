from setuptools import setup
package_name = "roxx_downward_cam"
setup(
    name=package_name,
    version="0.1.0",
    packages=[package_name],
    data_files=[
        ("share/ament_index/resource_index/packages", ["resource/" + package_name]),
        ("share/" + package_name, ["package.xml"]),
    ],
    install_requires=["setuptools"],
    zip_safe=True,
    entry_points={
        "console_scripts": [
            "picam2_node = roxx_downward_cam.picam2_node:main",
            "uvc_or_sim_cam_node = roxx_downward_cam.uvc_or_sim_cam_node:main",
        ],
    },
)
