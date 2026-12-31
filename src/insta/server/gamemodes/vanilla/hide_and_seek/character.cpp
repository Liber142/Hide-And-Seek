#include "skills/skill.h"

#include <game/server/entities/character.h>

void CCharacter::GiveSkill(int Weapon, ISkill *pSkill)
{
	if(Weapon < 0 || Weapon >= NUM_WEAPONS)
	{
		delete pSkill;
		return;
	}

	delete m_apSkills[Weapon];
	m_apSkills[Weapon] = pSkill;
}

ISkill *CCharacter::GetSkill(int Weapon) const
{
	return m_apSkills[Weapon];
}

void CCharacter::InitSkills()
{
	for(auto &pSkill : m_apSkills)
		pSkill = nullptr;
}

void CCharacter::ClearSkills()
{
	for(auto &pSkill : m_apSkills)
	{
		delete pSkill;
		pSkill = nullptr;
	}
}
