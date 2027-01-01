#include "shotgun.h"

#include <base/math.h>
#include <base/vmath.h>

#include <engine/server.h>
#include <engine/shared/config.h>

#include <game/server/entities/character.h>
#include <game/server/gamecontext.h>
#include <game/server/gamecontroller.h>
#include <game/server/player.h>

#include <insta/server/entities/ddnet_pvp/vanilla_projectile.h>
#include <insta/server/gamemodes/vanilla/hide_and_seek/debuffs/slow.h>
#include <insta/server/gamemodes/vanilla/hide_and_seek/hide_and_seek.h>

CShotgunSkill::CShotgunSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo) :
	CBaseSkill(pCharacter, CooldownSeconds, Weapon, Ammo)
{
}

CBaseSkill::EActivation CShotgunSkill::Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos)
{
	return EActivation::REPLACE_SHOT;
}

void CShotgunSkill::Update()
{
}

bool CShotgunSkill::OnLaserHit(int Bounces, int From, CCharacter *pVictim)
{
	CCharacter *pDamager = m_pCharacter;
	if(pDamager && pVictim && pDamager->GetRole() != pVictim->GetRole())
	{
		pVictim->AddDebuff(std::make_unique<CSlowDebuff>(m_pCharacter));
	}

	return true;
}
