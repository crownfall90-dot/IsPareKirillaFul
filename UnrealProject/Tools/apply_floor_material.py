# Import wood floor textures, build material, apply to UK_Floor on L_Main.
# Run via: Tools\apply_floor.bat  (or Unreal -ExecutePythonScript)
import unreal

TEX_DIR = "/Game/Materials/Floor/Textures"
MAT_DIR = "/Game/Materials/Floor"
MAT_PATH = f"{MAT_DIR}/M_WoodHerringboneFloor"
MAP_PATH = "/Game/Maps/L_Main"

DISK_TEX = r"D:\gamekirill\UnrealProject\Content\Materials\Floor\Textures"


def ensure_dir(path: str):
    if not unreal.EditorAssetLibrary.does_directory_exist(path):
        unreal.EditorAssetLibrary.make_directory(path)


def import_texture(asset_name: str, filename: str, compression, srgb: bool):
    dest = f"{TEX_DIR}/{asset_name}"
    if unreal.EditorAssetLibrary.does_asset_exist(dest):
        return unreal.EditorAssetLibrary.load_asset(dest)

    task = unreal.AssetImportTask()
    task.filename = f"{DISK_TEX}\\{filename}"
    task.destination_path = TEX_DIR
    task.destination_name = asset_name
    task.replace_existing = True
    task.automated = True
    task.save = True

    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    tex = unreal.EditorAssetLibrary.load_asset(dest)
    if tex:
        tex.set_editor_property("srgb", srgb)
        tex.set_editor_property("compression_settings", compression)
        unreal.EditorAssetLibrary.save_asset(dest)
    return tex


def create_material(color, normal, rough, ao):
    ensure_dir(MAT_DIR)
    if unreal.EditorAssetLibrary.does_asset_exist(MAT_PATH):
        unreal.EditorAssetLibrary.delete_asset(MAT_PATH)

    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    factory = unreal.MaterialFactoryNew()
    mat = asset_tools.create_asset("M_WoodHerringboneFloor", MAT_DIR, unreal.Material, factory)
    if not mat:
        unreal.log_error("Failed to create material")
        return None

    # UV tiling so large UK_Floor shows parquet pattern
    uv = unreal.MaterialEditingLibrary.create_material_expression(mat, unreal.MaterialExpressionTextureCoordinate, -450, 0)
    scale = unreal.MaterialEditingLibrary.create_material_expression(mat, unreal.MaterialExpressionConstant, -450, 120)
    scale.set_editor_property("r", 8.0)  # tile count
    mul = unreal.MaterialEditingLibrary.create_material_expression(mat, unreal.MaterialExpressionMultiply, -300, 40)
    unreal.MaterialEditingLibrary.connect_material_expressions(uv, "", mul, "A")
    unreal.MaterialEditingLibrary.connect_material_expressions(scale, "", mul, "B")

    def sample(tex_asset, y, sampler_type):
        samp = unreal.MaterialEditingLibrary.create_material_expression(mat, unreal.MaterialExpressionTextureSample, -100, y)
        samp.set_editor_property("texture", tex_asset)
        samp.set_editor_property("sampler_type", sampler_type)
        unreal.MaterialEditingLibrary.connect_material_expressions(mul, "", samp, "Coordinates")
        return samp

    c = sample(color, -200, unreal.MaterialSamplerType.SAMPLERTYPE_COLOR)
    n = sample(normal, 0, unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
    r = sample(rough, 200, unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)
    a = sample(ao, 400, unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)

    unreal.MaterialEditingLibrary.connect_material_property(c, "", unreal.MaterialProperty.MP_BASE_COLOR)
    unreal.MaterialEditingLibrary.connect_material_property(n, "", unreal.MaterialProperty.MP_NORMAL)
    unreal.MaterialEditingLibrary.connect_material_property(r, "R", unreal.MaterialProperty.MP_ROUGHNESS)
    unreal.MaterialEditingLibrary.connect_material_property(a, "R", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)

    unreal.MaterialEditingLibrary.layout_material_expressions(mat)
    unreal.MaterialEditingLibrary.recompile_material(mat)
    unreal.EditorAssetLibrary.save_asset(MAT_PATH)
    return mat


def apply_to_floor(mat):
    if unreal.EditorAssetLibrary.does_asset_exist(MAP_PATH):
        unreal.EditorLoadingAndSavingUtils.load_map(MAP_PATH)

    applied = 0
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        if not actor or not actor.get_actor_label().startswith("UK_Floor"):
            continue
        smc = actor.static_mesh_component
        if smc:
            smc.set_material(0, mat)
            applied += 1

    if applied == 0:
        unreal.log_warning("UK_Floor not found — material created but not applied")
    else:
        unreal.EditorLevelLibrary.save_current_level()
        unreal.log(f"Applied floor material to {applied} UK_Floor actor(s)")


def main():
    ensure_dir(TEX_DIR)
    ensure_dir(MAT_DIR)

    color = import_texture("T_Floor_Color", "T_Floor_Color.jpg", unreal.TextureCompressionSettings.TC_DEFAULT, True)
    normal = import_texture("T_Floor_Normal", "T_Floor_Normal.jpg", unreal.TextureCompressionSettings.TC_NORMALMAP, False)
    rough = import_texture("T_Floor_Roughness", "T_Floor_Roughness.jpg", unreal.TextureCompressionSettings.TC_DEFAULT, False)
    ao = import_texture("T_Floor_AO", "T_Floor_AO.jpg", unreal.TextureCompressionSettings.TC_DEFAULT, False)

    if not all([color, normal, rough, ao]):
        unreal.log_error(f"Texture import failed: color={color} normal={normal} rough={rough} ao={ao}")
        return

    mat = create_material(color, normal, rough, ao)
    if mat:
        apply_to_floor(mat)
        unreal.log("Floor setup complete: /Game/Materials/Floor/M_WoodHerringboneFloor")


if __name__ == "__main__":
    main()
