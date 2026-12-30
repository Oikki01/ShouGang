# Load this small World Partition map once on editor startup. No changes to other maps.
import unreal
def _works_open():
    elapsed=[0]
    def tick(dt):
        elapsed[0]+=1
        if elapsed[0]<3:return
        try:
            w=unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
            if not w or w.get_path_name()!='/Game/Site/QianSteel.QianSteel':
                if elapsed[0]<70:return
            else:
                wp=unreal.WorldPartitionBlueprintLibrary
                desc=wp.get_actor_descs()
                if not desc and elapsed[0]<70:return
                wp.load_actors([v.guid for v in desc])
                ctx=unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem)
                a=unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
                cam=next((o for o in a.get_all_level_actors() if o.get_actor_label()=='01_Office'),None)
                if cam:ctx.set_level_viewport_camera_info(cam.get_actor_location(),cam.get_actor_rotation())
                unreal.log('QianSteel | World Partition loaded %d descriptors' % len(desc))
        except Exception as error:unreal.log_warning(str(error))
        unreal.unregister_slate_post_tick_callback(handle)
    handle=unreal.register_slate_post_tick_callback(tick)
if 'ExecutePythonScript' not in unreal.SystemLibrary.get_command_line() and '-run=' not in unreal.SystemLibrary.get_command_line().lower() and '-game' not in unreal.SystemLibrary.get_command_line().lower():
    _works_open()

