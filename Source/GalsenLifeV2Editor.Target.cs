using UnrealBuildTool;
using System.Collections.Generic;

public class GalsenLifeV2EditorTarget : TargetRules
{
	public GalsenLifeV2EditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		bOverrideBuildEnvironment = true;
		AdditionalCompilerArguments = "-Wno-deprecated-literal-operator -Wno-nontrivial-memaccess -Wno-unused-but-set-variable";
		ExtraModuleNames.AddRange(new string[] { "GalsenLife" });
	}
}
