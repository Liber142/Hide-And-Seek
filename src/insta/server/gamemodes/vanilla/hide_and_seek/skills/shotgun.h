#ifndef INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_SHOTGUN_H
#define INSTA_SERVER_GAMEMODES_VANILLA_HIDE_AND_SEEK_SKILLS_SHOTGUN_H

#include "skill.h"

#include <engine/shared/protocol.h>
class CShotgunSkill : public CBaseSkill
{
public:
	CShotgunSkill(class CCharacter *Character, int CooldownSeconds, int Weapon, int Ammo = UNLIMITED_AMMO);

	bool OnLaserHit(int Bounces, int From, CCharacter *pVictim) override;

protected:
	EActivation Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos) override;
	void Update() override;

private:
};
#endif
