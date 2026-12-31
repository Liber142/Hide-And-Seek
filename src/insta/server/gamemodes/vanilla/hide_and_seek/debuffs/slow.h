#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_DEBUFFS_SLOW_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_DEBUFFS_SLOW_H

#include "debuff.h"

class CSlowDebuff : public CBaseDebuff
{
public:
	CSlowDebuff(CCharacter *pCharacter, int DurationSeconds = DEFAULT_DURATION_SECONDS);

	void ModifyTuning(CTuningParams &Tuning) const override;
	void ModifySnap(int SnappingClient, CNetObj_DDNetCharacter &Snap) const override;

	void Update() override;

private:
	static constexpr int DEFAULT_DURATION_SECONDS = 10;
	static constexpr float SLOW_FACTOR = 0.5f;

	static constexpr int FIRST_SLOW_ZONE = 255;
	static constexpr int LAST_SLOW_ZONE = 253;
};

#endif
