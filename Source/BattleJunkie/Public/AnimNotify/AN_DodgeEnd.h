#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AN_DodgeEnd.generated.h"

/**
 * ドッジが終わったタイミングで通知
 */
UCLASS()
class BATTLEJUNKIE_API UAN_DodgeEnd : public UAnimNotify
{
	GENERATED_BODY()
	
public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};
