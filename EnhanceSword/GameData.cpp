#include "GameData.h"


DataManager::DataManager()
{
}

void DataManager::Initialize()
{
	// 재료 데이터
	materials = {
		MaterialData(0, "국적불분명 철조각"),
		MaterialData(1, "타우의 뼈 부스러기"),
		MaterialData(2, "빛 바랜 형광물질"),
		MaterialData(3, "스위스산 철조각"),
		MaterialData(4, "불꽃마검 손잡이"),
		MaterialData(5, "사악한 영혼"),
		MaterialData(6, "도끼 가루"),
		MaterialData(7, "투명 물질")
	};

	// 검 데이터
	swords = {
		SwordData(0, "낡은 단검", {CostType::Money, 300, 1.0f}, 0, 0, {-1}),
		SwordData(1, "쓸만한 단검", {CostType::Money, 300, 1.0f}, 150, 0, {-1}),
		SwordData(2, "견고한 단검", {CostType::Money, 500, 1.0f}, 400, 0, {-1}),
		SwordData(3, "바이킹 소드", {CostType::Money, 500, 0.95f}, 600, 0, {-1}),
		SwordData(4, "불타는 검", {CostType::Money, 1000, 0.95f}, 800, 0, {-1}),
		SwordData(5, "냉기의 소드", {CostType::Money, 1500, 0.90f}, 1600, 0, {-1}),
		SwordData(6, "양날 검", {CostType::Money, 2000, 0.90f}, 3500, 1, {0, {{1, 0.25f}, {2, 0.25f}, {3, 0.25f}, {4, 0.25f}}}),
		SwordData(7, "심판자의 대검", {CostType::Money, 2000, 0.90f}, 6100, 1, {0, {{1, 0.25f}, {2, 0.25f}, {3, 0.25f}, {4, 0.25f}}}),
		SwordData(8, "마력의 검", {CostType::Money, 3000, 0.85f}, 10000, 1, {0, {{1, 0.25f}, {2, 0.25f}, {3, 0.25f}, {4, 0.25f}}}),
		SwordData(9, "타우 스워드", {CostType::Money, 5000, 0.80f}, 20000, 1, {1, {{1, 0.25f}, {2, 0.25f}, {3, 0.25f}, {4, 0.25f}}}),
		SwordData(10, "형광검", {CostType::Money, 10900, 0.80f}, 35100, 1, {2, {{1, 0.25f}, {2, 0.25f}, {3, 0.25f}, {4, 0.25f}}}),
		SwordData(11, "피묻은 검", {CostType::Money, 20000, 0.75f}, 160000, 1, {3, {{1, 0.25f}, {2, 0.25f}, {3, 0.25f}, {4, 0.25f}}}),
		SwordData(12, "화염의 쌍검", {CostType::Money, 35000, 0.70f}, 350000, 1, {3, {{1, 0.25f}, {2, 0.25f}, {3, 0.25f}, {4, 0.25f}}}),
		SwordData(13, "불꽃 마검", {CostType::Money, 55000, 0.70f}, 1000000, 2, {4, {{1, 0.25f}, {2, 0.25f}, {3, 0.25f}, {4, 0.25f}}}),
		SwordData(14, "마검 아포피스", {CostType::Money, 100000, 0.65f}, 3000000, 3, {5, {{1, 0.25f}, {2, 0.25f}, {3, 0.25f}, {4, 0.25f}}}),
		SwordData(15, "데몬 배틀 엑스", {CostType::Money, 180000, 0.60f}, 7500000, 4, {6, {{1, 0.25f}, {2, 0.25f}, {3, 0.25f}, {4, 0.25f}}}),
		SwordData(16, "투명 검", {CostType::Money, 300000, 0.60f}, 14200000, 7, {7, {{1, 0.25f}, {2, 0.25f}, {3, 0.25f}, {4, 0.25f}}}),
		SwordData(17, "날렵한 용검", {CostType::Money, 300000, 0.55f}, 20000000, 9, {-1}),
		SwordData(18, "샤이니 소드", {CostType::Money, 500000, 0.50f}, 30000000, 10, {-1}),
		SwordData(19, "왕푸야샤", {CostType::Money, 800000, 0.50f}, 47500000, 12, {-1}),
		SwordData(20, "다색검", {CostType::Money, 1500000, 0.45f}, 68300000, 15, {-1}),
		// +21 이상: 아이템 비용 미구현
	};

	// 상점 판매 리스트 (이지모드 기준)
	shopItemList = {
		ShopItem(ShopItemType::Warp, 9, 1000000),
		ShopItem(ShopItemType::Warp, 13, 7000000),
		ShopItem(ShopItemType::Warp, 14, 10000000),
		ShopItem(ShopItemType::Warp, 15, 15000000),
		ShopItem(ShopItemType::Protector, 1, 1000000),
		ShopItem(ShopItemType::Protector, 3, 2500000),
	};

	// 조합소 리스트
	craftRecipes = {
		CraftRecipe(0, 5, CraftResultType::Protector, 0, 1), // 국적불분명 철조각 5개 -> 파괴방지권 1개
		CraftRecipe(1, 3, CraftResultType::Protector, 0, 1), // 타우의 뼈 부스러기 3개 -> 파괴방지권 1개
		CraftRecipe(2, 2, CraftResultType::Sword, 13, 1), // 빛 바랜 형광물질 2개 -> +13 불꽃 마검
		CraftRecipe(3, 3, CraftResultType::Protector, 0, 2), // 스위스산 철조각 3개 -> 파괴방지권 2개
		CraftRecipe(4, 2, CraftResultType::Sword, 16, 1), // 불꽃마검 손잡이 2개 -> +16 투명 검
		CraftRecipe(5, 6, CraftResultType::Sword, 19, 1), // 사악한 영혼 6개 -> +19 왕푸야샤
		CraftRecipe(6, 6, CraftResultType::Protector, 0, 10), // 도끼 가루 6개 -> 파괴방지권 10개
		CraftRecipe(7, 3, CraftResultType::Protector, 0, 9), // 투명 물질 3개 -> 파괴방지권 9개
	};
}

const SwordData* DataManager::GetSword(int id) const
{
	if (id >= 0 && id < swords.size())
	{
		return &swords[id];
	}
	return nullptr;
}

const MaterialData* DataManager::GetMaterial(int id) const
{
	if (id >= 0 && id < materials.size())
	{
		return &materials[id];
	}
	return nullptr;
}
