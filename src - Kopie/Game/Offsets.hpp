#pragma once
#include <cstddef>
#include <cstdint>

// ⚠ OFFSETS REMOVED for public release
// You need to find/generate your own offsets using cs2-dumper or reclass
// https://github.com/a2x/cs2-dumper
namespace offsets {

// client.dll module RVAs – ALL ZEROED OUT
inline constexpr std::ptrdiff_t dwCSGOInput              = 0x0;
inline constexpr std::ptrdiff_t dwEntityList              = 0x0;
inline constexpr std::ptrdiff_t dwGameEntitySystem        = 0x0;
inline constexpr std::ptrdiff_t dwGameRules               = 0x0;
inline constexpr std::ptrdiff_t dwGlobalVars               = 0x0;
inline constexpr std::ptrdiff_t dwGlowManager              = 0x0;
inline constexpr std::ptrdiff_t dwLocalPlayerController    = 0x0;
inline constexpr std::ptrdiff_t dwLocalPlayerPawn          = 0x0;
inline constexpr std::ptrdiff_t dwPrediction               = 0x0;
inline constexpr std::ptrdiff_t dwSensitivity              = 0x0;
inline constexpr std::ptrdiff_t dwViewAngles               = 0x0;
inline constexpr std::ptrdiff_t dwViewMatrix               = 0x0;
inline constexpr std::ptrdiff_t dwViewRender               = 0x0;
inline constexpr std::ptrdiff_t dwWeaponC4                 = 0x0;

// CBasePlayerController
inline constexpr std::ptrdiff_t m_iszPlayerName           = 0x0;
inline constexpr std::ptrdiff_t m_steamID                 = 0x0;

// CCSPlayerController
inline constexpr std::ptrdiff_t m_hPlayerPawn             = 0x0;
inline constexpr std::ptrdiff_t m_iPing                   = 0x0;
inline constexpr std::ptrdiff_t m_iScore                  = 0x0;
inline constexpr std::ptrdiff_t m_iCompetitiveRanking     = 0x0;
inline constexpr std::ptrdiff_t m_sSanitizedPlayerName    = 0x0;
inline constexpr std::ptrdiff_t m_pInventoryServices      = 0x0;
inline constexpr std::ptrdiff_t m_pInGameMoneyServices    = 0x0;

// CCSPlayerController_InGameMoneyServices
inline constexpr std::ptrdiff_t m_iAccount                = 0x0;

// C_BaseEntity
inline constexpr std::ptrdiff_t m_pGameSceneNode          = 0x0;
inline constexpr std::ptrdiff_t m_iHealth                 = 0x0;
inline constexpr std::ptrdiff_t m_iMaxHealth              = 0x0;
inline constexpr std::ptrdiff_t m_lifeState               = 0x0;
inline constexpr std::ptrdiff_t m_iTeamNum                = 0x0;
inline constexpr std::ptrdiff_t m_fFlags                  = 0x0;
inline constexpr std::ptrdiff_t m_vecAbsVelocity          = 0x0;
inline constexpr std::ptrdiff_t m_hOwnerEntity            = 0x0;

// C_BaseModelEntity
inline constexpr std::ptrdiff_t m_Glow                    = 0x0;
inline constexpr std::ptrdiff_t m_vecViewOffset           = 0x0;

// CGlowProperty
inline constexpr std::ptrdiff_t m_glowColorOverride        = 0x0;
inline constexpr std::ptrdiff_t m_bGlowing                 = 0x0;
inline constexpr std::ptrdiff_t m_nGlowStyle               = 0x0;

// CGameSceneNode
inline constexpr std::ptrdiff_t m_vecOrigin                = 0x0;
inline constexpr std::ptrdiff_t m_vecAbsOrigin             = 0x0;

// CSkeletonInstance / CModelState
inline constexpr std::ptrdiff_t m_modelState              = 0x0;
inline constexpr std::ptrdiff_t m_boneArrayOffset         = 0x0;

// C_BasePlayerPawn
inline constexpr std::ptrdiff_t m_pWeaponServices         = 0x0;
inline constexpr std::ptrdiff_t m_pCameraServices         = 0x0;
inline constexpr std::ptrdiff_t m_pObserverServices       = 0x0;
inline constexpr std::ptrdiff_t m_pMovementServices       = 0x0;
inline constexpr std::ptrdiff_t v_angle                   = 0x0;
inline constexpr std::ptrdiff_t m_vOldOrigin              = 0x0;
inline constexpr std::ptrdiff_t m_hController             = 0x0;

// C_CSPlayerPawnBase
inline constexpr std::ptrdiff_t m_flFlashBangTime          = 0x0;
inline constexpr std::ptrdiff_t m_hOriginalController     = 0x0;

// C_CSPlayerPawn
inline constexpr std::ptrdiff_t m_pAimPunchServices       = 0x0;
inline constexpr std::ptrdiff_t m_bIsScoped               = 0x0;
inline constexpr std::ptrdiff_t m_bIsDefusing             = 0x0;
inline constexpr std::ptrdiff_t m_iShotsFired             = 0x0;
inline constexpr std::ptrdiff_t m_flVelocityModifier      = 0x0;
inline constexpr std::ptrdiff_t m_ArmorValue              = 0x0;
inline constexpr std::ptrdiff_t m_iIDEntIndex             = 0x0;
inline constexpr std::ptrdiff_t m_entitySpottedState      = 0x0;
inline constexpr std::ptrdiff_t m_bInBuyZone              = 0x0;
inline constexpr std::ptrdiff_t m_bInBombZone             = 0x0;

// CCSPlayerBase_CameraServices
inline constexpr std::ptrdiff_t m_iFOV                    = 0x0;
inline constexpr std::ptrdiff_t m_iFOVStart               = 0x0;
inline constexpr std::ptrdiff_t m_flFOVRate               = 0x0;

// CPlayer_ObserverServices
inline constexpr std::ptrdiff_t m_iObserverMode           = 0x0;
inline constexpr std::ptrdiff_t m_hObserverTarget         = 0x0;

// CCSPlayer_AimPunchServices
inline constexpr std::ptrdiff_t m_predictableBaseAngle    = 0x0;

// C_BasePlayerWeapon
inline constexpr std::ptrdiff_t m_iClip1                  = 0x0;

// C_CSWeaponBase
inline constexpr std::ptrdiff_t m_bInReload               = 0x0;
inline constexpr std::ptrdiff_t m_iOriginalTeamNumber     = 0x0;

// EntitySpottedState_t
inline constexpr std::ptrdiff_t m_bSpotted                = 0x0;
inline constexpr std::ptrdiff_t m_bSpottedByMask          = 0x0;

// C_SmokeGrenadeProjectile
inline constexpr std::ptrdiff_t m_nSmokeEffectTickBegin   = 0x0;
inline constexpr std::ptrdiff_t m_bDidSmokeEffect         = 0x0;
inline constexpr std::ptrdiff_t m_nRandomSeed              = 0x0;
inline constexpr std::ptrdiff_t m_vSmokeColor              = 0x0;
inline constexpr std::ptrdiff_t m_vSmokeDetonationPos      = 0x0;
inline constexpr std::ptrdiff_t m_VoxelFrameData           = 0x0;
inline constexpr std::ptrdiff_t m_nVoxelFrameDataSize      = 0x0;
inline constexpr std::ptrdiff_t m_nVoxelUpdate             = 0x0;
inline constexpr std::ptrdiff_t m_bSmokeVolumeDataReceived = 0x0;
inline constexpr std::ptrdiff_t m_bSmokeEffectSpawned      = 0x0;

// C_PlantedC4
inline constexpr std::ptrdiff_t m_bBombTicking            = 0x0;
inline constexpr std::ptrdiff_t m_flC4Blow                = 0x0;
inline constexpr std::ptrdiff_t m_bBombDefused            = 0x0;
inline constexpr std::ptrdiff_t m_hBombDefuser            = 0x0;

// C_C4
inline constexpr std::ptrdiff_t m_bBombPlanted            = 0x0;

} // namespace offsets
