// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryComponent.h"


UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();


	InitializeInventory();
	
}

void UInventoryComponent::InitializeInventory()
{
	if (bInventoryInitialized)
	{ return; }

	const int32 Capacity {FMath::Max(1, DefaultCapacity)};

	InventorySlots.SetNum(Capacity);

	bInventoryInitialized = true;

	OnInventoryInitialized.Broadcast();

}

bool UInventoryComponent::IsFull() const
{
	for (const FInventoryEntry& Entry : InventorySlots)
	{
		if (Entry.ItemDefinition == nullptr || Entry.Quantity <= 0)
		{ return false; }
	}

	return true;
}

int32 UInventoryComponent::FindItemByID(FName ItemID) const
{
	for (int32 Index {0}; Index < InventorySlots.Num(); ++Index)
	{
		const FInventoryEntry& Entry {InventorySlots[Index]};

		if (Entry.ItemDefinition != nullptr && Entry.Quantity > 0 && Entry.ItemDefinition->ItemID == ItemID)
		{ return Index; }
	}

	return INDEX_NONE;
}

int32 UInventoryComponent::GetItemCount(FName ItemID) const
{
	int32 TotalCount {0};

	for (const FInventoryEntry& Entry : InventorySlots)
	{
		if (Entry.ItemDefinition != nullptr && Entry.ItemDefinition->ItemID == ItemID)
		{ TotalCount += Entry.Quantity; }
	}

	return TotalCount;
}

int32 UInventoryComponent::GetInventoryCapacity() const
{ return InventorySlots.Num(); }

bool UInventoryComponent::IsInventoryInitialized() const
{ return bInventoryInitialized; }

bool UInventoryComponent::CanAddItem(UItemDefinition *ItemDefinition, int32 Quantity) const
{
	if (ItemDefinition == nullptr || Quantity <= 0)
	{ return false; }

	const int32 MaxStackSize {ItemDefinition->MaxStackSize};

	if (MaxStackSize <= 0)
	{ return false; }

	int64 AvailableSpace {0};

	for (const FInventoryEntry& Entry : InventorySlots)
	{
		if (Entry.ItemDefinition == ItemDefinition && Entry.Quantity > 0)
		{
			AvailableSpace += FMath::Max(0, MaxStackSize - Entry.Quantity);
		}
		else if (Entry.ItemDefinition == nullptr || Entry.Quantity == 0)
		{
			AvailableSpace += MaxStackSize;
		}

		if (AvailableSpace >= Quantity)
		{ return true; }
	}

	return false;
}

bool UInventoryComponent::GetInventorySlot(int32 SlotIndex, FInventoryEntry &OutEntry) const
{
	if (!InventorySlots.IsValidIndex(SlotIndex))
	{
		OutEntry = FInventoryEntry{};
		return false;
	}

	OutEntry = InventorySlots[SlotIndex];
	return true;
}

int32 UInventoryComponent::AddItem(UItemDefinition *ItemDefinition, int32 Quantity)
{
	if (ItemDefinition == nullptr || Quantity <= 0)
	{ return 0; }

	const int32 MaxStackSize {ItemDefinition->MaxStackSize};

	if (MaxStackSize <= 0)
	{ return 0; }

	int32 RemainingQuantity {Quantity};

	// Firstly fill existing stacks
	for (FInventoryEntry& Entry : InventorySlots)
	{
		if (RemainingQuantity <= 0)
		{ break; }

		if (Entry.ItemDefinition != ItemDefinition || Entry.Quantity <= 0)
		{ continue; }

		const int32 AvailableSpace {FMath::Max(0, MaxStackSize - Entry.Quantity)};

		const int32 AmountToAdd {FMath::Min(AvailableSpace, RemainingQuantity)};

		Entry.Quantity += AmountToAdd;
		RemainingQuantity -= AmountToAdd;
	}

	// Now use empty slots
	for (FInventoryEntry& Entry : InventorySlots)
	{
		if (RemainingQuantity <= 0)
		{ break; }

		if (Entry.ItemDefinition != nullptr || Entry.Quantity != 0)
		{ continue; }

		const int32 AmountToAdd {FMath::Min(MaxStackSize, RemainingQuantity)};

		Entry.ItemDefinition = ItemDefinition;
		Entry.Quantity = AmountToAdd;

		RemainingQuantity -= AmountToAdd;
	}

	const int32 AddedQuantity {Quantity - RemainingQuantity};

	if (AddedQuantity > 0)
	{ OnInventoryChanged.Broadcast(); }

	return AddedQuantity;
}

