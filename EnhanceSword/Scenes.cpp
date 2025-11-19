#include "Scenes.h"
#include "GameInstance.h"
#include <iostream>

using namespace std;

// =================== TitleScene ===================
TitleScene::TitleScene() : SceneBase(SceneType::Title, "검 강화하기")
{
}

SceneType TitleScene::Run()
{
	DisplayTitle();
	cout << "\n1. 게임 시작\n";
	cout << "0. 종료\n";

	int choice = GetMenuInput(0, 1);

	if (choice == 1)
	{
		return SceneType::Enhance;
	}

	return SceneType::Exit;
}

// =================== EnhanceScene ===================
EnhanceScene::EnhanceScene()
	: SceneBase(SceneType::Enhance, "강화소")
{
}

void EnhanceScene::DisplayStatus()
{
	auto& game = GameInstance::Get();
	int swordId = game.GetInventory().GetCurrentSwordId();
	const SwordData* sword = game.GetDataManager().GetSword(swordId);

	if (!sword)
	{
		cout << "\n[오류] 현재 검 정보를 불러올 수 없습니다.\n";
		return;
	}

	cout << "\n----- 현재 상태 -----\n";
	cout << "보유 검: " << sword->name << " (+" << swordId << ")\n";
	cout << "강화 확률: " << (sword->enhanceInfo.successRate * 100.0f) << "%\n";
	cout << "강화 비용: " << sword->enhanceInfo.requiredAmount;

	if (sword->enhanceInfo.costType == CostType::Money)
	{
		cout << " 골드\n";
	}
	else
	{
		cout << " 아이템\n";
	}

	if (sword->sellCost > 0)
	{
		cout << "판매 가격: " << sword->sellCost << " 골드\n";
	}

	cout << "\n현재 골드: " << game.GetPlayer().GetMoney() << "\n";
	cout << "깨짐방지권: " << game.GetPlayer().GetProtectors() << "개\n";
}

SceneType EnhanceScene::Run()
{
	DisplayTitle();
	DisplayStatus();

	cout << "\n----- 메뉴 -----\n";
	cout << "1. 검 강화하기\n";
	cout << "2. 검 판매하기\n";
	cout << "3. 인벤토리 보기\n";
	cout << "4. 상점 방문\n";
	cout << "5. 조합소 방문\n";
	cout << "0. 게임 종료\n";

	auto& game = GameInstance::Get();
	int choice = GetMenuInput(0, 5);

	switch (choice)
	{
	case 1:
		{
			// 강화 시도
			int swordId = game.GetInventory().GetCurrentSwordId();
			string errorMsg;

			if (!game.GetEnhanceSystem().CanEnhance(swordId, errorMsg))
			{
				cout << "\n[강화 불가] " << errorMsg << "\n";
				Pause();
				return SceneType::Enhance;
			}

			EnhanceResult result = game.GetEnhanceSystem().TryEnhance(swordId);

			if (result.success)
			{
				const SwordData* newSword = game.GetDataManager().GetSword(result.newSwordId);
				cout << "\n[!!! 강화 성공 !!!]\n";
				cout << "축하합니다! 검이 [" << newSword->name << "]로 강화되었습니다!\n";
				Pause();
				return SceneType::Enhance;
			}
			else
			{
				cout << "\n[강화 실패]\n";
				cout << "안타깝게도 강화에 실패했습니다...\n";
				Pause();
				return SceneType::EnhanceFailed;
			}
		}

	case 2:
		{
			// 검 판매
			int swordId = game.GetInventory().GetCurrentSwordId();
			const SwordData* sword = game.GetDataManager().GetSword(swordId);

			if (!sword || sword->sellCost <= 0)
			{
				cout << "\n이 검은 판매할 수 없습니다.\n";
				Pause();
				return SceneType::Enhance;
			}

			cout << "\n정말로 검을 판매하시겠습니까? (" << sword->sellCost << " 골드)\n";
			cout << "1. 예  0. 아니오\n";
			int confirm = GetMenuInput(0, 1);

			if (confirm == 1)
			{
				// 판매 진행
				game.GetPlayer().AddMoney(sword->sellCost);
				game.GetInventory().RemoveSword(swordId);

				// 인벤토리에서 강화수치가 제일 높은 검을 찾아서 강화 대상으로 선택
				int highestSwordId = game.GetInventory().GetHighestSwordId();
				if (highestSwordId >= 0)
				{
					game.GetInventory().SetCurrentSwordId(highestSwordId);
				}
				else
				{
					game.GetInventory().AddSword(0);
					game.GetInventory().SetCurrentSwordId(0);
				}

				cout << "\n검을 판매했습니다. +" << sword->sellCost << " 골드\n";
				Pause();
			}

			return SceneType::Enhance;
		}
	case 3:
		return SceneType::Inventory;

	case 4:
		return SceneType::Shop;

	case 5:
		return SceneType::Craft;

	case 0:
		return SceneType::Exit;

	default:
		return SceneType::Enhance;
	}
}

// =================== EnhanceFailedScene ===================
EnhanceFailedScene::EnhanceFailedScene()
	: SceneBase(SceneType::EnhanceFailed, "강화 실패")
{
}

