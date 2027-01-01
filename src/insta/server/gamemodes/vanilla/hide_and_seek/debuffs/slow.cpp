#include "slow.h"

#include <engine/shared/protocol.h>

#include <generated/protocol.h>

#include <game/gamecore.h>
#include <game/server/gamecontext.h>

CSlowDebuff::CSlowDebuff(CCharacter *pCharacter, int DurationSeconds) :
	CBaseDebuff(pCharacter, DurationSeconds)
{
}

void CSlowDebuff::ModifyTuning(CTuningParams &Tuning) const
{
	Tuning = GameServer()->TuningList()[SLOW_TUNE_ZONE];
}

void CSlowDebuff::ModifySnap(int SnappingClient, CNetObj_DDNetCharacter &Snap) const
{
	Snap.m_TuneZoneOverride = SLOW_TUNE_ZONE;
}

void CSlowDebuff::Update()
{
}
