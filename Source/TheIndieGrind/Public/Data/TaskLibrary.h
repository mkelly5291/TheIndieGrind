#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Data/TaskDefinition.h"
#include "TaskLibrary.generated.h"

UCLASS()
class THEINDIEGRIND_API UTaskLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Tasks")
	static TArray<FTaskDefinition> GetTasksForGenre(UDataTable* TaskTable, EGameGenre Genre);
};