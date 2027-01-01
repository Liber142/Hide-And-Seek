#include "laser.h"

#include <game/server/entities/character.h>

#include <insta/server/gamemodes/vanilla/hide_and_seek/debuffs/blind.h>

CLaserSkill::CLaserSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo) :
	CBaseSkill(pCharacter, CooldownSeconds, Weapon, Ammo)
{
}

CBaseSkill::EActivation CLaserSkill::Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos)
{
	return EActivation::REPLACE_SHOT;
}

void CLaserSkill::Update()
{
}

bool CLaserSkill::OnLaserHit(int Bounces, int From, CCharacter *pVictim)
{
	CCharacter *pDamager = m_pCharacter;
	if(pDamager && pVictim && pDamager->GetRole() != pVictim->GetRole())
	{
		pVictim->AddDebuff(std::make_unique<CBlindDebuff>(pVictim));
	}

	return true;
}
