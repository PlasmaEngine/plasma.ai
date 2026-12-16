using PlasmaBuild.Core.Configuration;
using PlasmaBuild.Core.Rules;

public class AiSemanticsTestsTarget : TargetRules
{
    public AiSemanticsTestsTarget(BuildContext context) : base(context)
    {
        Type = TargetType.Executable;
        OutputDirectory = PlasmaPackageSdk.PackageBinaryDirectory(context);
        ExtraModules.Add("AiSemanticsTestsModule");
        TargetDependencies.Add("AiPlugin");

        // A desktop console program; an Android build of the package is its runtime plugins alone.
        SupportedPlatforms.Remove(TargetPlatform.Android);
        Enabled = context.Platform != TargetPlatform.Android;
        DisabledReason = "The test program runs on the desktop only; build the runtime targets for Android.";
    }
}
