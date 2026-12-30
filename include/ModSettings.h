#pragma once

namespace ModSettings {
    // Settings register themselves with REX::FIniSettingStore when constructed.
    inline REX::TIniSetting<bool> SprintInterruption{"Settings", "bEnableSprintInterruption", true};
    inline REX::TIniSetting<bool> ManualPetting{"Settings", "bManualPetting", true};
    inline REX::TIniSetting<bool> ManualHorseAttacks{"Settings", "bEnableManualHorseAttacks", true};
    inline REX::TIniSetting<bool> SwapHands{"Settings", "bSwapAttackInputs", false};
    inline REX::TIniSetting<bool> DisableModMovingJumpHeight{"Settings", "bDisableMovingJumpHeightChange", false};
    inline REX::TIniSetting<bool> GrazeSystem{"Settings", "bGrazeSystem", true};
    inline REX::TIniSetting<bool> SprintJumpKnock{"Settings", "bSprintJumpKnock", true};
    inline REX::TIniSetting<bool> HorseHitToleration{"Settings", "bHorseHitToleration", true};
    inline REX::TIniSetting<bool> RemoveNoKnockdownFlag{"Settings", "bRemoveNoKnockdownFlag", true};
    inline REX::TIniSetting<bool> SprintStop{"Settings", "bSprintStop", true};
    inline REX::TIniSetting<bool> SlopeSlide{"Settings", "bSlopeSliding", true};

    // inline REX::TIniSetting<float> _MT_WalkSlow{"MovementTypes", "fWalkSlow", 5.f};                        // Not Set
    inline REX::TIniSetting<float> _MT_WalkForward{"MovementTypes", "fWalkForward", 125.112000f};
    // inline REX::TIniSetting<float> _MT_TrotForwardSlow{"MovementTypes", "fTrotForwardSlow", 214.000000f};  // Not Set
    // inline REX::TIniSetting<float> _MT_TrotForward{"MovementTypes", "fTrotForward", 303.906006f};          // Not Set
    inline REX::TIniSetting<float> _MT_RunForward{"MovementTypes", "fRunForward", 500.000000f};
    inline REX::TIniSetting<float> _MT_Sprint{"MovementTypes", "fSprint", 1000.000000f};

    inline void ReadINI() {
        const auto ini = REX::FIniSettingStore::GetSingleton();
        ini->Init("Data/SKSE/Plugins/Horsepower.ini", "Data/SKSE/Plugins/HorsepowerCustom.ini");
        ini->Load();
    }

}  // namespace ModSettings