/*******************************************************************************
The content of this file includes portions of the proprietary AUDIOKINETIC Wwise
Technology released in source code form as part of the game integration package.
The content of this file may not be used without valid licenses to the
AUDIOKINETIC Wwise Technology.
Note that the use of the game engine is subject to the Unreal(R) Engine End User
License Agreement at https://www.unrealengine.com/en-US/eula/unreal
 
License Usage
 
Licensees holding valid licenses to the AUDIOKINETIC Wwise Technology may use
this file in accordance with the end user license agreement provided with the
software or, alternatively, in accordance with the terms contained
in a written agreement between you and Audiokinetic Inc.
Copyright (c) 2026 Audiokinetic Inc.
*******************************************************************************/


using UnrealBuildTool;
using System.Collections.Generic;

public class WwiseDemoGameEditorTarget : TargetRules
{
	public WwiseDemoGameEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		ExtraModuleNames.AddRange(new string[]{
			"WwiseDemoGame", "WwiseSimpleExternalSource"
		});
        
		NativePointerMemberBehaviorOverride = PointerMemberBehavior.Disallow;

#if UE_5_1_OR_LATER
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
#endif
		
#if UE_5_4_OR_LATER
		bUseAdaptiveUnityBuild = false;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
#elif UE_5_3_OR_LATER
		bLegacyParentIncludePaths = false;
		CppStandard = CppStandardVersion.Default;
		DefaultBuildSettings = BuildSettingsVersion.V4;
#else
		DefaultBuildSettings = BuildSettingsVersion.V2;
#endif
		
#if !UE_5_0_OR_LATER
		if (Target.Platform == UnrealTargetPlatform.Mac)
		{
			string ReturnedVersion = UnrealBuildTool.Utils.RunLocalProcessAndReturnStdOut("xcodebuild", "-version");
			if (ReturnedVersion.Length > 10)
			{
				string[] Version = ReturnedVersion.Substring(6, 4).Split('.');
				if (Version.Length == 2)
				{
					var Major = int.Parse(Version[0]);
					var Minor = int.Parse(Version[1]);
					if (Major == 13 && Minor >= 4)
					{
						// Patch for getting Unreal 4.27 to build against Xcode 13.4.1
						bOverrideBuildEnvironment = true;
						AdditionalCompilerArguments = "-Wno-unused-but-set-variable";
					}
				}
			}
		}
#endif
		
		//bUseUnityBuild = false;
		//bUsePCHFiles = false;
	}
}
