using PlasmaBuild.Core.Configuration;
using PlasmaBuild.Core.Rules;

public class EnginePluginAiTarget : TargetRules
{
    public EnginePluginAiTarget(BuildContext context) : base(context)
    {
        Type = TargetType.SharedLibrary;
        OutputName = "plEnginePluginAi";
        OutputDirectory = PlasmaPackageSdk.PackageBinaryDirectory(context);
        UsePCHFiles = true;
        UseUnityBuild = true;
        UseAdaptiveUnityBuild = true;
        UseIncrementalLinking = true;
        TargetDependencies.Add("AiPlugin");

        // Editor plugins load only into the editor, so an Android build of the package is its runtime plugins alone.
        SupportedPlatforms.Remove(TargetPlatform.Android);
        Enabled = context.Platform != TargetPlatform.Android;
        DisabledReason = "Editor plugins are built for the editor's platform only; build the runtime targets for Android.";

        ExtraModules.Add("EnginePluginAiModule");
        ExtraModules.Add("RecastModule");
    }
}
