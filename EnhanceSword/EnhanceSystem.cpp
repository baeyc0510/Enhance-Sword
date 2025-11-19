#include "EnhanceSystem.h"
#include "GameInstance.h"
#include <cstdlib>


EnhanceSystem::EnhanceSystem()
{
	lastResult = {false, -1, -1, -1, 0};
}

bool EnhanceSystem::CanEnhance(int swordId, string& errorMsg) const
{
	const SwordData* currentSword = GameInstance::Get().GetDataManager().GetSword(swordId);
	if (!currentSword)
	{
		errorMsg = "잘못된 검 데이터입니다.";
		return false;
	}

	// 다음 검이 존재하는지 확인
	const SwordData* nextSword = GameInstance::Get().GetDataManager().GetSword(swordId + 1);
	if (!nextSword)
	{
		errorMsg = "이미 최대 강화 단계입니다.";
		return false;
	}

	// 비용 확인
	const EnhanceInfo& info = currentSword->enhanceInfo;
	if (info.costType == CostType::Money)
	{
		Player& player = GameInstance::Get().GetPlayer();
		if (player.GetMoney() < info.requiredAmount)
		{
			errorMsg = "골드가 부족합니다.";
			return false;
		}
	}
	else if (info.costType == CostType::Item)
	{
		// TODO: 아이템 비용
		errorMsg = "미구현";
		return false;
	}

	return true;
}



EnhanceResult EnhanceSystem::TryEnhance(int swordId)
{
	const SwordData* currentSword = GameInstance::Get().GetDataManager().GetSword(swordId);
	const SwordData* nextSword = GameInstance::Get().GetDataManager().GetSword(swordId + 1);

	// lastResult를 기본값으로 초기화
	lastResult = {false, swordId, swordId, -1, 0};

	if (!currentSword || !nextSword)
	{
		return lastResult;
	}

	// 비용 차감
	const EnhanceInfo& info = currentSword->enhanceInfo;
	if (info.costType == CostType::Money)
	{
		Player& player = GameInstance::Get().GetPlayer();
		if (!player.SpendMoney(info.requiredAmount))
		{
			return lastResult;
		}
	}
	else if (info.costType == CostType::Item)
	{
		// TODO: 아이템 비용
	}

	// 강화 시도
	float randomValue = static_cast<float>(rand()) / RAND_MAX;

	if (randomValue <= info.successRate)
	{
		// 성공
		lastResult.success = true;
		lastResult.newSwordId = swordId + 1;

		Inventory& inventory = GameInstance::Get().GetInventory();
		inventory.RemoveSword(swordId);
		inventory.AddSword(swordId + 1);
		inventory.SetCurrentSwordId(swordId + 1);
	}
	else
	{
		// 실패 - 재료 드랍
		if (currentSword->dropInfo.IsValid())
		{
			CalculateDropResult(currentSword->dropInfo, lastResult.droppedMaterialId, lastResult.droppedMaterialCount);
		}
	}

	return lastResult;
}

void EnhanceSystem::CalculateDropResult(const MaterialDropInfo& inDropInfo, int& outMaterialId, int& outCount)
{
	outMaterialId = inDropInfo.materialId;
	outCount = 0;

	if (inDropInfo.dropRates.empty())
	{
		return;
	}

	float randomValue = static_cast<float>(rand()) / RAND_MAX;
	float accumulated = 0.0f;

	for (const auto& dropRate : inDropInfo.dropRates)
	{
		accumulated += dropRate.rate;
		if (randomValue <= accumulated)
		{
			outCount = dropRate.dropCount;
			break;
		}
	}
}
