#include "debuff.h"

#include <engine/server.h>
#include <engine/shared/config.h>

#include <game/server/entities/character.h>

CBaseDebuff::CBaseDebuff(CCharacter *pCharacter, int DurationSeconds) :
	m_pCharacter(pCharacter),
	m_DurationSeconds(DurationSeconds)
{
}

CBaseDebuff::~CBaseDebuff() = default;

void CBaseDebuff::Start()
{
	m_EndTick = m_pCharacter->Server()->Tick() + m_DurationSeconds * m_pCharacter->Server()->TickSpeed();
	OnApply();
}

void CBaseDebuff::OnTick()
{
	Update();
}

bool CBaseDebuff::IsExpired() const
{
	return m_pCharacter->Server()->Tick() >= m_EndTick;
}

void CBaseDebuff::Finish()
{
	OnRemove();
}

class CGameContext *CBaseDebuff::GameServer() const
{
	return m_pCharacter->GameServer();
}

class CConfig *CBaseDebuff::Config() const
{
	return &g_Config;
}
