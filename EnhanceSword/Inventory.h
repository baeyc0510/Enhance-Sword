#pragma once

#include <vector>
#include <map>

using namespace std;

struct InventoryList
{
	map<int, int> items;
	
	// 아이템 추가
	void AddItem(int itemId, int count = 1);
	// 아이템 제거 (성공시 true, 실패(수량 부족)시 false 반환)
	bool RemoveItem(int itemId, int count = 1);

	int GetItemCount(int itemId) const;
	bool IsEmpty() const;
	void Clear();
};

class Inventory
{
public:
	Inventory();

	// 검 관리
	void AddSword(int swordId, int count = 1);
	bool RemoveSword(int swordId, int count = 1);
	int GetSwordCount(int swordId) const;
	int GetHighestSwordId() const;
	const InventoryList& GetAllSwords() const { return swordList; }

	// 재료 관리
	void AddMaterial(int materialId, int count);
	bool RemoveMaterial(int materialId, int count);
	int GetMaterialCount(int materialId) const;
	const InventoryList& GetAllMaterials() const { return materialList; }

	// 현재 강화 중인 검
	int GetCurrentSwordId() const { return currentSwordId; }
	void SetCurrentSwordId(int swordId) { currentSwordId = swordId; }

	// 초기화
	void Reset();

private:
	void InitStartSword();

	InventoryList swordList; // 보유 중인 검 목록
	InventoryList materialList; // 보유 중인 재료템 목록
	int currentSwordId;
};
