#pragma once

#include "CoreMinimal.h"
#include "CreateWithCode/Items/ItemDefinition.h"
#include "InventoryTypes.generated.h"

USTRUCT(BlueprintType)
struct FInventoryEntry
{
    GENERATED_BODY()


public:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
    TObjectPtr<UItemDefinition> ItemDefinition {nullptr};

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
    int32 Quantity {0};


};
