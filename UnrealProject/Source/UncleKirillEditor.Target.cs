// Copyright IsPareKirillaFul.
using UnrealBuildTool;
using System.Collections.Generic;

public class UncleKirillEditorTarget : TargetRules
{
	public UncleKirillEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("UncleKirill");
	}
}
