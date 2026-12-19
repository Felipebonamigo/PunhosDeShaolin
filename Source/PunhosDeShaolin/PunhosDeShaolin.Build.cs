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
		// EngineSettings: UGameMapsSettings, para mandar o controle 0 ao jogador 2 quando o 1 está no teclado.
		// ApplicationCore: IPlatformInputDeviceMapper, para contar os controles conectados.
		// MoviePlayer, UMG, Slate e SlateCore: a tela de carregamento entre as fases (UPDSInstanciaDoJogo).
		// OnlineSubsystem e OnlineSubsystemUtils: as conquistas na plataforma (Steam; nos consoles, a mesma interface).
		// MotionWarping: o passo do golpe até o alvo (UPDSComponenteCorpo); o plugin já está ligado no .uproject.
		PrivateDependencyModuleNames.AddRange(new string[] { "Niagara", "AIModule", "EngineSettings", "ApplicationCore",
			"MoviePlayer", "UMG", "Slate", "SlateCore", "OnlineSubsystem", "OnlineSubsystemUtils", "MotionWarping" });

		// Data/*.csv e as traduções em Data/en/*.csv vão dentro do pacote (UFS), em todas as plataformas: o jogo lê as tabelas na hora do Play pelo
		// FPaths::ProjectDir()/Data, e nos consoles não há arquivo solto ao lado do executável. A lista é feita quando o
		// UBT lê este arquivo e fica guardada: CSV NOVO em Data/ pede tocar este arquivo (ou compilar com
		// -NoUBTMakefiles) antes de empacotar. No jogo empacotado, mudar um CSV pede empacotar de novo.
		string PastaDeDados = Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", "Data"));
		if (Directory.Exists(PastaDeDados))
		{
			foreach (string Tabela in Directory.GetFiles(PastaDeDados, "*.csv", SearchOption.AllDirectories))
			{
				RuntimeDependencies.Add(Tabela, StagedFileType.UFS);
			}
		}
	}
}
