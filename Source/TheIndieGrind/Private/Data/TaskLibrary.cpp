#include "Data/TaskLibrary.h"

TArray<FTaskDefinition> UTaskLibrary::GetTasksForGenre(UDataTable* TaskTable, EGameGenre Genre)
{
	TArray<FTaskDefinition> Result;

	if (!TaskTable)
	{
		return Result;
	}

	TArray<FTaskDefinition*> AllRows;
	TaskTable->GetAllRows<FTaskDefinition>(TEXT("GetTasksForGenre"), AllRows);

	for (FTaskDefinition* Row : AllRows)
	{
		if (!Row)
		{
			continue;
		}

		// Empty ApplicableGenres means "applies to all genres"
		if (Row->ApplicableGenres.Num() == 0 || Row->ApplicableGenres.Contains(Genre))
		{
			Result.Add(*Row);
		}
	}

	return Result;
}