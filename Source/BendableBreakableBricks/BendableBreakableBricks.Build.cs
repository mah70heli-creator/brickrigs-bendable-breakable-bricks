using UnrealBuildTool;

public class BendableBreakableBricks : ModuleRules
{
    public BendableBreakableBricks(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "UMG",
            "Slate",
            "SlateCore",
            "Chaos",
            "PhysicsCore",
            "GeometryCollectionEngine",
            "Niagara"
        });
    }
}
