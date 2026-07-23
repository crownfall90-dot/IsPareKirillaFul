# Import all Kommunalka CC0 textures and create PBR materials.
import unreal
import os

ROOT_DISK = r"D:\gamekirill\UnrealProject\Content\Materials\Kommunalka\Textures"
ROOT_GAME = "/Game/Materials/Kommunalka"
TEX_GAME = f"{ROOT_GAME}/Textures"

# role -> tiling
ROLES = {
    "Parquet": 6.0,
    "CorridorWood": 5.0,
    "KitchenTile": 4.0,
    "BathTile": 4.0,
    "Ceiling": 3.0,
    "WallPaint": 2.5,
    "Wallpaper": 2.0,
    "Balcony": 3.0,
    "DoorWood": 2.0,
    "Carpet": 3.0,
    "Fabric": 4.0,
    "Metal": 2.0,
    "Linoleum": 3.5,
}


def ensure_dir(path: str):
    if not unreal.EditorAssetLibrary.does_directory_exist(path):
        unreal.EditorAssetLibrary.make_directory(path)


def import_one(disk_path: str, dest_path: str, asset_name: str, is_normal: bool, srgb: bool):
    full = f"{dest_path}/{asset_name}"
    if unreal.EditorAssetLibrary.does_asset_exist(full):
        tex = unreal.EditorAssetLibrary.load_asset(full)
    else:
        task = unreal.AssetImportTask()
        task.filename = disk_path
        task.destination_path = dest_path
        task.destination_name = asset_name
        task.replace_existing = True
        task.automated = True
        task.save = True
        unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
        tex = unreal.EditorAssetLibrary.load_asset(full)
    if tex:
        tex.set_editor_property("srgb", srgb)
        tex.set_editor_property(
            "compression_settings",
            unreal.TextureCompressionSettings.TC_NORMALMAP if is_normal else unreal.TextureCompressionSettings.TC_DEFAULT,
        )
        unreal.EditorAssetLibrary.save_asset(full)
    return tex


def create_material(role: str, tiling: float, color, normal, rough, ao):
    mat_name = f"M_{role}"
    mat_path = f"{ROOT_GAME}/{mat_name}"
    if unreal.EditorAssetLibrary.does_asset_exist(mat_path):
        unreal.EditorAssetLibrary.delete_asset(mat_path)

    factory = unreal.MaterialFactoryNew()
    mat = unreal.AssetToolsHelpers.get_asset_tools().create_asset(mat_name, ROOT_GAME, unreal.Material, factory)
    if not mat:
        unreal.log_error(f"Failed material {mat_name}")
        return None

    uv = unreal.MaterialEditingLibrary.create_material_expression(mat, unreal.MaterialExpressionTextureCoordinate, -500, 0)
    scale = unreal.MaterialEditingLibrary.create_material_expression(mat, unreal.MaterialExpressionConstant, -500, 140)
    scale.set_editor_property("r", float(tiling))
    mul = unreal.MaterialEditingLibrary.create_material_expression(mat, unreal.MaterialExpressionMultiply, -350, 40)
    unreal.MaterialEditingLibrary.connect_material_expressions(uv, "", mul, "A")
    unreal.MaterialEditingLibrary.connect_material_expressions(scale, "", mul, "B")

    def samp(tex, y, stype):
        s = unreal.MaterialEditingLibrary.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -120, y)
        s.set_editor_property("texture", tex)
        s.set_editor_property("sampler_type", stype)
        unreal.MaterialEditingLibrary.connect_material_expressions(mul, "", s, "Coordinates")
        return s

    c = samp(color, -220, unreal.MaterialSamplerType.SAMPLERTYPE_COLOR)
    unreal.MaterialEditingLibrary.connect_material_property(c, "", unreal.MaterialProperty.MP_BASE_COLOR)
    if normal:
        n = samp(normal, -20, unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
        unreal.MaterialEditingLibrary.connect_material_property(n, "", unreal.MaterialProperty.MP_NORMAL)
    if rough:
        r = samp(rough, 180, unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)
        unreal.MaterialEditingLibrary.connect_material_property(r, "R", unreal.MaterialProperty.MP_ROUGHNESS)
    if ao:
        a = samp(ao, 360, unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)
        unreal.MaterialEditingLibrary.connect_material_property(a, "R", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)

    unreal.MaterialEditingLibrary.layout_material_expressions(mat)
    unreal.MaterialEditingLibrary.recompile_material(mat)
    unreal.EditorAssetLibrary.save_asset(mat_path)
    unreal.log(f"Created {mat_path}")
    return mat


def process_role(role: str, tiling: float):
    disk_dir = os.path.join(ROOT_DISK, role)
    if not os.path.isdir(disk_dir):
        unreal.log_warning(f"Missing textures for {role}")
        return
    dest = f"{TEX_GAME}/{role}"
    ensure_dir(dest)

    def find(suffix):
        for f in os.listdir(disk_dir):
            if suffix.lower() in f.lower() and f.lower().endswith((".jpg", ".png", ".jpeg")):
                return os.path.join(disk_dir, f)
        return None

    color_f = find("_Color")
    normal_f = find("_Normal")
    rough_f = find("_Roughness")
    ao_f = find("_AO")
    if not color_f:
        unreal.log_warning(f"No color for {role}")
        return

    color = import_one(color_f, dest, f"T_{role}_Color", False, True)
    normal = import_one(normal_f, dest, f"T_{role}_Normal", True, False) if normal_f else None
    rough = import_one(rough_f, dest, f"T_{role}_Roughness", False, False) if rough_f else None
    ao = import_one(ao_f, dest, f"T_{role}_AO", False, False) if ao_f else None
    create_material(role, tiling, color, normal, rough, ao)


def main():
    ensure_dir(ROOT_GAME)
    ensure_dir(TEX_GAME)
    for role, tiling in ROLES.items():
        process_role(role, tiling)
    unreal.log("Kommunalka materials pack ready under /Game/Materials/Kommunalka")


if __name__ == "__main__":
    main()
