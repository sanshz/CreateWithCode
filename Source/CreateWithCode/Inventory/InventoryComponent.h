// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryTypes.h"
#include "InventoryComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryInitialized);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class CREATEWITHCODE_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()


public:
	UInventoryComponent();

	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool IsFull() const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 FindItemByID(FName ItemID) const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetItemCount(FName ItemID) const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool CanAddItem(UItemDefinition* ItemDefinition, int32 Quantity) const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool GetInventorySlot(int32 SlotIndex, FInventoryEntry& OutEntry) const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetInventoryCapacity() const;

	UFUNCTION(BlueprintPure, Category = "Inventory|Initialization")
	bool IsInventoryInitialized() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 AddItem(UItemDefinition* ItemDefinition, int32 Quantity);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 RemoveItem(FName ItemID, int32 Quantity);

	UFUNCTION(BlueprintCallable, Category = "Inventory|Slots")
	bool TransferSlot(int32 SourceIndex, int32 DestinationIndex);

	UFUNCTION(BlueprintCallable, Category = "Inventory|Slots")
	bool SplitStack(int32 SourceIndex, int32 DestinationIndex, int32 Quantity);

	UPROPERTY(BlueprintAssignable, Category = "Inventory|Events")
	FOnInventoryChanged OnInventoryChanged;

	UPROPERTY(BlueprintAssignable, Category = "Inventory|Events")
	FOnInventoryInitialized OnInventoryInitialized;


protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory", meta = (ClampMin = "1"))
	int32 DefaultCapacity {9};

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Inventory")
	TArray<FInventoryEntry> InventorySlots;


private:
	void InitializeInventory();

	UPROPERTY(VisibleInstanceOnly, Category = "Inventory|Initialization")
	bool bInventoryInitialized {false};


};
