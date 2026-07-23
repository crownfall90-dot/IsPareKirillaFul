// Copyright IsPareKirillaFul.
using UnrealBuildTool;
using System.Collections.Generic;

public class UncleKirillTarget : TargetRules
{
	public UncleKirillTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("UncleKirill");
	}
}
