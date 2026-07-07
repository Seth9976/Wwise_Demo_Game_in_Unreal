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
#include "Wwise/Packaging/Filters/WwiseAssetLibraryFilterLanguage.h"

#include <array>

WWISE_TEST_CASE(AssetFilter_Language, "Wwise::AssetLibraryEditor::AssetFilter_Language", "[ApplicationContextMask][SmokeFilter]")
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
	const WwiseDBString French("French(France)"_wwise_db);
	const WwiseDBString English("English(US)"_wwise_db);
	const WwiseDBString Invalid;

	constexpr uint32 NumFrenchAssets = 2;
	constexpr uint32 NumEnglishAssets = 2;

	uint32 FrenchID = AK_INVALID_UNIQUE_ID;
	uint32 EnglishID = AK_INVALID_UNIQUE_ID;
	auto ProjectDB = FWwiseProjectDatabase::Get();
	if(!ProjectDB->IsProjectDatabaseParsed())
	{
		return;
	}
	
	SECTION("Initialize ProjectDB")
	{
		CHECK(ProjectDB);
		
		const WwiseDataStructureScopeLock DataStructure(*ProjectDB);
		FrenchID = DataStructure.GetLanguageId(French);
		EnglishID = DataStructure.GetLanguageId(English);
		CHECK(FrenchID != AK_INVALID_UNIQUE_ID);
		CHECK(EnglishID != AK_INVALID_UNIQUE_ID);
	}

	// Filtering requires a FWwiseAssetLibraryProcessor and a FWwiseAssetLibraryFilteringSharedData
	FWwiseAssetLibraryProcessor* Processor = FWwiseAssetLibraryProcessor::Get();
	TUniquePtr<FWwiseAssetLibraryFilteringSharedData> FilteringSharedData;
	if(Processor)
	{
		FilteringSharedData = TUniquePtr<FWwiseAssetLibraryFilteringSharedData>(Processor->InstantiateSharedData(*ProjectDB));
		FWwiseAssetLibraryProcessor::GetRelevantAssets({"/Game"}, FilteringSharedData->AssetsData);
		Processor->RetrieveAssetMap(*FilteringSharedData);
	}

	// Construct the test objects
	FWwiseAssetLibraryInfo LibraryInfo;
	auto* Filter = NewObject<UWwiseAssetLibraryFilterLanguage>(GetTransientPackage());
	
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
	
	SECTION("One Language Filter")
	{
		Filter->SelectedLanguages.Empty();
		LibraryInfo.FilteredAssets.Empty();
		
		Filter->SelectedLanguages.Add(*French);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == NumFrenchAssets)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.LanguageId == FrenchID);
		}
	}
	
	SECTION("Two Languages Filter")
	{
		Filter->SelectedLanguages.Empty();
		LibraryInfo.FilteredAssets.Empty();

		Filter->SelectedLanguages.Add(*French);
		Filter->SelectedLanguages.Add(*English);

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == NumFrenchAssets + NumEnglishAssets)
		for(const auto& FilteredAsset : LibraryInfo.FilteredAssets)
		{
			CHECK(FilteredAsset.LanguageId == FrenchID || FilteredAsset.LanguageId == EnglishID);
		}
	}

	SECTION("Invalid Filter")
	{
		Filter->SelectedLanguages.Empty();
		LibraryInfo.FilteredAssets.Empty();

		Filter->SelectedLanguages.Add(*Invalid);
		
		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
		CHECK(LibraryInfo.FilteredAssets.Num() == 0)
	}

	SECTION("Empty Filter")
	{
		Filter->SelectedLanguages.Empty();
		LibraryInfo.FilteredAssets.Empty();

		Processor->FilterLibraryAssets(*FilteringSharedData, LibraryInfo, false);
	}
}

#endif // WWISE_UNIT_TESTS