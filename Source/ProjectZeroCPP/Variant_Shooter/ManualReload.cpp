#include "ManualReload.h"
#include "ShooterCharacter.h"
#include "Weapons/ShooterWeapon.h"
#include "Weapons/ShooterWeaponHolder.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"

void AShooterCharacter::RequestManualReload()
{
    if (IsPlayerControlled() && IsValid(CurrentWeapon))
    {
        CurrentWeapon->RequestManualReload();
    }
}

void AShooterWeapon::RequestManualReload()
{
    if (!IsValid(PawnOwner) || !PawnOwner->IsPlayerControlled() ||
        CurrentBullets != 0 || MagazineSize <= 0)
    {
        return;
    }

    FTimerManager& Timers = GetWorld()->GetTimerManager();
    if (Timers.TimerExists(ManualReloadTimer))
    {
        return;
    }

    // Release a held trigger. Finishing a reload never starts firing.
    bIsFiring = false;
    Timers.SetTimer(ManualReloadTimer, this, &AShooterWeapon::FinishManualReload,
                    ProjectZeroReload::DurationSeconds, false);
}

void AShooterWeapon::FinishManualReload()
{
    if (!IsValid(PawnOwner) || !PawnOwner->IsPlayerControlled() ||
        CurrentBullets != 0 || !WeaponOwner)
    {
        return;
    }

    CurrentBullets = MagazineSize;
    WeaponOwner->UpdateWeaponHUD(CurrentBullets, MagazineSize);
}

void AShooterWeapon::CancelManualReload()
{
    GetWorld()->GetTimerManager().ClearTimer(ManualReloadTimer);
}

bool AShooterWeapon::CanFireWithAmmo() const
{
    return CurrentBullets > 0 &&
        !GetWorld()->GetTimerManager().TimerExists(ManualReloadTimer);
}

void AShooterWeapon::ConsumeRoundAndUpdateHUD()
{
    const bool bPlayer = IsValid(PawnOwner) && PawnOwner->IsPlayerControlled();
    CurrentBullets = ProjectZeroReload::AfterShot(CurrentBullets, MagazineSize, bPlayer);
    WeaponOwner->UpdateWeaponHUD(CurrentBullets, MagazineSize);
}
