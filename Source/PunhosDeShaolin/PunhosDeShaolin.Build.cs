using System.IO;
using UnrealBuildTool;

public class PunhosDeShaolin : ModuleRules
{
	public PunhosDeShaolin(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// Sem unity build, como no Detonauto: os auxiliares de cada arquivo ficam em namespace anônimo
		// e o unity juntaria arquivos diferentes, fazendo nomes colidirem.
		bUseUnity = false;

		// Nucleo/: regras de combate em C++ puro, sem Unreal, testadas na nuvem por Tools/testar-nucleo.sh.
		PublicIncludePaths.Add(Path.Combine(ModuleDirectory, "Nucleo"));

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });

		// Niagara: o efeito em voo e o impacto dos projéteis (APDSProjetil).
		PrivateDependencyModuleNames.AddRange(new string[] { "Niagara", "AIModule" });
	}
}