void EnhanceFailedScene::DisplayFailInfo()
{
	auto& game = GameInstance::Get();
	const EnhanceResult& result = game.GetEnhanceSystem().GetLastResult();
	const SwordData* sword = game.GetDataManager().GetSword(result.previousSwordId);

	cout << "\n검이 파괴되었습니다...\n";

	if (result.droppedMaterialId >= 0 && result.droppedMaterialCount > 0)
	{
		const MaterialData* material = game.GetDataManager().GetMaterial(result.droppedMaterialId);
		if (material)
		{
			cout << "\n파괴된 검에서 재료가 떨어졌습니다:\n";
			cout << "  - " << material->name << " x" << result.droppedMaterialCount << "\n";
		}
	}

	if (sword && sword->requiredProtector > 0)
	{
		cout << "\n파괴 방지권을 사용하여 검을 복구할 수 있습니다.\n";
		cout << "필요한 방지권 개수: " << sword->requiredProtector << "개\n";
		cout << "보유 방지권 개수: " << game.GetPlayer().GetProtectors() << "개\n";
	}
}

SceneType EnhanceFailedScene::Run()
{
	DisplayTitle();
	DisplayFailInfo();

	auto& game = GameInstance::Get();
	const EnhanceResult& result = game.GetEnhanceSystem().GetLastResult();
	const SwordData* sword = game.GetDataManager().GetSword(result.previousSwordId);

	cout << "\n----- 선택 -----\n";

	bool canUseProtector = (sword && sword->requiredProtector > 0 &&
		game.GetPlayer().GetProtectors() >= sword->requiredProtector);

	if (canUseProtector)
	{
		cout << "1. 깨짐방지권 사용하여 검 복구\n";
	}

	if (result.droppedMaterialId >= 0 && result.droppedMaterialCount > 0)
	{
		cout << "2. 재료 줍기\n";
	}

	cout << "0. 돌아가기\n";

	int maxChoice = 2;
	int choice = GetMenuInput(0, maxChoice);

	if (choice == 1 && canUseProtector)
	{
		// 깨짐방지권 사용
		if (game.GetPlayer().UseProtectors(sword->requiredProtector))
		{
			cout << "\n깨짐방지권을 사용하여 검을 복구했습니다!\n";
			Pause();
			return SceneType::Enhance;
		}
	}
	else if (choice == 2 && result.droppedMaterialId >= 0 && result.droppedMaterialCount > 0)
	{
		// 재료 줍기
		game.GetInventory().AddMaterial(result.droppedMaterialId, result.droppedMaterialCount);
		const MaterialData* material = game.GetDataManager().GetMaterial(result.droppedMaterialId);
		cout << "\n" << material->name << " x" << result.droppedMaterialCount << "를 획득했습니다!\n";
		Pause();
	}

	// 깨짐 방지권 사용 x --> 검 파괴 처리
	game.GetInventory().RemoveSword(result.previousSwordId);
	// 인벤토리에서 강화수치가 제일 높은 검을 찾아서 강화 대상으로 선택
	int highestSwordId = game.GetInventory().GetHighestSwordId();

	if (highestSwordId >= 0)
	{
		game.GetInventory().SetCurrentSwordId(highestSwordId);
	}
	else
	{
		game.GetInventory().AddSword(0);
		game.GetInventory().SetCurrentSwordId(0);
	}

	return SceneType::Enhance;
}

// =================== InventoryScene ===================
InventoryScene::InventoryScene()
	: SceneBase(SceneType::Inventory, "인벤토리")
{
}

void InventoryScene::DisplayInventory()
{
	cout << "\n----- 보유 검 -----\n";

	auto& game = GameInstance::Get();
	const auto& swords = game.GetInventory().GetAllSwords();
	if (swords.IsEmpty())
	{
		cout << "(없음)\n";
	}
	else
	{
		for (const auto& kvp : swords.items)
		{
			const SwordData* sword = game.GetDataManager().GetSword(kvp.first);
			if (!sword)
			{
				continue;
			}

			cout << "  - " << sword->name << " (+" << kvp.first << ") x" << kvp.second;
			if (kvp.first == game.GetInventory().GetCurrentSwordId())
			{
				cout << " [강화중]";
			}
			cout << "\n";
		}
	}

	cout << "\n----- 보유 재료 -----\n";
	const auto& materials = game.GetInventory().GetAllMaterials();
	if (materials.IsEmpty())
	{
		cout << "(없음)\n";
	}
	else
	{
		for (const auto& kvp : materials.items)
		{
			const MaterialData* material = game.GetDataManager().GetMaterial(kvp.first);
			if (material)
			{
				cout << "  - " << material->name << " x" << kvp.second << "\n";
			}
		}
	}
}

SceneType InventoryScene::Run()
{
	DisplayTitle();
	DisplayInventory();

	cout << "\n0. 돌아가기\n";
	GetMenuInput(0, 0);

	return SceneType::Enhance;
}

// =================== ShopScene ===================
ShopScene::ShopScene()
	: SceneBase(SceneType::Shop, "상점")
{
}