int32 UInventoryComponent::RemoveItem(FName ItemID, int32 Quantity)
{
	if (ItemID.IsNone() || Quantity <= 0)
	{ return 0; }

	int32 RemainingQuantity {Quantity};

	for (FInventoryEntry& Entry : InventorySlots)
	{
		if (RemainingQuantity <= 0)
		{ break; }

		if (Entry.ItemDefinition == nullptr || Entry.ItemDefinition->ItemID != ItemID || Entry.Quantity <= 0)
		{ continue; }

		const int32 AmountToRemove {FMath::Min(Entry.Quantity, RemainingQuantity)};

		Entry.Quantity -= AmountToRemove;
		RemainingQuantity -= AmountToRemove;

		if (Entry.Quantity == 0)
		{ Entry.ItemDefinition = nullptr; }
	}

	const int32 RemovedQuantity {Quantity - RemainingQuantity};

	if (RemovedQuantity > 0)
	{ OnInventoryChanged.Broadcast(); }

	return RemovedQuantity;
}

bool UInventoryComponent::TransferSlot(int32 SourceIndex, int32 DestinationIndex)
{
	if (!bInventoryInitialized || SourceIndex == DestinationIndex || !InventorySlots.IsValidIndex(SourceIndex) || !InventorySlots.IsValidIndex(DestinationIndex))
	{ return false; }

	FInventoryEntry& Source {InventorySlots[SourceIndex]};
	FInventoryEntry& Destination {InventorySlots[DestinationIndex]};

	if (Source.ItemDefinition == nullptr || Source.Quantity <= 0 || Source.ItemDefinition->MaxStackSize <= 0 || Source.Quantity > Source.ItemDefinition->MaxStackSize)
	{ return false; }

	if (Destination.ItemDefinition == nullptr && Destination.Quantity == 0)
	{
		InventorySlots.Swap(SourceIndex, DestinationIndex);

		OnInventoryChanged.Broadcast();
		return true;
	}

	if (Destination.ItemDefinition == nullptr || Destination.Quantity <= 0 || Destination.ItemDefinition->MaxStackSize <= 0 || Destination.Quantity > Destination.ItemDefinition->MaxStackSize)
	{ return false; }

	if (Source.ItemDefinition == Destination.ItemDefinition)
	{
		const int32 AvailableSpace {Destination.ItemDefinition->MaxStackSize - Destination.Quantity};

		if (AvailableSpace <= 0)
		{ return false; }

		const int32 AmountToMove {FMath::Min(Source.Quantity, AvailableSpace)};

		Destination.Quantity += AmountToMove;
		Source.Quantity -= AmountToMove;

		if (Source.Quantity == 0)
		{ Source.ItemDefinition = nullptr; }

		OnInventoryChanged.Broadcast();
		return true;
	}

	InventorySlots.Swap(SourceIndex, DestinationIndex);

	OnInventoryChanged.Broadcast();
	return true;
}

bool UInventoryComponent::SplitStack(int32 SourceIndex, int32 DestinationIndex, int32 Quantity)
{
	if (!bInventoryInitialized || SourceIndex == DestinationIndex || !InventorySlots.IsValidIndex(SourceIndex) || !InventorySlots.IsValidIndex(DestinationIndex) || Quantity <= 0)
	{ return false; }

	FInventoryEntry& Source {InventorySlots[SourceIndex]};
	FInventoryEntry& Destination {InventorySlots[DestinationIndex]};

	if (Source.ItemDefinition == nullptr || Source.Quantity <= 0 || Source.ItemDefinition->MaxStackSize <= 0 || Source.Quantity > Source.ItemDefinition->MaxStackSize)
	{ return false; }

	if (Quantity >= Source.Quantity)
	{ return false; }

	if (Destination.ItemDefinition != nullptr || Destination.Quantity != 0)
	{ return false; }

	if (Quantity > Source.ItemDefinition->MaxStackSize)
	{ return false; }

	Destination.ItemDefinition = Source.ItemDefinition;
	Destination.Quantity = Quantity;

	Source.Quantity -= Quantity;

	OnInventoryChanged.Broadcast();
	return true;
}
