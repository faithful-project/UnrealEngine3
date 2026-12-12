#include "RetailEditorFrame.h"
#include "BusyCursor.h"
#include "EditorLevelDocument.h"
#include "FileDialog.h"
#include "FileHelpers.h"
#include "LevelUtils.h"
#include "MRUList.h"
#include "RetailEditorModes.h"
#include "UnEdTran.h"

namespace
{
UBOOL SaveWorldToFile(UWorld* World, const FFilename& Filename, UBOOL bAutosave)
{
	UPackage* Package = World ? Cast<UPackage>(World->GetOuter()) : NULL;
	if (!Package)
	{
		return FALSE;
	}

	const FString PackageName = Filename.GetBaseFilename();
	const FString Path = Filename.GetPath() * Filename.GetCleanFilename();
	if (!bAutosave && !Package->Rename(*PackageName, NULL, REN_Test))
	{
		appMsgf(AMT_OK, *LocalizeUnrealEd("Error_PackageNameExists"));
		return FALSE;
	}
	if (GFileManager->IsReadOnly(*Path))
	{
		appMsgf(AMT_OK, LocalizeSecure(LocalizeUnrealEd("PackageFileIsReadOnly"), *Path));
		return FALSE;
	}

	const FScopedBusyCursor BusyCursor;
	GWarn->BeginSlowTask(*LocalizeUnrealEd("SavingMap"), TRUE);
	const UBOOL bSaved = World->SaveWorld(Path, !bAutosave, bAutosave, FALSE);
	GWarn->EndSlowTask();

	if (bSaved && !bAutosave)
	{
		Package->Rename(*PackageName, NULL, REN_ForceNoResetLoaders);
	}
	return bSaved;
}

UBOOL CanSaveMap(UWorld* World)
{
	if (!World || !World->PersistentLevel)
	{
		return FALSE;
	}
	if (World->GetOutermost()->PackageFlags & PKG_Cooked)
	{
		appMsgf(AMT_OK, *LocalizeUnrealEd("Error_OperationDisallowedOnCookedContent"));
		return FALSE;
	}
	if (FLevelUtils::IsLevelLocked(World->PersistentLevel))
	{
		appMsgf(AMT_OK, *LocalizeUnrealEd("Error_OperationDisallowedOnLockedLevel"));
		return FALSE;
	}
	return TRUE;
}
}

UBOOL FEditorFileUtils::SaveLevel(ULevel* Level, const FFilename& DefaultFilename)
{
	UWorld* World = Level ? Cast<UWorld>(Level->GetOuter()) : NULL;
	if (!World)
	{
		return FALSE;
	}
	FFilename Filename = UE3::EditorLevelDocument::GetFilename(World);
	if (Filename.IsEmpty())
	{
		Filename = DefaultFilename;
		if (Filename.IsEmpty() && World != GWorld)
		{
			FString PackageFilename;
			if (GPackageFileCache->FindPackageFile(*World->GetOutermost()->GetName(), NULL, PackageFilename))
			{
				Filename = FFilename(PackageFilename);
			}
		}
	}
	return Filename.IsEmpty() ? SaveAs(World) : SaveMap(World, Filename);
}

UBOOL FEditorFileUtils::SaveAs(UObject* LevelObject)
{
	UWorld* World = Cast<UWorld>(LevelObject);
	if (!World)
	{
		return FALSE;
	}
	const FFilename Filename = UE3::EditorLevelDocument::GetFilename(World);
	const FString Directory = Filename.IsEmpty() ? GApp->LastDir[LD_UNR] : Filename.GetPath();
	const FString DefaultName = Filename.IsEmpty()
		? FString::Printf(TEXT("%s.%s"), *LocalizeUnrealEd("Untitled"), *GApp->DefaultMapExt)
		: Filename.GetCleanFilename();
	WxFileDialog Dialog(GApp->EditorFrame, *LocalizeUnrealEd("SaveAs"), *Directory, *DefaultName,
		*GetFilterString(FI_Save), wxSAVE | wxOVERWRITE_PROMPT);
	return Dialog.ShowModal() == wxID_OK && SaveMap(World, FFilename(Dialog.GetPath().c_str()));
}

UBOOL FEditorFileUtils::SaveMap(UWorld* World, const FFilename& Filename)
{
	if (!CanSaveMap(World))
	{
		return FALSE;
	}
	UE3::RetailUnrealEd::FEditorModeTools& ModeTools = UE3::RetailUnrealEd::GEditorModeTools();
	if (ModeTools.GetCurrentModeID() == UE3::RetailUnrealEd::EM_InterpEdit)
	{
		if (!appMsgf(AMT_YesNo, *LocalizeUnrealEd("Prompt_21")))
		{
			return FALSE;
		}
		ModeTools.SetCurrentMode(UE3::RetailUnrealEd::EM_Default);
	}

	GWorld->UpdateCullDistanceVolumes();
	UE3::EditorLevelDocument::SaveViewportViews(World);
	const UBOOL bSaved = SaveWorldToFile(World, Filename, FALSE);
	if (bSaved)
	{
		UE3::EditorLevelDocument::RegisterLevelFilename(World, Filename);
		World->MarkPackageDirty(FALSE);
		GApp->EditorFrame->GetMRUFiles()->AddMRUItem(Filename);
		GApp->LastDir[LD_UNR] = Filename.GetPath();
		GCallbackEvent->Send(CALLBACK_LevelDirtied);
	}

	GEditor->Trans->Reset(*LocalizeUnrealEd("MapSaved"));
	GFileManager->SetDefaultDirectory();
	return bSaved;
}

UBOOL FEditorFileUtils::AutosaveMap(const FString& Directory, INT Index)
{
	const FScopedBusyCursor BusyCursor;
	GWorld->UpdateCullDistanceVolumes();
	TArray<UWorld*> Worlds;
	FLevelUtils::GetWorlds(Worlds, TRUE);
	UBOOL bSaved = FALSE;
	for (INT WorldIndex = 0; WorldIndex < Worlds.Num(); ++WorldIndex)
	{
		UWorld* World = Worlds(WorldIndex);
		UPackage* Package = CastChecked<UPackage>(World->GetOuter());
		if (!Package->IsDirty()) continue;
		const FString Name = FFilename(Package->GetName()).GetBaseFilename();
		const FFilename Filename(Directory * FString::Printf(TEXT("%s_Auto%i.%s"), *Name, Index, *GApp->DefaultMapExt));
		bSaved |= SaveWorldToFile(World, Filename, TRUE);
		Package->MarkPackageDirty();
	}
	return bSaved;
}
