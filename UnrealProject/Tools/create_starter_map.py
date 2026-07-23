# Create starter map L_Main with a simple floor for IsPareKirillaFul.
import unreal

MAP_PATH = "/Game/Maps/L_Main"

def ensure_dir(path: str):
    if not unreal.EditorAssetLibrary.does_directory_exist(path):
        unreal.EditorAssetLibrary.make_directory(path)

def main():
    ensure_dir("/Game")
    ensure_dir("/Game/Maps")

    # New blank level and save
    if unreal.EditorAssetLibrary.does_asset_exist(MAP_PATH):
        unreal.log("L_Main already exists, loading…")
        unreal.EditorLoadingAndSavingUtils.load_map(MAP_PATH)
    else:
        unreal.EditorLevelLibrary.new_level(MAP_PATH)

    # Clear leftover floors if re-running
    for actor in list(unreal.EditorLevelLibrary.get_all_level_actors()):
        if actor and actor.get_actor_label().startswith("UK_Floor"):
            unreal.EditorLevelLibrary.destroy_actor(actor)

    cube = unreal.EditorAssetLibrary.load_asset("/Engine/BasicShapes/Cube")
    if cube is None:
        unreal.log_error("Failed to load /Engine/BasicShapes/Cube")
        return

    floor = unreal.EditorLevelLibrary.spawn_actor_from_object(
        cube,
        unreal.Vector(0.0, 0.0, -50.0),
        unreal.Rotator(0.0, 0.0, 0.0),
    )
    if floor:
        floor.set_actor_label("UK_Floor")
        floor.set_actor_scale3d(unreal.Vector(40.0, 40.0, 1.0))  # 40m x 40m
        # Block collision for pawn
        try:
            smc = floor.static_mesh_component
            if smc:
                smc.set_collision_enabled(unreal.CollisionEnabled.QUERY_AND_PHYSICS)
                smc.set_collision_profile_name("BlockAll")
        except Exception as e:
            unreal.log_warning(f"Collision setup skipped: {e}")

    # Player start
    for actor in list(unreal.EditorLevelLibrary.get_all_level_actors()):
        if isinstance(actor, unreal.PlayerStart):
            unreal.EditorLevelLibrary.destroy_actor(actor)

    ps = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.PlayerStart,
        unreal.Vector(0.0, 0.0, 100.0),
        unreal.Rotator(0.0, 0.0, 0.0),
    )
    if ps:
        ps.set_actor_label("UK_PlayerStart")

    # Directional light + sky so it's not pitch black
    light = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.DirectionalLight,
        unreal.Vector(0.0, 0.0, 500.0),
        unreal.Rotator(-45.0, 30.0, 0.0),
    )
    if light:
        light.set_actor_label("UK_Sun")

    sky = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.SkyLight,
        unreal.Vector(0.0, 0.0, 400.0),
        unreal.Rotator(0.0, 0.0, 0.0),
    )
    if sky:
        sky.set_actor_label("UK_SkyLight")

    unreal.EditorLevelLibrary.save_current_level()
    unreal.log(f"Saved starter map: {MAP_PATH}")

if __name__ == "__main__":
    main()
