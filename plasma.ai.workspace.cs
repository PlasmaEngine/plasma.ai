// #pl-version 1

using PlasmaBuild.Core.Configuration;
using PlasmaBuild.Core.Rules;

public class PlasmaAiWorkspace : WorkspaceRules
{
    public PlasmaAiWorkspace(BuildContext context) : base(context)
    {
        TargetNames.Add("AiPlugin");

        // Android builds the runtime plugin only.
        if (context.Platform != TargetPlatform.Android)
        {
            TargetNames.Add("EnginePluginAi");
            TargetNames.Add("EditorPluginAi");
            TargetNames.Add("AiSemanticsTests");
        }
    }
}
