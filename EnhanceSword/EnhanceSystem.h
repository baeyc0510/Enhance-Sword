#pragma once

#include "GameData.h"

// 강화 결과
struct EnhanceResult
{
	bool success;	// 강화 성공 여부
	int previousSwordId;  // 강화 전 검 Id
	int newSwordId;	// 강화 후 다음 검 Id

	// 실패 시 드롭 정보
	int droppedMaterialId;
	int droppedMaterialCount;
};

class EnhanceSystem
{
public:
	EnhanceSystem();

	// 강화 시도
	EnhanceResult TryEnhance(int swordId);

	// 마지막 강화 결과 반환
	const EnhanceResult& GetLastResult() const { return lastResult; }

	// 강화 가능 여부 확인
	bool CanEnhance(int swordId, string& errorMsg) const;

private:
	// 재료 드롭 계산
	void CalculateDropResult(const MaterialDropInfo& dropInfo, int& outMaterialId, int& outCount);

	// 마지막 강화 결과
	EnhanceResult lastResult;
};
