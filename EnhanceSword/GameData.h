#pragma once

#include <memory>
#include <string>
#include <vector>

using namespace std;

// 기본 아이템 데이터
struct ItemData
{
	int id;
	string name;
};

// 재료 아이템
struct MaterialData : ItemData
{
	MaterialData(int inId, const string& inName): ItemData{inId, inName}
	{
	}
};

// 강화 비용 타입
enum class CostType
{
	Money,
	Item
};

// 강화 정보
struct EnhanceInfo
{
	CostType costType;        // 비용 타입 (Money 또는 Item)
	// int requiredItemId;    // TODO: 아이템 비용 시스템 미구현
	long long requiredAmount; // 필요한 골드 또는 아이템 개수
	float successRate;        // 강화 성공 확률 (0.0~1.0)
};

// 재료 드롭 정보
struct ItemDropRate
{
	int dropCount;
	float rate;
};

struct MaterialDropInfo
{
	int materialId;
	vector<ItemDropRate> dropRates;

	bool IsValid() const
	{
		return materialId >= 0;
	}
};

// 검 데이터
struct SwordData : ItemData
{
	EnhanceInfo enhanceInfo; // 강화 정보
	long long sellCost;   // 판매 가격
	int requiredProtector; // 필요한 파괴방지권 개수
	MaterialDropInfo dropInfo; // 재료 드랍 정보

	SwordData(int inId, const string& inName, const EnhanceInfo& inEnhanceInfo, long long inSellCost, int inProtectorCnt,
	          const MaterialDropInfo& inDropInfo)
		: ItemData{inId, inName}, enhanceInfo(inEnhanceInfo), sellCost(inSellCost),
		  requiredProtector(inProtectorCnt), dropInfo(inDropInfo)
	{
	}
};

// 상점 아이템 타입
enum class ShopItemType
{
	Protector,  // 파괴방지권
	Warp        // 워프권
};

// 상점 판매 아이템
struct ShopItem
{
	ShopItemType type;
	long long cost;
	int value;  // Protector일 때는 개수, Warp일 때는 레벨

	ShopItem(ShopItemType inType, int inValue, long long inCost)
		: type(inType), cost(inCost), value(inValue)
	{
	}

	string GetItemName() const
	{
		if (type == ShopItemType::Protector)
		{
			return "깨짐 방지권 x " + to_string(value);
		}
		else  // Warp
		{
			return "+" + to_string(value) + " 워프권";
		}
	}
};

// 조합 결과물 종류
enum class CraftResultType
{
	Protector, // 파괴방지권
	Sword // 검
};

// 조합 레시피
struct CraftRecipe
{
	int materialId; // 필요한 재료 ID
	int materialCount; // 필요한 재료 개수
	CraftResultType resultType; // 결과물 타입
	int resultId; // 결과물 ID
	int resultCount; // 결과물 개수

	CraftRecipe(int inMatId, int inMatCnt, CraftResultType inResType, int inResId, int inResCnt = 1)
		: materialId(inMatId), materialCount(inMatCnt), resultType(inResType),
		  resultId(inResId), resultCount(inResCnt)
	{
	}
};

// 게임 데이터 관리 매니저
class DataManager
{
public:
	DataManager();

	void Initialize();

	const SwordData* GetSword(int id) const;
	const MaterialData* GetMaterial(int id) const;
	const vector<ShopItem>& GetShopItemList() const { return shopItemList; }
	const vector<CraftRecipe>& GetCraftRecipeList() const { return craftRecipes; }

private:
	vector<SwordData> swords;
	vector<MaterialData> materials;
	vector<ShopItem> shopItemList;
	vector<CraftRecipe> craftRecipes;
};