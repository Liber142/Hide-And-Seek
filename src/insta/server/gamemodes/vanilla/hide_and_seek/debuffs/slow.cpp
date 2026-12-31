#include "slow.h"

#include <engine/shared/protocol.h>

#include <generated/protocol.h>

#include <game/gamecore.h>
#include <game/server/gamecontext.h>

#include <algorithm>

CSlowDebuff::CSlowDebuff(CCharacter *pCharacter, int DurationSeconds) :
	CBaseDebuff(pCharacter, DurationSeconds)
{
}

void CSlowDebuff::ModifyTuning(CTuningParams &Tuning) const
{
	const float SlowFactor = Config()->m_SvSlowStrenght * 0.01;
	Tuning.m_GroundControlSpeed = Tuning.m_GroundControlSpeed * SlowFactor;
	Tuning.m_GroundControlAccel = Tuning.m_GroundControlAccel * SlowFactor;
	Tuning.m_AirControlSpeed = Tuning.m_AirControlSpeed * SlowFactor;
	Tuning.m_AirControlAccel = Tuning.m_AirControlAccel * SlowFactor;
	Tuning.m_VelrampStart = 250.0f;
	Tuning.m_VelrampRange = 500.0f;
	Tuning.m_VelrampCurvature = 2.0f;
}

void CSlowDebuff::ModifySnap(int SnappingClient, CNetObj_DDNetCharacter &Snap) const
{
	if(Snap.m_TuneZoneOverride == TuneZone::OVERRIDE_NONE)
		Snap.m_TuneZoneOverride = FIRST_SLOW_ZONE;
	else
		Snap.m_TuneZoneOverride = std::max(Snap.m_TuneZoneOverride - 1, LAST_SLOW_ZONE);
}

void CSlowDebuff::Update()
{
}
