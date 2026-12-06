// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class ZaxTonTarget : TargetRules
{
	public ZaxTonTarget(TargetInfo Target) : base(Target)
	{
        /*	Type = TargetType.Game;
            DefaultBuildSettings = BuildSettingsVersion.V5;
            IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
            ExtraModuleNames.Add("ZaxTon");*/

        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;

        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V7;
        ExtraModuleNames.AddRange(new string[] { "ZaxTon" });

    }
}
