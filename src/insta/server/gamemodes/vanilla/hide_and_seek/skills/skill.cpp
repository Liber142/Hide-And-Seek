#include "skill.h"

#include <engine/server.h>

#include <game/server/entities/character.h>

#include <algorithm>

CBaseSkill::CBaseSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo) :
	m_pCharacter(pCharacter),
	m_Weapon(Weapon),
	m_CooldownSeconds(CooldownSeconds),
	m_Ammo(Ammo)
{
}

bool CBaseSkill::OnFireWeapon(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos)
{
	const int Tick = m_pCharacter->Server()->Tick();

	if(IsExpired() || Tick < m_CooldownEndTick)
		return false;

	const EActivation Activation = Activate(Direction, MouseTarget, ProjStartPos);

	if(Activation == EActivation::IGNORED)
		return false;

	m_CooldownTicks = m_CooldownSeconds * m_pCharacter->Server()->TickSpeed();
	m_CooldownEndTick = Tick + m_CooldownTicks;

	if(m_Ammo != UNLIMITED_AMMO)
		m_Ammo--;

	return Activation == EActivation::REPLACE_SHOT;
}

void CBaseSkill::OnTick()
{
	Update();

	if(IsExpired())
		m_pCharacter->GiveWeapon(m_Weapon, true);
}

float CBaseSkill::CooldownProgress(int Tick) const
{
	if(m_CooldownTicks <= 0)
		return 1.0f;

	return std::clamp(
		1.0f - (m_CooldownEndTick - Tick) / (float)m_CooldownTicks,
		0.0f,
		1.0f);
}

bool CBaseSkill::IsExpired() const
{
	return m_Ammo == 0;
}

bool CBaseSkill::OnCharacterTakeDamage(vec2 &Force, int &Dmg, class CCharacter &Character)
{
	return false;
}

bool CBaseSkill::OnLaserHit(int Bounces, int From, CCharacter *pVictim)
{
	return false;
}

class CGameContext *CBaseSkill::GameServer()
{
	return m_pCharacter->GameServer();
}

void CBaseSkill::Reload(int Ammo)
{
	m_Ammo = Ammo;
	m_CooldownEndTick = 0;
}
