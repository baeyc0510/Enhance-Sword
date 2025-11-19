#include "Inventory.h"


void InventoryList::AddItem(int itemId, int count)
{
	items[itemId] += count;
}

bool InventoryList::RemoveItem(int itemId, int count)
{
	if (items[itemId] >= count)
	{
		items[itemId] -= count;
		if (items[itemId] == 0)
		{
			items.erase(itemId);
		}
		return true;
	}
	return false;
}

int InventoryList::GetItemCount(int itemId) const
{
	if (items.count(itemId))
	{
		return items.find(itemId)->second;
	}
	return 0;
}

bool InventoryList::IsEmpty() const
{
	return items.empty();
}

void InventoryList::Clear()
{
	items.clear();
}

Inventory::Inventory()
{
	InitStartSword();
}

bool Inventory::RemoveSword(int swordId, int count)
{
	return swordList.RemoveItem(swordId, count);
}

int Inventory::GetSwordCount(int swordId) const
{
	return swordList.GetItemCount(swordId);
}

int Inventory::GetHighestSwordId() const
{
	int highest = -1;
	for (const auto& kvp : swordList.items)
	{
		if (kvp.second > 0 && kvp.first > highest)
		{
			highest = kvp.first;
		}
	}
	return highest;
}

void Inventory::AddMaterial(int materialId, int count)
{
	materialList.AddItem(materialId, count);
}

void Inventory::AddSword(int swordId, int count)
{
	swordList.AddItem(swordId, count);
}

bool Inventory::RemoveMaterial(int materialId, int count)
{
	return materialList.RemoveItem(materialId, count);
}

int Inventory::GetMaterialCount(int materialId) const
{
	return materialList.GetItemCount(materialId);
}

void Inventory::Reset()
{
	swordList.Clear();
	materialList.Clear();
	InitStartSword();
}

void Inventory::InitStartSword()
{
	swordList.items[0] = 1;
	currentSwordId = 0;
}
