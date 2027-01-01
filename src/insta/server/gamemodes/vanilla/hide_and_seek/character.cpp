#include "debuffs/debuff.h"
#include "skills/skill.h"

#include <engine/server.h>

#include <game/server/entities/character.h>
#include <game/server/gamecontext.h>
#include <game/server/player.h>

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

void CCharacter::AddDebuff(std::unique_ptr<CBaseDebuff> pDebuff)
{
	pDebuff->Start();
	m_vpDebuffs.push_back(std::move(pDebuff));
	SendDebuffTuning();
}

void CCharacter::TickDebuffs()
{
	bool Removed = false;
	for(auto It = m_vpDebuffs.begin(); It != m_vpDebuffs.end();)
	{
		(*It)->OnTick();

		if((*It)->IsExpired())
		{
			(*It)->Finish();
			It = m_vpDebuffs.erase(It);
			Removed = true;
		}
		else
			++It;
	}

	if(Removed)
		SendDebuffTuning();
}

void CCharacter::ClearDebuffs()
{
	if(m_vpDebuffs.empty())
		return;

	for(auto &pDebuff : m_vpDebuffs)
		pDebuff->Finish();

	m_vpDebuffs.clear();
	SendDebuffTuning();
}

void CCharacter::ModifyTuning(CTuningParams &Tuning) const
{
	for(const auto &pDebuff : m_vpDebuffs)
		pDebuff->ModifyTuning(Tuning);
}

void CCharacter::ModifySnap(int SnappingClient, CNetObj_DDNetCharacter &Snap) const
{
	for(const auto &pDebuff : m_vpDebuffs)
		pDebuff->ModifySnap(SnappingClient, Snap);
}

void CCharacter::ModifySnap(int SnappingClient, CNetObj_Character &Snap) const
{
	for(const auto &pDebuff : m_vpDebuffs)
		pDebuff->ModifySnap(SnappingClient, Snap);
}

void CCharacter::ModifySnap(int SnappingClient, protocol7::CNetObj_Character &Snap) const
{
	for(const auto &pDebuff : m_vpDebuffs)
		pDebuff->ModifySnap(SnappingClient, Snap);
}

void CCharacter::SendDebuffTuning()
{
	GameServer()->SendTuningParams(m_pPlayer->GetCid(), m_TuneZone);
}
