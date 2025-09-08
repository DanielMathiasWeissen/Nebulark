#pragma once
#include "CoreMinimal.h"
#include "CoriumInput.h"
#include "corium_math/Vector2.h"
#include "Common-cpp/inc/Common.h"
#include "NebularkInput.generated.h"

struct NEBULARK_API FNebularkInput {
    static const uint8_t LEFT = 1 << 0;
    static const uint8_t RIGHT = 1 << 1;
    static const uint8_t FORWARD = 1 << 2;
    static const uint8_t BACKWARDS = 1 << 3;
    
public:
    uint8_t _data{0};
    uint8_t _horizontal{128};
    uint8_t _vertical{128};
    uint8_t _angle{0};
    uint8_t _magnitude{0};

    FNebularkInput();
    FNebularkInput(const ExitGames::Common::JArray<nByte>* data);
    
    void SetDataLeft(bool value);
    void SetDataRight(bool value);
    void SetDataForward(bool value);
    void SetDataBackwards(bool value);
    bool DataIsLeft() const;
    bool DataIsRight() const;
    bool DataIsForward() const;
    bool DataIsBackward() const;

    //Convert from [1 255] to [-1 1] range
    static FCReal FromByteToFCReal(uint8_t byte);
    //Map from range [-1 1] to [1 255]
    static uint8_t FromFloatToByte(float value);

    FCVector2 GetNormalizedDirection() const;
    
    void SetHorizontal(float value);
    void SetVertical(float value);
    FCVector2 Direction() const;

    void Serialize(ExitGames::Common::JArray<nByte>& data) const;
};

UCLASS()
class NEBULARK_API ANebularkInput : public ACoriumInput
{
	GENERATED_BODY()

    virtual void BeginPlay() override;

protected:
    TWeakObjectPtr<class ANebularkPawn> LocalPlayer;
    FNebularkInput input;
    
	void MoveHorizontal(const FInputActionInstance& InputAction);
	void MoveVertical(const FInputActionInstance& InputAction);

    virtual void PollInput(ExitGames::Common::JArray<nByte>& inputData) override;

    virtual void SetupPlayerInputComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UInputAction> IA_MoveVertical{nullptr};
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UInputAction> IA_MoveHorizontal{nullptr};

public:
    void SetLocalPlayer(class ANebularkPawn *InLocal);
};