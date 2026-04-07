// Fill out your copyright notice in the Description page of Project Settings.


#include "TS_FunctionLibrary.h"

EHitDirection UTS_FunctionLibrary::GetHitDirection(const FVector& TargetForward, const FVector& InstigatorForward)
{
    const float DotResult = FVector::DotProduct(TargetForward, InstigatorForward);

    // 0.5 ~  1.0 (앞)
    // -0.5 ~ 0.5 (옆) -> 외적을 통해 왼손법칙을 활용하여 0보다 크면 오른쪽, 0보다 작으면 왼쪽
    // -1.0 ~ -0.5 (뒤)
    if (DotResult < -0.5f)
    {
        return EHitDirection::Back;
    }
    else if (DotResult > 0.5f)
    {
        return EHitDirection::Forward;
    }
    else
    {
        const FVector CrossResult = FVector::CrossProduct(TargetForward, InstigatorForward);
        if (CrossResult.Z > 0.f)
        {
            return EHitDirection::Right;
        }
        else
        {
            return EHitDirection::Left;
        }
    }
}

FName UTS_FunctionLibrary::GetHitDirectionName(const EHitDirection& HitDirection)
{
    switch (HitDirection)
    {
    case EHitDirection::Forward:
        return FName("Forward");
    case EHitDirection::Back:
        return FName("Back");
    case EHitDirection::Left:
        return FName("Left");
    case EHitDirection::Right:
        return FName("Right");
    default:
        return FName();
    }
}
