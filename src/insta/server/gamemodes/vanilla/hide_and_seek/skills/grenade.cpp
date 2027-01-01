#include "grenade.h"

#include <base/math.h>
#include <base/vmath.h>

#include <engine/server.h>
#include <engine/shared/config.h>

#include <game/server/entities/character.h>
#include <game/server/gamecontext.h>
#include <game/server/gamecontroller.h>
#include <game/server/player.h>

#include <insta/server/entities/ddnet_pvp/vanilla_projectile.h>
#include <insta/server/gamemodes/vanilla/hide_and_seek/hide_and_seek.h>

CGrenadeSkill::CGrenadeSkill(CCharacter *pCharacter, int CooldownSeconds, int Weapon, int Ammo) :
	CBaseSkill(pCharacter, CooldownSeconds, Weapon, Ammo)
{
}

CBaseSkill::EActivation CGrenadeSkill::Activate(vec2 &Direction, vec2 &MouseTarget, vec2 &ProjStartPos)
{
	return EActivation::REPLACE_SHOT;
}

void CGrenadeSkill::Update()
{
}

bool CGrenadeSkill::OnCharacterTakeDamage(vec2 &Force, int &Dmg, CCharacter &Character)
{
	CCharacter *pDamager = m_pCharacter;
	CCharacter *pVictim = &Character;
	if(pDamager && pVictim && pDamager->GetRole() != pVictim->GetRole())
	{
		pVictim->Freeze(g_Config.m_SvGrenadeFreezeTime);
	}

	return true;
}
