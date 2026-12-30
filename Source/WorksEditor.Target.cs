using UnrealBuildTool;
public class WorksEditorTarget : TargetRules {
 public WorksEditorTarget(TargetInfo Target) : base(Target) {
  Type=TargetType.Editor;
  DefaultBuildSettings=BuildSettingsVersion.V5;
  IncludeOrderVersion=EngineIncludeOrderVersion.Unreal5_4;
  ExtraModuleNames.Add("Works");
 }
}