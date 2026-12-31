#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_DEBUFFS_BLIND_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_DEBUFFS_BLIND_H

#include "debuff.h"

#include <engine/shared/config.h>

class CBlindDebuff : public CBaseDebuff
{
public:
	CBlindDebuff(CCharacter *pCharacter, int DurationSeconds = g_Config.m_SvBlindDuration);

	void ModifySnap(int SnappingClient, CNetObj_Character &Snap) const override;

	void Update() override;

private:
	static constexpr int DEFAULT_DURATION_SECONDS = 10;
	static constexpr int BLIND_TILE_INDEX = 147;
};

#endif