SceneType ShopScene::Run()
{
	DisplayTitle();

	auto& game = GameInstance::Get();
	const auto& shopItems = game.GetDataManager().GetShopItemList();

	cout << "\n현재 골드: " << game.GetPlayer().GetMoney() << " 골드\n";
	cout << "\n----- 상점 판매 목록 -----\n";

	for (size_t i = 0; i < shopItems.size(); ++i)
	{
		cout << (i + 1) << ". " << shopItems[i].GetItemName()
			<< " - " << shopItems[i].cost << " 골드\n";
	}

	cout << "0. 돌아가기\n";
	cout << "\n구매할 아이템 번호를 선택하세요: ";

	int choice = GetMenuInput(0, static_cast<int>(shopItems.size()));

	if (choice == 0)
	{
		return SceneType::Enhance;
	}

	// 아이템 구매 처리
	const auto& selectedItem = shopItems[choice - 1];

	if (game.GetPlayer().GetMoney() < selectedItem.cost)
	{
		cout << "\n골드가 부족합니다!\n";
		Pause();
		return SceneType::Shop;
	}

	// 골드 차감
	game.GetPlayer().AddMoney(-selectedItem.cost);

	// 아이템 지급
	if (selectedItem.type == ShopItemType::Protector)
	{
		game.GetPlayer().AddProtectors(selectedItem.value);
		cout << "\n[구매 완료] " << selectedItem.GetItemName() << "을(를) 구매했습니다!\n";
	}
	else if (selectedItem.type == ShopItemType::Warp)
	{
		// 워프권: 해당 강화 단계의 검을 지급
		game.GetInventory().AddSword(selectedItem.value);
		const auto* sword = game.GetDataManager().GetSword(selectedItem.value);
		cout << "\n[구매 완료] " << sword->name << " (+" << selectedItem.value << ")을(를) 획득했습니다!\n";
	}

	Pause();
	return SceneType::Shop;
}

// =================== CraftScene ===================
CraftScene::CraftScene()
	: SceneBase(SceneType::Craft, "조합소")
{
}

void CraftScene::DisplayRecipes()
{
	auto& game = GameInstance::Get();
	const auto& recipes = game.GetDataManager().GetCraftRecipeList();

	cout << "\n----- 조합 가능한 레시피 -----\n";

	for (size_t i = 0; i < recipes.size(); ++i)
	{
		const auto& recipe = recipes[i];
		const auto* material = game.GetDataManager().GetMaterial(recipe.materialId);
		int currentCount = game.GetInventory().GetMaterialCount(recipe.materialId);

		cout << (i + 1) << ". ";

		// 재료 정보
		cout << material->name << " x" << recipe.materialCount;
		cout << " (보유: " << currentCount << ") -> ";

		// 조합 결과 정보
		if (recipe.resultType == CraftResultType::Protector)
		{
			cout << "깨짐 방지권 x" << recipe.resultCount;
		}
		else if (recipe.resultType == CraftResultType::Sword)
		{
			const auto* sword = game.GetDataManager().GetSword(recipe.resultId);
			cout << sword->name << " (+" << recipe.resultId << ")";
		}

		// 조합 가능 여부
		if (currentCount < recipe.materialCount)
		{
			cout << " [재료 부족]";
		}

		cout << "\n";
	}
}

SceneType CraftScene::Run()
{
	DisplayTitle();

	auto& game = GameInstance::Get();
	const auto& recipes = game.GetDataManager().GetCraftRecipeList();
	auto& inventory = game.GetInventory();

	DisplayRecipes();

	cout << "\n0. 돌아가기\n";
	cout << "\n조합할 레시피 번호를 선택하세요: ";

	int choice = GetMenuInput(0, static_cast<int>(recipes.size()));

	if (choice == 0)
	{
		return SceneType::Enhance;
	}

	// 레시피 선택
	const auto& selectedRecipe = recipes[choice - 1];
	int currentCount = inventory.GetMaterialCount(selectedRecipe.materialId);

	// 재료 확인
	if (currentCount < selectedRecipe.materialCount)
	{
		cout << "\n재료가 부족합니다!\n";
		Pause();
		return SceneType::Craft;
	}

	// 재료 소모
	inventory.RemoveMaterial(selectedRecipe.materialId, selectedRecipe.materialCount);

	// 조합 결과 지급
	if (selectedRecipe.resultType == CraftResultType::Protector)
	{
		game.GetPlayer().AddProtectors(selectedRecipe.resultCount);
		cout << "\n[조합 완료] 깨짐 방지권 x" << selectedRecipe.resultCount << "을(를) 획득했습니다!\n";
	}
	else if (selectedRecipe.resultType == CraftResultType::Sword)
	{
		inventory.AddSword(selectedRecipe.resultId);
		const auto* sword = game.GetDataManager().GetSword(selectedRecipe.resultId);
		cout << "\n[조합 완료] " << sword->name << " (+" << selectedRecipe.resultId << ")을(를) 획득했습니다!\n";
	}

	Pause();
	return SceneType::Craft;
}
