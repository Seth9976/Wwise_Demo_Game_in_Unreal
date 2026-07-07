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

#include "Wwise/WwiseUnitTests.h"
#if WWISE_UNIT_TESTS && UE_EDITOR

#include "Wwise/Packaging/WwiseAssetLibraryFilter.h"
#include "Wwise/Packaging/WwiseAssetLibraryFilteringSharedData.h"
#include "Wwise/Packaging/WwiseAssetLibraryProcessor.h"
#include "Wwise/Packaging/Filters/WwiseAssetLibraryTextFilter.h"

#include <array>

WWISE_TEST_CASE(AssetFilter_Text, "Wwise::AssetLibraryEditor::AssetFilter_Text", "[ApplicationContextMask][SmokeFilter]")
{
	SECTION("Test setup")
	{
		static const FString ExpectedProjectName(TEXT("WwiseDemoGame"));
		if(FString(FApp::GetProjectName()) != ExpectedProjectName)
		{
			return;
		}
	}

	// Setup for all tests
	auto ProjectDB = FWwiseProjectDatabase::Get();
	const WwiseDBString PlayUnreal("Play_UnrealInput"_wwise_db);
	const WwiseDBString Play(".*Play_.*"_wwise_db);
	const WwiseDBString Exclusion("!.*wav"_wwise_db);
	const WwiseDBString Empty;

	const int NumPlayAsset = 10;
	if(!ProjectDB || !ProjectDB->IsProjectDatabaseParsed())
	{
		return;
	}
	
	SECTION("Initialize ProjectDB")
	{
		CHECK(ProjectDB);
	}

	// Filtering requires a FWwiseAssetLibraryProcessor and a FWwiseAssetLibraryFilteringSharedData
	FWwiseAssetLibraryProcessor* Processor = FWwiseAssetLibraryProcessor::Get();
	TUniquePtr<FWwiseAssetLibraryFilteringSharedData> FilteringSharedData;
	if(Processor)
	{
		FilteringSharedData = TUniquePtr<FWwiseAssetLibraryFilteringSharedData>(Processor->InstantiateSharedData(*ProjectDB));
		FWwiseAssetLibraryProcessor::GetRelevantAssets({"/Game"}, FilteringSharedData->AssetsData);
		FilteringSharedData->bConsiderAssetsData = false;
		Processor->RetrieveAssetMap(*FilteringSharedData);
	}

	// Construct the test objects
	FWwiseAssetLibraryInfo LibraryInfo;
	auto* Filter = NewObject<UWwiseAssetLibraryTextFilter>(GetTransientPackage());
	
	SECTION("Initialize AssetLibraryProcessor, Filtering SharedData and filter")
	{
		CHECK(Processor);
		CHECK(FilteringSharedData.IsValid());
		CHECK(FilteringSharedData->Sources.Num() > 0)
		CHECK(Filter);
	}

	SECTION("None Filter")
	{
		LibraryInfo.Filters.Add(nullptr);
		LibraryInfo.FilteredAssets.Empty();
		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
	}

	// Set up Shared Testing Filter. This is used for all the tests below
	LibraryInfo.Filters.Empty();
	LibraryInfo.Filters.Add(Filter);
	
	SECTION("Basic Glob Name Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Play_UnrealInput", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 1)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.Name == "Play_UnrealInput");
		}
	}

	SECTION("Basic Glob SystemPath Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Event/10/Play_UnrealInput.bnk", EWwiseAssetLibraryTextFilterType::SystemPath, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 1)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.Name == "Play_UnrealInput");
		}
	}

	SECTION("Basic Glob PathInWwise Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Play_UnrealInput", EWwiseAssetLibraryTextFilterType::PathInWwise, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 1)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.Name == "Play_UnrealInput");
		}
	}

	SECTION("Wildcard Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Play_Unrea?Input", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 1)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.Name == "Play_UnrealInput");
		}
	}

	SECTION("Wildcard No-Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Play_UnrealInput?", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 0)
	}

	SECTION("Multiple Wildcard Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Play_Unrea??nput", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 1)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.Name == "Play_UnrealInput");
		}
	}

	SECTION("Star Wildcard Multiple Character Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Play_Unr*", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 1)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.Name == "Play_UnrealInput");
		}
	}

	SECTION("Star Wildcard Zero Character Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Play_UnrealInput*", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 1)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.Name == "Play_UnrealInput");
		}
	}

	SECTION("Star Wildcard at the start")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("*_S*", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() >= 1)
		bool PlaySubtitleFound = false;
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			if(FilteredAsset.Name == "Play_Subtitles")
			{
				PlaySubtitleFound = true;
			}
		}
		CHECK(PlaySubtitleFound);
	}

	SECTION("Star Wildcard at the end")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Play_*", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() >= 1)
		bool PlaySubtitleFound = false;
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			if(FilteredAsset.Name == "Play_Subtitles")
			{
				PlaySubtitleFound = true;
			}
		}
		CHECK(PlaySubtitleFound);
	}

	SECTION("Star Wildcard at the start No-Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("*gdsgsdfgsfd", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 0)
	}

	SECTION("Star Wildcard at the end No-Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("gdsgsdfgsfd*", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 0)
	}

	SECTION("Multiple Star Wildcard")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("*Play_*", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() >= 1)
		bool PlaySubtitleFound = false;
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			if(FilteredAsset.Name == "Play_Subtitles")
			{
				PlaySubtitleFound = true;
			}
		}
		CHECK(PlaySubtitleFound);
	}

	SECTION("Only Star Wildcard")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("*", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == FilteringSharedData->Sources.Num())
	}

	SECTION("Empty Glob Filter")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("", EWwiseAssetLibraryTextFilterType::Name, false, false);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 0)
	}

	SECTION("Empty Regex Filter")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("", EWwiseAssetLibraryTextFilterType::Name, false, true);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 0)
	}
	
	SECTION("Basic Regex Name Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Play_UnrealInput", EWwiseAssetLibraryTextFilterType::Name, false, true);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 1)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.Name == "Play_UnrealInput");
		}
	}
	
	SECTION("Basic Regex SystemPath Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Event/10/Play_UnrealInput.bnk", EWwiseAssetLibraryTextFilterType::SystemPath, false, true);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 1)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.Name == "Play_UnrealInput");
		}
	}

	SECTION("Basic Regex PathInWwise Match")
	{
		LibraryInfo.FilteredAssets.Empty();

		Filter->Reset("Play_UnrealInput", EWwiseAssetLibraryTextFilterType::PathInWwise, false, true);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 1)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.Name == "Play_UnrealInput");
		}
	}
}

#endif // WWISE_UNIT_TESTS