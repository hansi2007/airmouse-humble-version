"""[v3] Maps world (X,Y) coordinates relative to ArUco (0,0,0) onto 15x15 m arena grid box IDs."""
def xy_to_grid_box(x_m: float, y_m: float, cell_size_m: float = 2.0, origin_offset_x: float = 0.0, origin_offset_y: float = 0.0) -> str:
    col = max(0, int((x_m - origin_offset_x) // cell_size_m))
    row = max(0, int((y_m - origin_offset_y) // cell_size_m))
    col_letter = chr(ord("A") + min(col, 25))
    return f"BOX-{col_letter}{row + 1}"
